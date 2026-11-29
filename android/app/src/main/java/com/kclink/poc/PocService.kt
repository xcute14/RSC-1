package com.kclink.poc

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.app.Service
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.content.pm.ServiceInfo
import android.media.AudioAttributes
import android.media.AudioFocusRequest
import android.media.AudioFormat
import android.media.AudioManager
import android.media.AudioTrack
import android.media.VolumeProvider
import android.media.session.MediaSession
import android.media.session.PlaybackState
import android.net.wifi.WifiManager
import android.os.Build
import android.os.Handler
import android.os.IBinder
import android.os.Looper
import android.os.PowerManager
import android.util.Log
import android.view.KeyEvent
import androidx.core.app.NotificationCompat

class PocService : Service() {

    companion object {
        private const val TAG = "PocService"
        private const val NOTIFICATION_ID = 9988
        private const val CHANNEL_ID = "kclink_poc_service_channel"

        @Volatile
        var isServiceRunning = false

        // Standard POC hardware button actions
        val POC_PTT_DOWN_ACTIONS = arrayOf(
            "android.intent.action.PTT.down",
            "com.zed3.ptt.action.PTT_DOWN",
            "android.intent.action.PTT_KEY_DOWN",
            "com.inrico.action.PTT_DOWN",
            "com.runbo.action.PTT_DOWN",
            "com.sbc.action.PTT_DOWN",
            "com.android.server.action.PTT.down"
        )

        val POC_PTT_UP_ACTIONS = arrayOf(
            "android.intent.action.PTT.up",
            "com.zed3.ptt.action.PTT_UP",
            "android.intent.action.PTT_KEY_UP",
            "com.inrico.action.PTT_UP",
            "com.runbo.action.PTT_UP",
            "com.sbc.action.PTT_UP",
            "com.android.server.action.PTT.up"
        )
    }

    private var wakeLock: PowerManager.WakeLock? = null
    private var wifiLock: WifiManager.WifiLock? = null
    private var mediaSession: MediaSession? = null
    private var mediaButtonSession: MediaSession? = null
    private var pocKeyReceiver: BroadcastReceiver? = null

    @Volatile
    private var isHoldingScreenOffPtt = false

    private val volumePttHandler = Handler(Looper.getMainLooper())
    private val volumePttReleaseRunnable = Runnable {
        Log.w(TAG, "Screen-off Volume PTT safety Time-Out-Timer (TOT) triggered")
        isHoldingScreenOffPtt = false
        MainActivity.instance?.triggerHardwarePtt(false)
    }

    private fun handleScreenOffVolumeAdjustment(direction: Int) {
        val main = MainActivity.instance ?: return
        if (!main.isHardwarePttActive()) return

        val configuredCode = main.getConfiguredPttCode().lowercase()
        val isTargetKeyDown = if (configuredCode.contains("up")) {
            direction > 0
        } else {
            // Default: Volume Down
            direction < 0
        }
        val isKeyUp = (direction == 0)

        if (main.isPttToggleMode) {
            // ================= TOGGLE MODE =================
            // Only KEY DOWN toggles PTT state. KEY UP (direction=0) is ignored.
            if (isTargetKeyDown) {
                isHoldingScreenOffPtt = false
                volumePttHandler.removeCallbacks(volumePttReleaseRunnable)
                Log.d(TAG, "Screen-off Volume key in TOGGLE mode: toggling PTT (direction=$direction)")
                main.triggerHardwarePtt(true)
            }
        } else {
            // ================= HOLD (PUSH-TO-TALK) MODE =================
            if (isTargetKeyDown) {
                // Key pressed DOWN: start transmitting immediately and latch hold state
                isHoldingScreenOffPtt = true
                volumePttHandler.removeCallbacks(volumePttReleaseRunnable)
                if (!main.isTransmittingActive()) {
                    Log.d(TAG, "Screen-off Volume key HOLD mode: PTT DOWN (direction=$direction)")
                    main.triggerHardwarePtt(true)
                }
                // Safety Time-Out-Timer (TOT): 90 seconds (standard radio protection if stuck in pocket)
                volumePttHandler.postDelayed(volumePttReleaseRunnable, 90_000L)
            } else if (isKeyUp) {
                // Key RELEASED (Android sends direction=0 on ACTION_UP): stop transmitting immediately!
                volumePttHandler.removeCallbacks(volumePttReleaseRunnable)
                if (isHoldingScreenOffPtt || main.isTransmittingActive()) {
                    Log.d(TAG, "Screen-off Volume key HOLD mode: PTT UP (key released, direction=0)")
                    isHoldingScreenOffPtt = false
                    main.triggerHardwarePtt(false)
                }
            }
        }
    }

