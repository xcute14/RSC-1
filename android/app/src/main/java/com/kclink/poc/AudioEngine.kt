package com.kclink.poc

import android.annotation.SuppressLint
import android.content.Context
import android.media.AudioAttributes
import android.media.AudioDeviceCallback
import android.media.AudioDeviceInfo
import android.media.AudioFormat
import android.media.AudioManager
import android.media.AudioRecord
import android.media.AudioTrack
import android.media.MediaRecorder
import android.media.audiofx.AutomaticGainControl
import android.media.audiofx.NoiseSuppressor
import android.os.Build
import android.os.Handler
import android.os.Looper
import android.util.Log
import java.util.concurrent.LinkedBlockingQueue
import java.util.concurrent.TimeUnit

class AudioEngine(private val context: Context? = null) {

    companion object {
        private const val TAG = "AudioEngine"
        const val SAMPLE_RATE = 16000
        private const val CHANNEL_IN = AudioFormat.CHANNEL_IN_MONO
        private const val CHANNEL_OUT = AudioFormat.CHANNEL_OUT_MONO
        private const val AUDIO_ENCODING = AudioFormat.ENCODING_PCM_16BIT
        private const val CHUNK_SIZE = 1280 // 640 samples = 40ms per packet (VoIP framing, 25 pkts/sec)

        // Jitter buffer settings (Low-Latency Auto Catch-Up)
        private const val PREBUFFER_CHUNKS = 3 // ~144ms prebuffer (3 chunks of 48ms) for smooth jitter absorption without flutter
        private const val MAX_QUEUE_CHUNKS = 8 // ~384ms ceiling; auto-trims to 3 chunks (~144ms) on Wi-Fi burst to prevent delay buildup
    }

    private fun isMulawPacket(data: ByteArray): Boolean {
        return data.size >= 3 && data[0] == 0x4B.toByte() && data[1] == 0x55.toByte()
    }

    private fun linearToMulaw(sample: Int): Byte {
        var pcm = sample
        var sign = 0
        if (pcm < 0) {
            sign = 0x80
            pcm = -pcm
        }
        if (pcm > 32635) pcm = 32635
        pcm += 0x84

        var exponent = 7
        var expMask = 0x4000
        while ((pcm and expMask) == 0 && exponent > 0) {
            exponent--
            expMask = expMask shr 1
        }
        val mantissa = (pcm shr (exponent + 3)) and 0x0F
        return (sign or (exponent shl 4) or mantissa).inv().toByte()
    }

    private fun mulawToLinear(ulaw: Byte): Int {
        val u = ulaw.toInt().inv() and 0xFF
        var t = (((u and 0x0F) shl 3) + 0x84) shl ((u and 0x70) shr 4)
        t -= 0x84
        return if ((u and 0x80) != 0) -t else t
    }

    private fun encodeMulawPacket(pcmBytes: ByteArray, length: Int): ByteArray {
        val numSamples = length / 2
        if (numSamples <= 0) return ByteArray(0)
        val out = ByteArray(2 + numSamples)
        out[0] = 0x4B.toByte() // 'K'
        out[1] = 0x55.toByte() // 'U'
        for (i in 0 until numSamples) {
            val idx = i * 2
            val sample = ((pcmBytes[idx + 1].toInt() shl 8) or (pcmBytes[idx].toInt() and 0xFF)).toShort().toInt()
            out[2 + i] = linearToMulaw(sample)
        }
        return out
    }

    private fun decodeMulawPacket(data: ByteArray): ByteArray {
        val numSamples = data.size - 2
        if (numSamples <= 0) return ByteArray(0)
        val out = ByteArray(numSamples * 2)
        for (i in 0 until numSamples) {
            val sample = mulawToLinear(data[2 + i]).coerceIn(-32768, 32767)
            val idx = i * 2
            out[idx] = (sample and 0xFF).toByte()
            out[idx + 1] = ((sample shr 8) and 0xFF).toByte()
        }
        return out
    }

    /** Decode an incoming G.711 u-law ("KU") or raw PCM16 packet into PCM16 bytes. */
    private val imaIndexTable = intArrayOf(
        -1, -1, -1, -1, 2, 4, 6, 8,
        -1, -1, -1, -1, 2, 4, 6, 8
    )

    private val imaStepTable = intArrayOf(
        7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
        34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
        157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
        724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
        3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
        15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
    )

    fun isAdpcmPacket(data: ByteArray): Boolean {
        return data.size >= 6 && data[0] == 0x4B.toByte() && data[1] == 0x41.toByte()
    }

    fun decodeAdpcmPacket(data: ByteArray): ByteArray {
        if (!isAdpcmPacket(data)) return data
        var predictor = ((data[3].toInt() shl 8) or (data[2].toInt() and 0xFF)).toShort().toInt()
        var index = (data[4].toInt() and 0xFF).coerceIn(0, 88)
        val payloadBytes = data.size - 5
        val out = ByteArray(payloadBytes * 4)
        var outIdx = 0
        for (b in 0 until payloadBytes) {
            val byteVal = data[5 + b].toInt() and 0xFF
            for (half in 0 until 2) {
                val nibble = if (half == 0) (byteVal and 0x0F) else ((byteVal ushr 4) and 0x0F)
                val step = imaStepTable[index]
                var vpdiff = step shr 3
                if ((nibble and 4) != 0) vpdiff += step
                if ((nibble and 2) != 0) vpdiff += step shr 1
                if ((nibble and 1) != 0) vpdiff += step shr 2
                predictor = if ((nibble and 8) != 0) predictor - vpdiff else predictor + vpdiff
                if (predictor > 32767) predictor = 32767 else if (predictor < -32768) predictor = -32768
                index = (index + imaIndexTable[nibble]).coerceIn(0, 88)
                out[outIdx++] = (predictor and 0xFF).toByte()
                out[outIdx++] = ((predictor shr 8) and 0xFF).toByte()
            }
        }
        return out
    }

