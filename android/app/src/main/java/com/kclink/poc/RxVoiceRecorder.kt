package com.kclink.poc

import android.content.ContentValues
import android.content.Context
import android.media.AudioAttributes
import android.media.MediaPlayer
import android.os.Build
import android.os.Environment
import android.os.Handler
import android.os.Looper
import android.provider.MediaStore
import android.util.Log
import org.json.JSONArray
import org.json.JSONObject
import java.io.ByteArrayOutputStream
import java.io.File
import java.io.FileOutputStream
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

class RxVoiceRecorder(private val context: Context) {

    companion object {
        private const val TAG = "RxVoiceRecorder"
        private const val PREFS_NAME = "kclink_rx_voice"
        private const val KEY_REC_ENABLED = "rec_enabled"
        private const val KEY_AUTO_DL = "auto_dl"
        private const val DIR_NAME = "rx_voice_logs"
        private const val INDEX_FILE = "rx_voice_index.json"
        private const val MAX_CLIPS = 20
        private const val SAMPLE_RATE = 16000
        private const val MIN_PCM_BYTES = 12800 // >= 0.4s at 16kHz 16-bit mono
        private const val WATCHDOG_MS = 1500L
    }

    private val prefs = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
    private val logsDir = File(context.filesDir, DIR_NAME).apply { if (!exists()) mkdirs() }
    private val indexFile = File(logsDir, INDEX_FILE)
    private val mainHandler = Handler(Looper.getMainLooper())
    private val lock = Any()

    @Volatile
    var isRecEnabled: Boolean = prefs.getBoolean(KEY_REC_ENABLED, false)
        private set

    @Volatile
    var isAutoDownload: Boolean = prefs.getBoolean(KEY_AUTO_DL, false)
        private set

    private var pcmBuffer: ByteArrayOutputStream? = null
    private var clipStartMs: Long = 0L
    private var clipSource: String = "Radio RX"

    private var mediaPlayer: MediaPlayer? = null
    private var activePlayId: String? = null

    var onClipSavedListener: (() -> Unit)? = null
    var onPlaybackEndedListener: (() -> Unit)? = null

    private val watchdogRunnable = Runnable {
        finalizeClip()
    }

    fun getPrefsJson(): String {
        return JSONObject().apply {
            put("enabled", isRecEnabled)
            put("autoDownload", isAutoDownload)
        }.toString()
    }

    fun setPrefs(enabled: Boolean, autoDownload: Boolean) {
        isRecEnabled = enabled
        isAutoDownload = autoDownload
        prefs.edit()
            .putBoolean(KEY_REC_ENABLED, enabled)
            .putBoolean(KEY_AUTO_DL, autoDownload)
            .apply()
        if (!enabled) {
            finalizeClip()
        }
    }

    fun capturePcmChunk(pcmData: ByteArray, source: String) {
        if (!isRecEnabled || pcmData.isEmpty()) return
        synchronized(lock) {
            if (pcmBuffer == null) {
                pcmBuffer = ByteArrayOutputStream()
                clipStartMs = System.currentTimeMillis()
                clipSource = if (source.isNotBlank()) source else "Radio RX"
            }
            pcmBuffer?.write(pcmData)
        }
        mainHandler.removeCallbacks(watchdogRunnable)
        mainHandler.postDelayed(watchdogRunnable, WATCHDOG_MS)
    }