    override fun onBind(intent: Intent?): IBinder? = null

    override fun onCreate() {
        super.onCreate()
        Log.d(TAG, "PocService onCreate - initializing background locks, receivers and audio session")
        acquireWakeLocks()
        initMediaSession()
        registerPocBroadcastReceiver()
        startForegroundNotification()
        isServiceRunning = true
    }

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        Log.d(TAG, "PocService onStartCommand")
        return START_STICKY
    }

    private fun acquireWakeLocks() {
        try {
            val powerManager = getSystemService(Context.POWER_SERVICE) as PowerManager
            wakeLock = powerManager.newWakeLock(
                PowerManager.PARTIAL_WAKE_LOCK,
                "kclink:poc_background_wakelock"
            ).apply {
                setReferenceCounted(false)
                acquire()
            }
            Log.d(TAG, "PARTIAL_WAKE_LOCK acquired successfully")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to acquire PARTIAL_WAKE_LOCK: ${e.message}")
        }

        try {
            val wifiManager = applicationContext.getSystemService(Context.WIFI_SERVICE) as WifiManager
            wifiLock = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
                wifiManager.createWifiLock(WifiManager.WIFI_MODE_FULL_LOW_LATENCY, "kclink:poc_wifilock")
            } else {
                @Suppress("DEPRECATION")
                wifiManager.createWifiLock(WifiManager.WIFI_MODE_FULL_HIGH_PERF, "kclink:poc_wifilock")
            }.apply {
                setReferenceCounted(false)
                acquire()
            }
            Log.d(TAG, "WifiLock acquired successfully")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to acquire WifiLock: ${e.message}")
        }
    }

    private fun handleMediaKeyCode(keyCode: Int, action: Int, repeatCount: Int): Boolean {
        val main = MainActivity.instance ?: return false
        if (main.isCapturingHardwareKey()) {
            if (action == KeyEvent.ACTION_DOWN) {
                if (repeatCount == 0 && main.captureHardwareKey(keyCode)) {
                    return true
                }
            } else if (action == KeyEvent.ACTION_UP) {
                return true
            }
        }

        if (main.isHardwarePttActive() && main.isMatchingPttKeyCode(keyCode)) {
            if (action == KeyEvent.ACTION_DOWN) {
                if (repeatCount == 0) {
                    main.triggerHardwarePtt(true)
                }
                return true
            } else if (action == KeyEvent.ACTION_UP) {
                if (!main.isPttToggleMode) {
                    main.triggerHardwarePtt(false)
                }
                return true
            }
        }
        return false
    }

    private fun initMediaSession() {
        try {
            val mediaPlaybackActions = PlaybackState.ACTION_PLAY or
                PlaybackState.ACTION_PAUSE or
                PlaybackState.ACTION_PLAY_PAUSE or
                PlaybackState.ACTION_SKIP_TO_NEXT or
                PlaybackState.ACTION_SKIP_TO_PREVIOUS

            val playbackState = PlaybackState.Builder()
                .setState(PlaybackState.STATE_PLAYING, 0, 1.0f)
                .setActions(mediaPlaybackActions)
                .build()

            val localAttrs = AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_MEDIA)
                .setContentType(AudioAttributes.CONTENT_TYPE_SPEECH)
                .build()

            val audioManager = getSystemService(Context.AUDIO_SERVICE) as AudioManager
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                val focusRequest = AudioFocusRequest.Builder(AudioManager.AUDIOFOCUS_GAIN)
                    .setAudioAttributes(localAttrs)
                    .setOnAudioFocusChangeListener { }
                    .build()
                audioManager.requestAudioFocus(focusRequest)
            } else {
                @Suppress("DEPRECATION")
                audioManager.requestAudioFocus(null, AudioManager.STREAM_MUSIC, AudioManager.AUDIOFOCUS_GAIN)
            }

            val sharedCallback = object : MediaSession.Callback() {
                override fun onMediaButtonEvent(mediaButtonIntent: Intent): Boolean {
                    val event = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
                        mediaButtonIntent.getParcelableExtra(Intent.EXTRA_KEY_EVENT, KeyEvent::class.java)
                    } else {
                        @Suppress("DEPRECATION")
                        mediaButtonIntent.getParcelableExtra(Intent.EXTRA_KEY_EVENT)
                    } ?: return false

                    Log.d(TAG, "MediaSession event: keyCode=${event.keyCode} action=${event.action}")
                    if (handleMediaKeyCode(event.keyCode, event.action, event.repeatCount)) {
                        return true
                    }
                    return super.onMediaButtonEvent(mediaButtonIntent)
                }

                override fun onPlay() {
                    Log.d(TAG, "MediaSession onPlay")
                    handleMediaKeyCode(KeyEvent.KEYCODE_MEDIA_PLAY, KeyEvent.ACTION_DOWN, 0)
                }

                override fun onPause() {
                    Log.d(TAG, "MediaSession onPause")
                    handleMediaKeyCode(KeyEvent.KEYCODE_MEDIA_PAUSE, KeyEvent.ACTION_DOWN, 0)
                }

                override fun onSkipToNext() {
                    Log.d(TAG, "MediaSession onSkipToNext")
                    handleMediaKeyCode(KeyEvent.KEYCODE_MEDIA_NEXT, KeyEvent.ACTION_DOWN, 0)
                }

                override fun onSkipToPrevious() {
                    Log.d(TAG, "MediaSession onSkipToPrevious")
                    handleMediaKeyCode(KeyEvent.KEYCODE_MEDIA_PREVIOUS, KeyEvent.ACTION_DOWN, 0)
                }
            }

            mediaSession = MediaSession(this, "KCLINK_PocMediaSession").apply {
                setCallback(sharedCallback)

                // Remote volume provider to capture Volume keys during screen-off
                val volumeProvider = object : VolumeProvider(VOLUME_CONTROL_RELATIVE, 100, 50) {
                    override fun onAdjustVolume(direction: Int) {
                        Log.d(TAG, "VolumeProvider onAdjustVolume: direction=$direction")
                        handleScreenOffVolumeAdjustment(direction)
                    }
                }
                setPlaybackToRemote(volumeProvider)
                setPlaybackState(playbackState)

                isActive = true
            }

            // Local MediaSession activated last so it sits on top for Bluetooth AVRCP Media buttons
            mediaButtonSession = MediaSession(this, "KCLINK_MediaButtonSession").apply {
                setCallback(sharedCallback)
                setPlaybackToLocal(localAttrs)
                setPlaybackState(playbackState)
                isActive = true
            }
            Log.d(TAG, "MediaSession initialized with Local MediaButton + Remote VolumeProvider")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to initialize MediaSession: ${e.message}")
        }
    }

    private fun registerPocBroadcastReceiver() {
        try {
            pocKeyReceiver = object : BroadcastReceiver() {
                override fun onReceive(context: Context?, intent: Intent?) {
                    val action = intent?.action ?: return
                    Log.d(TAG, "POC Broadcast received: action=$action")

                    val main = MainActivity.instance ?: return

                    if (action == Intent.ACTION_MEDIA_BUTTON) {
                        val keyEvent: KeyEvent? = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
                            intent.getParcelableExtra(Intent.EXTRA_KEY_EVENT, KeyEvent::class.java)
                        } else {
                            @Suppress("DEPRECATION")
                            intent.getParcelableExtra(Intent.EXTRA_KEY_EVENT)
                        }
                        if (keyEvent != null) {
                            if (main.isCapturingHardwareKey()) {
                                if (keyEvent.action == KeyEvent.ACTION_DOWN && keyEvent.repeatCount == 0) {
                                    main.captureHardwareKey(keyEvent.keyCode)
                                }
                                return
                            }
                            if (main.isHardwarePttActive() && main.isMatchingPttKeyCode(keyEvent.keyCode)) {
                                if (keyEvent.action == KeyEvent.ACTION_DOWN) {
                                    if (keyEvent.repeatCount == 0) main.triggerHardwarePtt(true)
                                } else if (keyEvent.action == KeyEvent.ACTION_UP) {
                                    if (!main.isPttToggleMode) {
                                        main.triggerHardwarePtt(false)
                                    }
                                }
                            }
                        }
                        return
                    }

                    if (!main.isHardwarePttActive()) return

                    if (POC_PTT_DOWN_ACTIONS.contains(action)) {
                        main.triggerHardwarePtt(true)
                    } else if (POC_PTT_UP_ACTIONS.contains(action)) {
                        if (!main.isPttToggleMode) {
                            main.triggerHardwarePtt(false)
                        }
                    }
                }
            }

            val filter = IntentFilter().apply {
                POC_PTT_DOWN_ACTIONS.forEach { addAction(it) }
                POC_PTT_UP_ACTIONS.forEach { addAction(it) }
                addAction(Intent.ACTION_MEDIA_BUTTON)
                priority = IntentFilter.SYSTEM_HIGH_PRIORITY
            }

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
                registerReceiver(pocKeyReceiver, filter, Context.RECEIVER_EXPORTED)
            } else {
                registerReceiver(pocKeyReceiver, filter)
            }
            Log.d(TAG, "Registered POC BroadcastReceiver for dedicated hardware PTT buttons")
        } catch (e: Exception) {
            Log.e(TAG, "Failed to register POC BroadcastReceiver: ${e.message}")
        }
    }

    private fun startForegroundNotification() {
        val channelName = "KCLINK RSC-1 Service"
        val notificationManager = getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val channel = NotificationChannel(
                CHANNEL_ID,
                channelName,
                NotificationManager.IMPORTANCE_LOW
            ).apply {
                description = "สแตนด์บายรับ/ส่งวิทยุสื่อสารตลอดเวลาแม้ดับหน้าจอ"
                setShowBadge(false)
            }
            notificationManager.createNotificationChannel(channel)
        }

        val launchIntent = Intent(this, MainActivity::class.java).apply {
            flags = Intent.FLAG_ACTIVITY_SINGLE_TOP or Intent.FLAG_ACTIVITY_CLEAR_TOP
        }
        val pendingIntent = PendingIntent.getActivity(
            this,
            0,
            launchIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or (if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) PendingIntent.FLAG_IMMUTABLE else 0)
        )

        val notification: Notification = NotificationCompat.Builder(this, CHANNEL_ID)
            .setContentTitle("KCLINK RSC-1")
            .setContentText("ออนไลน์สแตนด์บายรับ-ส่งเสียงวิทยุตลอดเวลา (กด PTT ได้แม้ดับหน้าจอ)")
            .setSmallIcon(R.mipmap.ic_launcher)
            .setContentIntent(pendingIntent)
            .setOngoing(true)
            .setPriority(NotificationCompat.PRIORITY_LOW)
            .setCategory(NotificationCompat.CATEGORY_SERVICE)
            .build()

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            startForeground(
                NOTIFICATION_ID,
                notification,
                ServiceInfo.FOREGROUND_SERVICE_TYPE_MICROPHONE or ServiceInfo.FOREGROUND_SERVICE_TYPE_MEDIA_PLAYBACK
            )
        } else {
            startForeground(NOTIFICATION_ID, notification)
        }
    }

    override fun onDestroy() {
        Log.d(TAG, "PocService onDestroy - releasing locks and receivers")
        isServiceRunning = false
        volumePttHandler.removeCallbacks(volumePttReleaseRunnable)

        try {
            pocKeyReceiver?.let { unregisterReceiver(it) }
            pocKeyReceiver = null
        } catch (e: Exception) {
            Log.e(TAG, "Error unregistering pocKeyReceiver: ${e.message}")
        }

        try {
            mediaButtonSession?.isActive = false
            mediaButtonSession?.release()
            mediaButtonSession = null
            mediaSession?.isActive = false
            mediaSession?.release()
            mediaSession = null
        } catch (e: Exception) {
            Log.e(TAG, "Error releasing MediaSession: ${e.message}")
        }

        try {
            if (wakeLock?.isHeld == true) {
                wakeLock?.release()
            }
            wakeLock = null
        } catch (e: Exception) {
            Log.e(TAG, "Error releasing WakeLock: ${e.message}")
        }

        try {
            if (wifiLock?.isHeld == true) {
                wifiLock?.release()
            }
            wifiLock = null
        } catch (e: Exception) {
            Log.e(TAG, "Error releasing WifiLock: ${e.message}")
        }

        super.onDestroy()
    }
}