    fun encodeAdpcmPacket(pcmBytes: ByteArray): ByteArray {
        val sampleCount = pcmBytes.size / 2
        if (sampleCount <= 0) return pcmBytes
        var predictor = ((pcmBytes[1].toInt() shl 8) or (pcmBytes[0].toInt() and 0xFF)).toShort().toInt()
        var index = 0
        val out = ByteArray(5 + (sampleCount + 1) / 2)
        out[0] = 0x4B
        out[1] = 0x41
        out[2] = (predictor and 0xFF).toByte()
        out[3] = ((predictor shr 8) and 0xFF).toByte()
        out[4] = index.toByte()

        var outIdx = 5
        var outByte = 0
        var inIdx = 0
        for (i in 0 until sampleCount) {
            val sample = ((pcmBytes[inIdx + 1].toInt() shl 8) or (pcmBytes[inIdx].toInt() and 0xFF)).toShort().toInt()
            inIdx += 2
            var diff = sample - predictor
            var nibble = 0
            if (diff < 0) {
                nibble = 8
                diff = -diff
            }
            var step = imaStepTable[index]
            var vpdiff = step shr 3
            if (diff >= step) { nibble = nibble or 4; diff -= step; vpdiff += step }
            step = step shr 1
            if (diff >= step) { nibble = nibble or 2; diff -= step; vpdiff += step }
            step = step shr 1
            if (diff >= step) { nibble = nibble or 1; vpdiff += step }

            predictor = if ((nibble and 8) != 0) predictor - vpdiff else predictor + vpdiff
            if (predictor > 32767) predictor = 32767 else if (predictor < -32768) predictor = -32768
            index = (index + imaIndexTable[nibble]).coerceIn(0, 88)

            if ((i and 1) == 0) {
                outByte = nibble
            } else {
                out[outIdx++] = (outByte or (nibble shl 4)).toByte()
            }
        }
        if ((sampleCount and 1) != 0) {
            out[outIdx] = outByte.toByte()
        }
        return out
    }

    private var rxAdpcm8kPrevSample = 0
    private var rxAdpcm8kLastMs = 0L
    private var txAdpcm8kStepIdx = 0
    private var txAdpcm8kLastMs = 0L

    fun isAdpcm8kPacket(data: ByteArray): Boolean {
        return data.size >= 6 && data[0] == 0x4B.toByte() && data[1] == 0x38.toByte()
    }

    fun decodeAdpcm8kPacket(data: ByteArray): ByteArray {
        if (!isAdpcm8kPacket(data)) return data
        var predictor = ((data[3].toInt() shl 8) or (data[2].toInt() and 0xFF)).toShort().toInt()
        var index = (data[4].toInt() and 0xFF).coerceIn(0, 88)
        val nowMs = System.currentTimeMillis()
        var prevSample = if (nowMs - rxAdpcm8kLastMs <= 200L) rxAdpcm8kPrevSample else predictor
        rxAdpcm8kLastMs = nowMs
        val payloadBytes = data.size - 5
        val out = ByteArray(payloadBytes * 8)
        var outIdx = 0
        for (b in 0 until payloadBytes) {
            val byteVal = data[5 + b].toInt() and 0xFF
            for (half in 0 until 2) {
                val nibble = if (half == 0) (byteVal and 0x0F) else ((byteVal ushr 4) and 0x0F)
                val step = imaStepTable[index]
                var vpdiff = step shr 3
                if ((nibble and 4) != 0) vpdiff += step
                if ((nibble and 2) != 0) vpdiff += step shr 1
                if ((nibble and 1) != 0) vpdiff += step shr 2
                predictor = if ((nibble and 8) != 0) predictor - vpdiff else predictor + vpdiff
                if (predictor > 32767) predictor = 32767 else if (predictor < -32768) predictor = -32768
                index = (index + imaIndexTable[nibble]).coerceIn(0, 88)

                val mid = (prevSample + predictor) shr 1
                out[outIdx++] = (mid and 0xFF).toByte()
                out[outIdx++] = ((mid shr 8) and 0xFF).toByte()
                out[outIdx++] = (predictor and 0xFF).toByte()
                out[outIdx++] = ((predictor shr 8) and 0xFF).toByte()
                prevSample = predictor
            }
        }
        rxAdpcm8kPrevSample = prevSample
        return out
    }

    fun encodeAdpcm8kPacket(pcm16kBytes: ByteArray): ByteArray {
        val sampleCount8k = pcm16kBytes.size / 4
        if (sampleCount8k <= 0) return pcm16kBytes
        val nowMs = System.currentTimeMillis()
        if (nowMs - txAdpcm8kLastMs > 200L) txAdpcm8kStepIdx = 0
        txAdpcm8kLastMs = nowMs

        val s0 = ((pcm16kBytes[1].toInt() shl 8) or (pcm16kBytes[0].toInt() and 0xFF)).toShort().toInt()
        val s1 = ((pcm16kBytes[3].toInt() shl 8) or (pcm16kBytes[2].toInt() and 0xFF)).toShort().toInt()
        var predictor = (s0 + s1) shr 1
        var index = txAdpcm8kStepIdx
        val out = ByteArray(5 + (sampleCount8k + 1) / 2)
        out[0] = 0x4B
        out[1] = 0x38
        out[2] = (predictor and 0xFF).toByte()
        out[3] = ((predictor shr 8) and 0xFF).toByte()
        out[4] = index.toByte()

        var outIdx = 5
        var outByte = 0
        var inIdx = 0
        for (i in 0 until sampleCount8k) {
            val a = ((pcm16kBytes[inIdx + 1].toInt() shl 8) or (pcm16kBytes[inIdx].toInt() and 0xFF)).toShort().toInt()
            val b = ((pcm16kBytes[inIdx + 3].toInt() shl 8) or (pcm16kBytes[inIdx + 2].toInt() and 0xFF)).toShort().toInt()
            inIdx += 4
            val sample = (a + b) shr 1
            var diff = sample - predictor
            var nibble = 0
            if (diff < 0) {
                nibble = 8
                diff = -diff
            }
            var step = imaStepTable[index]
            var vpdiff = step shr 3
            if (diff >= step) { nibble = nibble or 4; diff -= step; vpdiff += step }
            step = step shr 1
            if (diff >= step) { nibble = nibble or 2; diff -= step; vpdiff += step }
            step = step shr 1
            if (diff >= step) { nibble = nibble or 1; vpdiff += step }

            predictor = if ((nibble and 8) != 0) predictor - vpdiff else predictor + vpdiff
            if (predictor > 32767) predictor = 32767 else if (predictor < -32768) predictor = -32768
            index = (index + imaIndexTable[nibble]).coerceIn(0, 88)

            if ((i and 1) == 0) {
                outByte = nibble
            } else {
                out[outIdx++] = (outByte or (nibble shl 4)).toByte()
            }
        }
        if ((sampleCount8k and 1) != 0) {
            out[outIdx] = outByte.toByte()
        }
        txAdpcm8kStepIdx = index
        return out
    }