    fun finalizeClip() {
        mainHandler.removeCallbacks(watchdogRunnable)
        val rawBytes: ByteArray
        val startMs: Long
        val source: String

        synchronized(lock) {
            val buf = pcmBuffer ?: return
            rawBytes = buf.toByteArray()
            startMs = clipStartMs
            source = clipSource
            pcmBuffer = null
            clipStartMs = 0L
        }

        if (rawBytes.size < MIN_PCM_BYTES) return

        try {
            val id = startMs.toString()
            val filename = buildFilename(startMs, source)
            val wavFile = File(logsDir, filename)
            writeWavFile(wavFile, rawBytes)

            val durationSec = Math.round((rawBytes.size / (SAMPLE_RATE * 2.0)) * 10.0) / 10.0
            val entry = JSONObject().apply {
                put("id", id)
                put("timestamp", startMs)
                put("filename", filename)
                put("source", source)
                put("durationSec", durationSec)
                put("sizeBytes", wavFile.length())
            }

            synchronized(lock) {
                val arr = loadIndexArray()
                val newArr = JSONArray()
                newArr.put(entry)
                for (i in 0 until arr.length()) {
                    newArr.put(arr.getJSONObject(i))
                }
                while (newArr.length() > MAX_CLIPS) {
                    val lastIdx = newArr.length() - 1
                    val removed = newArr.getJSONObject(lastIdx)
                    val oldFile = File(logsDir, removed.optString("filename", ""))
                    if (oldFile.exists()) oldFile.delete()
                    newArr.remove(lastIdx)
                }
                saveIndexArray(newArr)
            }

            if (isAutoDownload) {
                exportFileToDownloads(wavFile, filename)
            }

            mainHandler.post {
                onClipSavedListener?.invoke()
            }
        } catch (e: Exception) {
            Log.e(TAG, "finalizeClip error: ${e.message}")
        }
    }

    fun getListJson(): String {
        synchronized(lock) {
            val arr = loadIndexArray()
            val validArr = JSONArray()
            var changed = false
            for (i in 0 until arr.length()) {
                val obj = arr.getJSONObject(i)
                val f = File(logsDir, obj.optString("filename", ""))
                if (f.exists()) {
                    validArr.put(obj)
                } else {
                    changed = true
                }
            }
            if (changed) saveIndexArray(validArr)
            return validArr.toString()
        }
    }

    fun playOrStopClip(id: String): String {
        if (activePlayId == id && mediaPlayer != null) {
            stopPlayback()
            return "STOPPED"
        }
        stopPlayback()

        val file = findClipFile(id) ?: return "ERROR"
        return try {
            val mp = MediaPlayer().apply {
                setAudioAttributes(
                    AudioAttributes.Builder()
                        .setUsage(AudioAttributes.USAGE_MEDIA)
                        .setContentType(AudioAttributes.CONTENT_TYPE_SPEECH)
                        .build()
                )
                setDataSource(file.absolutePath)
                setOnCompletionListener {
                    stopPlayback()
                    mainHandler.post { onPlaybackEndedListener?.invoke() }
                }
                setOnErrorListener { _, _, _ ->
                    stopPlayback()
                    mainHandler.post { onPlaybackEndedListener?.invoke() }
                    true
                }
                prepare()
                start()
            }
            mediaPlayer = mp
            activePlayId = id
            "PLAYING"
        } catch (e: Exception) {
            Log.e(TAG, "playOrStopClip error: ${e.message}")
            stopPlayback()
            "ERROR"
        }
    }

    fun stopPlayback() {
        try {
            mediaPlayer?.stop()
        } catch (_: Exception) {}
        try {
            mediaPlayer?.release()
        } catch (_: Exception) {}
        mediaPlayer = null
        activePlayId = null
    }

    fun exportToDownloads(id: String): String? {
        val file = findClipFile(id) ?: return null
        return exportFileToDownloads(file, file.name)
    }

    fun deleteClip(id: String): Boolean {
        if (activePlayId == id) stopPlayback()
        synchronized(lock) {
            val arr = loadIndexArray()
            val newArr = JSONArray()
            var deleted = false
            for (i in 0 until arr.length()) {
                val obj = arr.getJSONObject(i)
                if (obj.optString("id") == id) {
                    val f = File(logsDir, obj.optString("filename", ""))
                    if (f.exists()) f.delete()
                    deleted = true
                } else {
                    newArr.put(obj)
                }
            }
            if (deleted) saveIndexArray(newArr)
            return deleted
        }
    }