    fun decodeIncomingAudio(data: ByteArray): ByteArray {
        if (isAdpcm8kPacket(data)) {
            return decodeAdpcm8kPacket(data)
        }
        if (isAdpcmPacket(data)) {
            return decodeAdpcmPacket(data)
        }
        if (isMulawPacket(data)) {
            return decodeMulawPacket(data)
        }
        return data
    }

    /** Compute normalized RMS (0.0..1.0) from decoded PCM16 bytes. */
    fun computePcm16Rms(pcmData: ByteArray): Double {
        val numSamples = pcmData.size / 2
        if (numSamples <= 0) return -1.0
        var sumSquare = 0.0
        var i = 0
        while (i < pcmData.size - 1) {
            val sample = ((pcmData[i + 1].toInt() shl 8) or (pcmData[i].toInt() and 0xFF)).toShort().toInt()
            val norm = sample / 32768.0
            sumSquare += norm * norm
            i += 2
        }
        return Math.sqrt(sumSquare / numSamples)
    }

    /** Compute normalized RMS (0.0..1.0) directly from a G.711 u-law or raw PCM16 packet. */
    fun computePacketRms(data: ByteArray): Double {
        if (isMulawPacket(data)) {
            val numSamples = data.size - 2
            if (numSamples <= 0) return -1.0
            var sumSquare = 0.0
            for (i in 2 until data.size) {
                val norm = mulawToLinear(data[i]) / 32768.0
                sumSquare += norm * norm
            }
            return Math.sqrt(sumSquare / numSamples)
        }
        val numSamples = data.size / 2
        if (numSamples <= 0) return -1.0
        var sumSquare = 0.0
        var i = 0
        while (i < data.size - 1) {
            val sample = ((data[i + 1].toInt() shl 8) or (data[i].toInt() and 0xFF)).toShort().toInt()
            val norm = sample / 32768.0
            sumSquare += norm * norm
            i += 2
        }
        return Math.sqrt(sumSquare / numSamples)
    }

    private var audioRecord: AudioRecord? = null
    private var recordThread: Thread? = null
    private var txSenderThread: Thread? = null
    private val txQueue = java.util.concurrent.LinkedBlockingQueue<ByteArray>(8)
    @Volatile
    private var isRecording = false
    @Volatile
    private var isTransmitting = false
    @Volatile
    private var isBluetoothScoActive = false

    @Volatile
    var micGain: Float = 1.0f
    @Volatile
    var speakerGain: Float = 1.5f
    @Volatile
    var isAgcEnabled: Boolean = false
    @Volatile
    var isNsEnabled: Boolean = false
    @Volatile
    var isTxNoiseFilterEnabled: Boolean = true

    // Per-device 3-Band EQ (350 Hz / 3000 Hz crossover @ 16 kHz)
    @Volatile var rxEqGainL: Float = 1.0f
    @Volatile var rxEqGainM: Float = 1.0f
    @Volatile var rxEqGainH: Float = 1.0f
    @Volatile var rxEqActive: Boolean = false
    @Volatile var txEqGainL: Float = 1.0f
    @Volatile var txEqGainM: Float = 1.0f
    @Volatile var txEqGainH: Float = 1.0f
    @Volatile var txEqActive: Boolean = false
    @Volatile var txEqLimiter: Boolean = true
    private var rxEqLp1 = 0f
    private var rxEqLp2 = 0f
    private var txEqLp1 = 0f
    private var txEqLp2 = 0f

    fun setAudioToneEq(rxBass: Int, rxMid: Int, rxTreble: Int, txBass: Int, txMid: Int, txTreble: Int, limiter: Boolean) {
        rxEqGainL = Math.pow(10.0, rxBass.coerceIn(-10, 10) / 20.0).toFloat()
        rxEqGainM = Math.pow(10.0, rxMid.coerceIn(-10, 10) / 20.0).toFloat()
        rxEqGainH = Math.pow(10.0, rxTreble.coerceIn(-10, 10) / 20.0).toFloat()
        rxEqActive = (rxBass != 0 || rxMid != 0 || rxTreble != 0)

        txEqGainL = Math.pow(10.0, txBass.coerceIn(-10, 10) / 20.0).toFloat()
        txEqGainM = Math.pow(10.0, txMid.coerceIn(-10, 10) / 20.0).toFloat()
        txEqGainH = Math.pow(10.0, txTreble.coerceIn(-10, 10) / 20.0).toFloat()
        txEqActive = (txBass != 0 || txMid != 0 || txTreble != 0)
        txEqLimiter = limiter
    }

    private fun apply3BandEqInPlace(buf: ByteArray, length: Int, isRx: Boolean) {
        val active = if (isRx) rxEqActive else txEqActive
        if (!active) return
        val gL = if (isRx) rxEqGainL else txEqGainL
        val gM = if (isRx) rxEqGainM else txEqGainM
        val gH = if (isRx) rxEqGainH else txEqGainH
        val alphaL = 0.1284f
        val alphaH = 0.6920f
        var lp1 = if (isRx) rxEqLp1 else txEqLp1
        var lp2 = if (isRx) rxEqLp2 else txEqLp2

        var i = 0
        while (i < length - 1) {
            val x = ((buf[i + 1].toInt() shl 8) or (buf[i].toInt() and 0xFF)).toShort().toFloat()
            lp1 += alphaL * (x - lp1)
            lp2 += alphaH * (x - lp2)
            val mid = lp2 - lp1
            val high = x - lp2
            var y = lp1 * gL + mid * gM + high * gH
            if (!isRx && txEqLimiter && Math.abs(y) > 28000f) {
                val sign = if (y < 0f) -1f else 1f
                val excess = Math.abs(y) - 28000f
                y = sign * (28000f + 4400f * (excess / (excess + 4400f)))
            }
            val clamped = y.toInt().coerceIn(-32768, 32767)
            buf[i] = (clamped and 0xFF).toByte()
            buf[i + 1] = ((clamped shr 8) and 0xFF).toByte()
            i += 2
        }
        if (isRx) {
            rxEqLp1 = lp1
            rxEqLp2 = lp2
        } else {
            txEqLp1 = lp1
            txEqLp2 = lp2
        }
    }

    private var txHpPrevX = 0f
    private var txHpPrevY = 0f
    private var txGateGain = 1.0f
    private var txGateHoldChunks = 0

    private var agc: AutomaticGainControl? = null
    private var ns: NoiseSuppressor? = null

    // 2nd-order Butterworth 3.2 kHz Reconstruction LPF state (smooths 8-bit u-law staircase grit)
    private var rxDeGritZ1 = 0f
    private var rxDeGritZ2 = 0f

    private var audioTrack: AudioTrack? = null
    private var playbackThread: Thread? = null
    private val audioQueue = LinkedBlockingQueue<ByteArray>(MAX_QUEUE_CHUNKS)
    @Volatile
    private var isPlaying = false
    @Volatile
    private var isPrebuffering = true
    @Volatile
    private var needsCatchUpFade = false
    @Volatile
    private var isSpeakerMuted = false

    private val audioManager: AudioManager? = context?.getSystemService(Context.AUDIO_SERVICE) as? AudioManager
    private var deviceCallback: AudioDeviceCallback? = null
    var onMicDeviceChanged: ((String) -> Unit)? = null

    init {
        initAudioTrack()
        startPlaybackLoop()
        registerHeadsetCallback()
    }

    /**
     * ค้นหาไมโครโฟนของ Smalltalk / หูฟังที่เสียบเข้ามา (ทั้งแบบ 3.5mm Jack และ USB Type-C Smalltalk)
     * หากพบจะคืนค่า AudioDeviceInfo ของไมค์สายนั้นทันที เพื่อให้รับเสียงจาก Smalltalk แทนไมค์ตัวเครื่องโทรศัพท์
     */
    fun findExternalHeadsetMicDevice(): AudioDeviceInfo? {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.M) return null
        val am = audioManager ?: return null
        try {
            val inputs = am.getDevices(AudioManager.GET_DEVICES_INPUTS)
            // ลำดับความสำคัญที่ 1: หูฟัง Smalltalk แบบสาย 3.5mm (TYPE_WIRED_HEADSET) หรือ USB Type-C Smalltalk (TYPE_USB_HEADSET)
            for (dev in inputs) {
                if (!dev.isSource) continue
                val t = dev.type
                if (t == AudioDeviceInfo.TYPE_WIRED_HEADSET ||
                    (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O && t == AudioDeviceInfo.TYPE_USB_HEADSET)
                ) {
                    return dev
                }
            }
            // ลำดับความสำคัญที่ 2: หูฟัง/อะแดปเตอร์ Type-C Audio (TYPE_USB_DEVICE / TYPE_USB_ACCESSORY) หรือ LINE_ANALOG
            for (dev in inputs) {
                if (!dev.isSource) continue
                val t = dev.type
                if (t == AudioDeviceInfo.TYPE_USB_DEVICE ||
                    t == AudioDeviceInfo.TYPE_USB_ACCESSORY ||
                    t == AudioDeviceInfo.TYPE_LINE_ANALOG
                ) {
                    return dev
                }
            }
            // ลำดับความสำคัญที่ 3: หูฟัง Bluetooth Smalltalk (TYPE_BLUETOOTH_SCO / BLE_HEADSET)
            for (dev in inputs) {
                if (!dev.isSource) continue
                val t = dev.type
                if (t == AudioDeviceInfo.TYPE_BLUETOOTH_SCO ||
                    (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S && t == AudioDeviceInfo.TYPE_BLE_HEADSET)
                ) {
                    return dev
                }
            }
        } catch (e: Exception) {
            Log.w(TAG, "findExternalHeadsetMicDevice error: ${e.message}")
        }
        return null
    }

    fun getActiveMicDisplayName(): String {
        val ext = findExternalHeadsetMicDevice()
        if (ext != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            return when (ext.type) {
                AudioDeviceInfo.TYPE_WIRED_HEADSET -> "Smalltalk 3.5mm"
                AudioDeviceInfo.TYPE_USB_HEADSET,
                AudioDeviceInfo.TYPE_USB_DEVICE,
                AudioDeviceInfo.TYPE_USB_ACCESSORY -> "Smalltalk Type-C"
                AudioDeviceInfo.TYPE_BLUETOOTH_SCO -> "Bluetooth Smalltalk"
                else -> "Smalltalk ภายนอก"
            }
        }
        return "ไมค์ Native"
    }

    private fun applyPreferredMicDevice(record: AudioRecord?) {
        if (record == null || Build.VERSION.SDK_INT < Build.VERSION_CODES.M) return
        try {
            val headsetMic = findExternalHeadsetMicDevice()
            if (headsetMic != null) {
                val ok = record.setPreferredDevice(headsetMic)
                Log.d(TAG, "Routed AudioRecord to external Smalltalk mic: type=${headsetMic.type}, product=${headsetMic.productName}, success=$ok")
            } else {
                record.setPreferredDevice(null)
                Log.d(TAG, "No external Smalltalk connected -> using built-in phone mic")
            }
        } catch (e: Exception) {
            Log.w(TAG, "applyPreferredMicDevice error: ${e.message}")
        }
    }

    private fun registerHeadsetCallback() {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.M) return
        val am = audioManager ?: return
        try {
            val cb = object : AudioDeviceCallback() {
                override fun onAudioDevicesAdded(addedDevices: Array<out AudioDeviceInfo>?) {
                    if (isRecording && audioRecord != null) {
                        applyPreferredMicDevice(audioRecord)
                    }
                    onMicDeviceChanged?.invoke(getActiveMicDisplayName())
                }

                override fun onAudioDevicesRemoved(removedDevices: Array<out AudioDeviceInfo>?) {
                    if (isRecording && audioRecord != null) {
                        applyPreferredMicDevice(audioRecord)
                    }
                    onMicDeviceChanged?.invoke(getActiveMicDisplayName())
                }
            }
            deviceCallback = cb
            am.registerAudioDeviceCallback(cb, Handler(Looper.getMainLooper()))
        } catch (e: Exception) {
            Log.w(TAG, "registerHeadsetCallback error: ${e.message}")
        }
    }

    private fun initAudioTrack() {
        try {
            val minBuf = AudioTrack.getMinBufferSize(SAMPLE_RATE, CHANNEL_OUT, AUDIO_ENCODING)
            val bufSize = maxOf(minBuf * 2, 6400) // ~200ms hardware buffer for low latency

            val attributes = AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_MEDIA)
                .setContentType(AudioAttributes.CONTENT_TYPE_MUSIC)
                .build()

            val format = AudioFormat.Builder()
                .setSampleRate(SAMPLE_RATE)
                .setChannelMask(CHANNEL_OUT)
                .setEncoding(AUDIO_ENCODING)
                .build()

            audioTrack = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                try {
                    AudioTrack.Builder()
                        .setAudioAttributes(attributes)
                        .setAudioFormat(format)
                        .setBufferSizeInBytes(bufSize)
                        .setTransferMode(AudioTrack.MODE_STREAM)
                        .setPerformanceMode(AudioTrack.PERFORMANCE_MODE_LOW_LATENCY)
                        .build()
                } catch (e: Exception) {
                    AudioTrack(
                        attributes,
                        format,
                        bufSize,
                        AudioTrack.MODE_STREAM,
                        AudioManager.AUDIO_SESSION_ID_GENERATE
                    )
                }
            } else {
                AudioTrack(
                    attributes,
                    format,
                    bufSize,
                    AudioTrack.MODE_STREAM,
                    AudioManager.AUDIO_SESSION_ID_GENERATE
                )
            }
            audioTrack?.play()
            try {
                audioTrack?.setVolume(1.0f)
            } catch (e: Exception) {}
            Log.d(TAG, "AudioTrack initialized (16kHz PCM, low-latency bufSize=$bufSize)")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to initialize AudioTrack: ${e.message}")
        }
    }

    /**
     * 2nd-Order Butterworth Reconstruction Low-Pass Filter @ 3,200 Hz (fs = 16,000 Hz, Q = 0.7071)
     * + Speaker Gain + Smooth Soft-Knee Ceiling (> 28,000 -> 32,400):
     * - ลบรอยหยักขั้นบันได 512/1024 ของ G.711 u-law และเสียงสากความถี่สูง (> 3.2 kHz) โดยที่ความถี่เสียงพูด 0-2.8 kHz เรียบ 0.0 dB
     * - คงโหมด PERFORMANCE_MODE_LOW_LATENCY เดิม 100%
     */
    private fun applyRxReconstructionAndGainInPlace(buffer: ByteArray, length: Int, gain: Float) {
        val b0 = 0.20657208f
        val b1 = 0.41314417f
        val b2 = 0.20657208f
        val a1 = -0.36952738f
        val a2 = 0.19581571f

        var z1 = rxDeGritZ1
        var z2 = rxDeGritZ2
        var i = 0
        while (i < length - 1) {
            val x = ((buffer[i + 1].toInt() shl 8) or (buffer[i].toInt() and 0xFF)).toShort().toFloat()
            val y = b0 * x + z1
            z1 = b1 * x - a1 * y + z2
            z2 = b2 * x - a2 * y

            val scaled = y * gain
            val absV = kotlin.math.abs(scaled)
            val limited = if (absV <= 28000f) {
                scaled
            } else {
                val excess = absV - 28000f
                val curved = 28000f + 4400f * (excess / (excess + 4400f))
                if (scaled >= 0f) curved else -curved
            }

            val outInt = limited.toInt().coerceIn(-32768, 32767)
            buffer[i] = (outInt and 0xFF).toByte()
            buffer[i + 1] = ((outInt shr 8) and 0xFF).toByte()
            i += 2
        }
        rxDeGritZ1 = z1
        rxDeGritZ2 = z2
    }

    private fun applyPcmGainInPlace(buffer: ByteArray, length: Int, gain: Float) {
        if (gain in 0.98f..1.02f) return
        var i = 0
        while (i < length - 1) {
            val sample = ((buffer[i + 1].toInt() shl 8) or (buffer[i].toInt() and 0xFF)).toShort().toInt()
            var amplified = (sample * gain).toInt()
            if (amplified > 32767) {
                amplified = 32767
            } else if (amplified < -32768) {
                amplified = -32768
            }
            buffer[i] = (amplified and 0xFF).toByte()
            buffer[i + 1] = ((amplified shr 8) and 0xFF).toByte()
            i += 2
        }
    }

    private fun applyMicroFadeIn(buffer: ByteArray, length: Int, fadeSamples: Int = 64) {
        val totalSamples = length / 2
        val count = minOf(fadeSamples, totalSamples)
        if (count <= 0) return
        for (s in 0 until count) {
            val idx = s * 2
            val raw = ((buffer[idx + 1].toInt() shl 8) or (buffer[idx].toInt() and 0xFF)).toShort().toInt()
            val factor = s.toFloat() / count.toFloat()
            val smoothed = (raw * factor).toInt().coerceIn(-32768, 32767)
            buffer[idx] = (smoothed and 0xFF).toByte()
            buffer[idx + 1] = ((smoothed shr 8) and 0xFF).toByte()
        }
    }

    private fun buildSmoothTailHoldChunk(lastSample: Int, samplesCount: Int = 384): ByteArray {
        val out = ByteArray(samplesCount * 2)
        for (s in 0 until samplesCount) {
            val remain = 1.0f - (s.toFloat() / samplesCount.toFloat())
            val decayed = (lastSample * remain * remain).toInt().coerceIn(-32768, 32767)
            val idx = s * 2
            out[idx] = (decayed and 0xFF).toByte()
            out[idx + 1] = ((decayed shr 8) and 0xFF).toByte()
        }
        return out
    }

    private fun startPlaybackLoop() {
        isPlaying = true
        playbackThread = Thread({
            var idlePeriods = 0
            var needsFadeIn = true
            var lastPlayedSample = 0
            while (isPlaying) {
                try {
                    // Prebuffer PREBUFFER_CHUNKS (3 chunks = ~144ms) when starting fresh or after speech gap
                    if (isPrebuffering) {
                        if (audioQueue.size < PREBUFFER_CHUNKS) {
                            Thread.sleep(15)
                            continue
                        }
                        isPrebuffering = false
                        needsFadeIn = true
                    }

                    // Poll with 120ms timeout so brief Wi-Fi jitter doesn't trigger premature fade-to-zero flutter
                    val chunk = audioQueue.poll(120, TimeUnit.MILLISECONDS)
                    if (chunk != null && chunk.size >= 2) {
                        idlePeriods = 0
                        // Simplex Half-Duplex: Drop immediately if transmitting or muted
                        if (isRecording || isTransmitting || isSpeakerMuted) {
                            needsFadeIn = true
                            lastPlayedSample = 0
                            continue
                        }

                        if (audioTrack == null || audioTrack?.state != AudioTrack.STATE_INITIALIZED) {
                            initAudioTrack()
                            needsFadeIn = true
                        }
                        if (needsFadeIn) {
                            rxDeGritZ1 = 0f
                            rxDeGritZ2 = 0f
                            rxEqLp1 = 0f
                            rxEqLp2 = 0f
                        }
                        applyRxReconstructionAndGainInPlace(chunk, chunk.size, speakerGain)
                        apply3BandEqInPlace(chunk, chunk.size, isRx = true)
                        if (needsFadeIn || needsCatchUpFade) {
                            applyMicroFadeIn(chunk, chunk.size, 64) // 4ms smooth ramp-in (eliminates start/catch-up click/pop)
                            needsFadeIn = false
                            needsCatchUpFade = false
                        }
                        val lastIdx = chunk.size - 2
                        lastPlayedSample = ((chunk[lastIdx + 1].toInt() shl 8) or (chunk[lastIdx].toInt() and 0xFF)).toShort().toInt()

                        audioTrack?.let { track ->
                            if (track.playState != AudioTrack.PLAYSTATE_PLAYING) {
                                track.play()
                            }
                            track.write(chunk, 0, chunk.size)
                        }
                    } else {
                        // Queue temporarily empty (>80ms): feed smooth decay to zero on first gap to prevent DAC step-click
                        idlePeriods++
                        if (idlePeriods == 1 && lastPlayedSample != 0 && !isRecording && !isTransmitting && !isSpeakerMuted) {
                            val tailChunk = buildSmoothTailHoldChunk(lastPlayedSample, 256) // 16ms smooth ramp to 0
                            lastPlayedSample = 0
                            try {
                                audioTrack?.write(tailChunk, 0, tailChunk.size)
                            } catch (e: Exception) {}
                            needsFadeIn = true
                        }
                        if (idlePeriods >= 6) { // > 480ms of true silence -> re-arm prebuffer for next transmission
                            isPrebuffering = true
                            needsFadeIn = true
                            lastPlayedSample = 0
                        }
                    }
                } catch (e: InterruptedException) {
                    break
                } catch (e: Exception) {
                    Log.e(TAG, "Error in playback loop: ${e.message}")
                }
            }
        }, "PocAudioPlaybackThread").apply {
            priority = Thread.MAX_PRIORITY
            start()
        }
    }

    fun encodeMulawPacket(pcmBytes: ByteArray): ByteArray {
        val sampleCount = pcmBytes.size / 2
        if (sampleCount <= 0) return pcmBytes
        val out = ByteArray(2 + sampleCount)
        out[0] = 0x4B // 'K'
        out[1] = 0x55 // 'U'
        var idx = 0
        for (i in 0 until sampleCount) {
            val sample = ((pcmBytes[idx + 1].toInt() shl 8) or (pcmBytes[idx].toInt() and 0xFF)).toShort().toInt()
            idx += 2
            var pcm = sample
            var sign = 0
            if (pcm < 0) {
                sign = 0x80
                pcm = -pcm
            }
            if (pcm > 32635) pcm = 32635
            pcm += 0x84
            var exponent = 7
            var expMask = 0x4000
            while ((pcm and expMask) == 0 && exponent > 0) {
                exponent--
                expMask = expMask shr 1
            }
            val mantissa = (pcm ushr (exponent + 3)) and 0x0F
            out[2 + i] = (sign or (exponent shl 4) or mantissa).inv().toByte()
        }
        return out
    }

    fun playAudio(data: ByteArray) {
        if (!isPlaying || isRecording || isTransmitting || isSpeakerMuted) return
        playDecodedPcm(decodeIncomingAudio(data))
    }

    fun playDecodedPcm(pcmData: ByteArray) {
        // Simplex Half-Duplex: Drop incoming audio if user is transmitting/recording or muted
        if (!isPlaying || isRecording || isTransmitting || isSpeakerMuted || pcmData.isEmpty()) return

        // Auto Catch-Up: If a Wi-Fi TCP retransmit burst fills the queue >= MAX_QUEUE_CHUNKS (~384ms),
        // trim oldest packets down to 3 chunks (~144ms) and apply a micro fade-in so audio snaps back to real-time smoothly
        if (audioQueue.size >= MAX_QUEUE_CHUNKS) {
            while (audioQueue.size > 3) {
                audioQueue.poll()
            }
            needsCatchUpFade = true
        }

        audioQueue.offer(pcmData.copyOf())
    }

    fun setTransmitting(active: Boolean) {
        isTransmitting = active
        if (active) {
            // Cut incoming audio and flush hardware AudioTrack buffer immediately
            clearPlaybackQueue()
            try {
                audioTrack?.pause()
                audioTrack?.flush()
                audioTrack?.play()
            } catch (e: Exception) {
                Log.w(TAG, "AudioTrack flush error: ${e.message}")
            }
        } else {
            clearPlaybackQueue()
            try {
                audioTrack?.flush()
            } catch (e: Exception) {}
        }
    }

    fun setSpeakerMuted(muted: Boolean) {
        isSpeakerMuted = muted
        if (muted) {
            clearPlaybackQueue()
            try {
                audioTrack?.pause()
                audioTrack?.flush()
            } catch (e: Exception) {
                Log.w(TAG, "AudioTrack pause/flush error: ${e.message}")
            }
        } else {
            try {
                audioTrack?.play()
            } catch (e: Exception) {}
        }
    }

    fun clearPlaybackQueue() {
        audioQueue.clear()
        isPrebuffering = true
        rxDeGritZ1 = 0f
        rxDeGritZ2 = 0f
    }

    private fun setupAudioEffects(sessionId: Int) {
        releaseAudioEffects()
        try {
            if (AutomaticGainControl.isAvailable()) {
                agc = AutomaticGainControl.create(sessionId)?.apply {
                    enabled = isAgcEnabled
                }
                Log.d(TAG, "Hardware AutomaticGainControl initialized: enabled=$isAgcEnabled")
            }
        } catch (e: Exception) {
            Log.w(TAG, "Failed to initialize AGC: ${e.message}")
        }

        try {
            if (NoiseSuppressor.isAvailable()) {
                val nsActive = isNsEnabled || isTxNoiseFilterEnabled
                ns = NoiseSuppressor.create(sessionId)?.apply {
                    enabled = nsActive
                }
                Log.d(TAG, "Hardware NoiseSuppressor initialized: enabled=$nsActive")
            }
        } catch (e: Exception) {
            Log.w(TAG, "Failed to initialize NS: ${e.message}")
        }
    }

    private fun processTxNoiseFilterInPlace(buf: ByteArray, len: Int) {
        val sampleCount = len / 2
        if (sampleCount <= 0) return

        // 1. 180Hz 1st-order High-Pass Filter (cuts wind/fan/rumble) + compute RMS
        val alpha = 0.93f
        var prevX = txHpPrevX
        var prevY = txHpPrevY
        var sumSq = 0.0

        var idx = 0
        for (i in 0 until sampleCount) {
            val s = ((buf[idx + 1].toInt() shl 8) or (buf[idx].toInt() and 0xFF)).toShort().toFloat()
            val y = alpha * (prevY + s - prevX)
            prevX = s
            prevY = y
            sumSq += (y * y).toDouble()
            val clamped = y.toInt().coerceIn(-32768, 32767)
            buf[idx] = (clamped and 0xFF).toByte()
            buf[idx + 1] = ((clamped shr 8) and 0xFF).toByte()
            idx += 2
        }
        txHpPrevX = prevX
        txHpPrevY = prevY

        // 2. Smooth TX Noise Gate (suppresses ambient noise during pauses without choppy clipping)
        val rms = Math.sqrt(sumSq / sampleCount)
        if (rms >= 260.0) {
            txGateHoldChunks = 6 // ~240ms holdover tail
        } else if (txGateHoldChunks > 0) {
            txGateHoldChunks--
        }
        val targetGate = if (txGateHoldChunks > 0) 1.0f else 0.08f
        val startGate = txGateGain
        val endGate = startGate + (targetGate - startGate) * (if (targetGate > startGate) 0.45f else 0.20f)
        txGateGain = endGate

        if (startGate !in 0.99f..1.01f || endGate !in 0.99f..1.01f) {
            val step = (endGate - startGate) / sampleCount
            var g = startGate
            idx = 0
            for (i in 0 until sampleCount) {
                val s = ((buf[idx + 1].toInt() shl 8) or (buf[idx].toInt() and 0xFF)).toShort().toFloat()
                val scaled = (s * g).toInt().coerceIn(-32768, 32767)
                buf[idx] = (scaled and 0xFF).toByte()
                buf[idx + 1] = ((scaled shr 8) and 0xFF).toByte()
                g += step
                idx += 2
            }
        }
    }

    private fun releaseAudioEffects() {
        try {
            agc?.release()
            agc = null
        } catch (e: Exception) {}
        try {
            ns?.release()
            ns = null
        } catch (e: Exception) {}
    }

    fun setAudioGains(mic: Float, speaker: Float, agc: Boolean, ns: Boolean) {
        micGain = mic
        speakerGain = speaker
        isAgcEnabled = agc
        isNsEnabled = ns
        try {
            this.agc?.enabled = agc
        } catch (e: Exception) {}
        try {
            this.ns?.enabled = ns
        } catch (e: Exception) {}
        Log.d(TAG, "Audio gains updated: mic=$mic, speaker=$speaker, agc=$agc, ns=$ns")
    }

    private fun isBluetoothMicType(type: Int): Boolean {
        if (type == AudioDeviceInfo.TYPE_BLUETOOTH_SCO) return true
        return Build.VERSION.SDK_INT >= Build.VERSION_CODES.S && type == AudioDeviceInfo.TYPE_BLE_HEADSET
    }

    private fun activateBluetoothScoIfNeeded(): Boolean {
        val am = audioManager ?: return false
        val preferredMic = findExternalHeadsetMicDevice() ?: return false
        if (!isBluetoothMicType(preferredMic.type)) return false

        return try {
            am.mode = AudioManager.MODE_IN_COMMUNICATION
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                val commDev = am.availableCommunicationDevices.firstOrNull { isBluetoothMicType(it.type) }
                if (commDev != null) {
                    val ok = am.setCommunicationDevice(commDev)
                    isBluetoothScoActive = ok
                    Log.d(TAG, "Bluetooth SCO communication device set: type=${commDev.type}, name=${commDev.productName}, ok=$ok")
                    ok
                } else {
                    Log.w(TAG, "No Bluetooth SCO device found in availableCommunicationDevices")
                    false
                }
            } else {
                @Suppress("DEPRECATION")
                am.startBluetoothSco()
                @Suppress("DEPRECATION")
                am.isBluetoothScoOn = true
                isBluetoothScoActive = true
                Log.d(TAG, "Legacy Bluetooth SCO started")
                true
            }
        } catch (e: Exception) {
            Log.e(TAG, "Failed to activate Bluetooth SCO: ${e.message}")
            false
        }
    }

    private fun deactivateBluetoothSco() {
        if (!isBluetoothScoActive) return
        isBluetoothScoActive = false
        val am = audioManager ?: return
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                am.clearCommunicationDevice()
            } else {
                @Suppress("DEPRECATION")
                am.isBluetoothScoOn = false
                @Suppress("DEPRECATION")
                am.stopBluetoothSco()
            }
            if (am.mode != AudioManager.MODE_NORMAL) {
                am.mode = AudioManager.MODE_NORMAL
            }
            Log.d(TAG, "Bluetooth SCO deactivated and AudioManager restored to MODE_NORMAL")
        } catch (e: Exception) {
            Log.w(TAG, "Error deactivating Bluetooth SCO: ${e.message}")
        }
    }

    @SuppressLint("MissingPermission")
    @Synchronized
    fun startRecording(onAudioChunk: (ByteArray) -> Unit) {
        if (isRecording) return
        isRecording = true
        setTransmitting(true)

        val minBuf = AudioRecord.getMinBufferSize(SAMPLE_RATE, CHANNEL_IN, AUDIO_ENCODING)
        val bufSize = maxOf(minBuf * 2, 4096)

        try {
            txHpPrevX = 0f
            txHpPrevY = 0f
            txGateGain = 1.0f
            txGateHoldChunks = 0
            val useBtSco = activateBluetoothScoIfNeeded()
            val sources = if (useBtSco || isTxNoiseFilterEnabled) {
                intArrayOf(
                    MediaRecorder.AudioSource.VOICE_COMMUNICATION,
                    MediaRecorder.AudioSource.MIC,
                    MediaRecorder.AudioSource.VOICE_RECOGNITION,
                    MediaRecorder.AudioSource.DEFAULT
                )
            } else {
                intArrayOf(
                    MediaRecorder.AudioSource.MIC,
                    MediaRecorder.AudioSource.VOICE_RECOGNITION,
                    MediaRecorder.AudioSource.DEFAULT,
                    MediaRecorder.AudioSource.VOICE_COMMUNICATION
                )
            }

            audioRecord = null
            for (src in sources) {
                val candidate = try {
                    AudioRecord(src, SAMPLE_RATE, CHANNEL_IN, AUDIO_ENCODING, bufSize)
                } catch (e: Exception) {
                    null
                }
                if (candidate?.state == AudioRecord.STATE_INITIALIZED) {
                    audioRecord = candidate
                    break
                } else {
                    candidate?.release()
                }
            }

            txQueue.clear()
            isRecording = true

            // Dedicated TX sender worker: decouples hardware mic recording from network socket operations
            txSenderThread = Thread({
                while (isRecording || txQueue.isNotEmpty()) {
                    try {
                        val chunk = txQueue.poll(50, java.util.concurrent.TimeUnit.MILLISECONDS)
                        if (chunk != null) {
                            onAudioChunk(chunk)
                        }
                    } catch (e: InterruptedException) {
                        break
                    } catch (e: Exception) {
                        Log.e(TAG, "txSender error: ${e.message}")
                    }
                }
            }, "PocTxSenderThread").apply {
                priority = Thread.NORM_PRIORITY + 1
                start()
            }

            // บังคับเลือกไมค์ Smalltalk (3.5mm หรือ Type-C) ทันทีหากมีการเสียบสายอยู่
            applyPreferredMicDevice(audioRecord)

            audioRecord?.startRecording()
            applyPreferredMicDevice(audioRecord)
            audioRecord?.audioSessionId?.let { sessionId ->
                setupAudioEffects(sessionId)
            }

            recordThread = Thread({
                val buffer = ByteArray(CHUNK_SIZE)
                while (isRecording) {
                    val read = audioRecord?.read(buffer, 0, buffer.size) ?: 0
                    if (read > 0) {
                        if (isTxNoiseFilterEnabled) {
                            processTxNoiseFilterInPlace(buffer, read)
                        }
                        if (micGain !in 0.98f..1.02f) {
                            applyPcmGainInPlace(buffer, read, micGain)
                        }
                        apply3BandEqInPlace(buffer, read, isRx = false)
                        val chunk = buffer.copyOf(read)
                        // Bounded low-latency queue: if network stalls > 320ms, trim down to 2 chunks (80ms) to prevent TX delay buildup
                        if (!txQueue.offer(chunk)) {
                            while (txQueue.size > 2) {
                                txQueue.poll()
                            }
                            txQueue.offer(chunk)
                        }
                    }
                }
            }, "PocAudioRecordThread").apply {
                priority = Thread.MAX_PRIORITY
                start()
            }
            Log.d(TAG, "Native AudioRecord started (16kHz 16-bit Mono, source=${audioRecord?.audioSource}, micGain=$micGain)")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to start AudioRecord: ${e.message}")
            isRecording = false
        }
    }

    @Synchronized
    fun stopRecording() {
        if (!isRecording) return
        isRecording = false
        setTransmitting(false)
        try {
            releaseAudioEffects()
            recordThread?.interrupt()
            recordThread = null
            txSenderThread?.interrupt()
            txSenderThread = null
            txQueue.clear()
            audioRecord?.stop()
            audioRecord?.release()
            audioRecord = null
            deactivateBluetoothSco()
            Log.d(TAG, "Native AudioRecord stopped")
        } catch (e: Exception) {
            Log.e(TAG, "Error stopping AudioRecord: ${e.message}")
        }
    }

    fun release() {
        stopRecording()
        isPlaying = false
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M && deviceCallback != null) {
                audioManager?.unregisterAudioDeviceCallback(deviceCallback)
                deviceCallback = null
            }
        } catch (e: Exception) {}
        try {
            playbackThread?.interrupt()
            playbackThread = null
            audioQueue.clear()
            audioTrack?.stop()
            audioTrack?.release()
            audioTrack = null
        } catch (e: Exception) {
            Log.e(TAG, "Error releasing AudioTrack: ${e.message}")
        }
    }
}