    fun clearAll() {
        stopPlayback()
        synchronized(lock) {
            logsDir.listFiles()?.forEach { f ->
                if (f.name != INDEX_FILE) f.delete()
            }
            saveIndexArray(JSONArray())
        }
    }

    fun release() {
        finalizeClip()
        stopPlayback()
    }

    private fun findClipFile(id: String): File? {
        synchronized(lock) {
            val arr = loadIndexArray()
            for (i in 0 until arr.length()) {
                val obj = arr.getJSONObject(i)
                if (obj.optString("id") == id) {
                    val f = File(logsDir, obj.optString("filename", ""))
                    return if (f.exists()) f else null
                }
            }
            return null
        }
    }

    private fun loadIndexArray(): JSONArray {
        return try {
            if (!indexFile.exists()) return JSONArray()
            JSONArray(indexFile.readText())
        } catch (_: Exception) {
            JSONArray()
        }
    }

    private fun saveIndexArray(arr: JSONArray) {
        try {
            indexFile.writeText(arr.toString())
        } catch (e: Exception) {
            Log.e(TAG, "saveIndexArray error: ${e.message}")
        }
    }

    private fun buildFilename(tsMs: Long, source: String): String {
        val sdf = SimpleDateFormat("yyyyMMdd_HHmmss", Locale.US)
        val cleanSrc = source.replace(Regex("[^a-zA-Z0-9_-]"), "_")
        return "RSC1_${cleanSrc}_${sdf.format(Date(tsMs))}.wav"
    }

    private fun writeWavFile(file: File, pcmData: ByteArray) {
        val dataSize = pcmData.size
        val header = ByteBuffer.allocate(44).order(ByteOrder.LITTLE_ENDIAN).apply {
            put("RIFF".toByteArray(Charsets.US_ASCII))
            putInt(36 + dataSize)
            put("WAVE".toByteArray(Charsets.US_ASCII))
            put("fmt ".toByteArray(Charsets.US_ASCII))
            putInt(16)
            putShort(1.toShort()) // PCM
            putShort(1.toShort()) // Mono
            putInt(SAMPLE_RATE)
            putInt(SAMPLE_RATE * 2)
            putShort(2.toShort())
            putShort(16.toShort())
            put("data".toByteArray(Charsets.US_ASCII))
            putInt(dataSize)
        }.array()

        FileOutputStream(file).use { fos ->
            fos.write(header)
            fos.write(pcmData)
        }
    }

    private fun exportFileToDownloads(srcFile: File, filename: String): String? {
        return try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
                val values = ContentValues().apply {
                    put(MediaStore.Downloads.DISPLAY_NAME, filename)
                    put(MediaStore.Downloads.MIME_TYPE, "audio/wav")
                    put(MediaStore.Downloads.RELATIVE_PATH, "${Environment.DIRECTORY_DOWNLOADS}/KCLINK_RSC1")
                    put(MediaStore.Downloads.IS_PENDING, 1)
                }
                val resolver = context.contentResolver
                val uri = resolver.insert(MediaStore.Downloads.EXTERNAL_CONTENT_URI, values) ?: return null
                resolver.openOutputStream(uri)?.use { out ->
                    srcFile.inputStream().use { inp -> inp.copyTo(out) }
                }
                values.clear()
                values.put(MediaStore.Downloads.IS_PENDING, 0)
                resolver.update(uri, values, null, null)
                "Downloads/KCLINK_RSC1/$filename"
            } else {
                @Suppress("DEPRECATION")
                val dlDir = File(
                    Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOWNLOADS),
                    "KCLINK_RSC1"
                )
                if (!dlDir.exists()) dlDir.mkdirs()
                val dst = File(dlDir, filename)
                srcFile.copyTo(dst, overwrite = true)
                dst.absolutePath
            }
        } catch (e: Exception) {
            Log.e(TAG, "exportFileToDownloads error: ${e.message}")
            null
        }
    }
}
