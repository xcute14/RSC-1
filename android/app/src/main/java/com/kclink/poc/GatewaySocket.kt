package com.kclink.poc

import android.os.Handler
import android.os.Looper
import android.util.Log
import okhttp3.*
import okio.ByteString
import okio.ByteString.Companion.toByteString
import java.util.concurrent.TimeUnit

class GatewaySocket(
    private val listener: SocketEventListener
) {
    interface SocketEventListener {
        fun onConnected()
        fun onDisconnected(reason: String)
        fun onWarning(reason: String)
        fun onWarningClear()
        fun onTextMessage(text: String)
        fun onBinaryMessage(data: ByteArray)
    }

    companion object {
        private const val TAG = "GatewaySocket"
        private const val WATCHDOG_INTERVAL_MS = 2000L
        private const val HEARTBEAT_WARN_TIMEOUT_MS = 5000L
        private const val HEARTBEAT_TIMEOUT_MS = 12000L
    }

    private var client: OkHttpClient = OkHttpClient.Builder()
        .connectTimeout(5, TimeUnit.SECONDS)
        .readTimeout(0, TimeUnit.MILLISECONDS)
        .pingInterval(0, TimeUnit.MILLISECONDS) // Disable OkHttp raw ping/pong: application PING/PONG handled by watchdogRunnable
        .build()

    private var webSocket: WebSocket? = null
    private var currentUrl: String = ""

    @Volatile
    private var isManualDisconnect = false

    @Volatile
    var isConnected: Boolean = false
        private set

    @Volatile
    var isConnecting: Boolean = false
        private set

    @Volatile
    var isTransmittingActive: Boolean = false

    @Volatile
    var activeUsername: String = ""

    @Volatile
    var activeSecurityCode: String = ""

    @Volatile
    private var lastReceivedTimestamp: Long = 0L

    fun refreshLastReceived() {
        lastReceivedTimestamp = System.currentTimeMillis()
    }

    private val mainHandler = Handler(Looper.getMainLooper())
    private var watchdogExecutor: java.util.concurrent.ScheduledExecutorService? = null
    private val watchdogRunnable = object : Runnable {
        override fun run() {
            if (isConnected && webSocket != null) {
                val isTx = isTransmittingActive || (MainActivity.instance?.isTransmitting == true)
                val now = System.currentTimeMillis()

                // During active PTT transmission, audio is streaming outbound so connection is alive
                if (isTx) {
                    lastReceivedTimestamp = now
                    // CRITICAL FIX: Do NOT send PING during active PTT transmission!
                    // The continuous audio binary stream already keeps the ESP32 connection & watchdog alive.
                    // Injecting text JSON PING frames concurrently into the binary stream causes ESP32 PONG collision and TCP frame corruption!
                } else {
                    // Send application-level PING with user identity only when idle
                    val user = if (activeUsername.isNotBlank()) activeUsername else (MainActivity.instance?.getCurrentUser() ?: "")
                    if (user.isNotBlank()) {
                        sendText("{\"type\":\"PING\",\"user\":\"$user\"}")
                    } else {
                        sendText("{\"type\":\"PING\"}")
                    }
                }

                val elapsed = now - lastReceivedTimestamp

                // 2. Check if remote ESP32 stopped responding (suppressed during active transmission)
                if (!isTx && elapsed > HEARTBEAT_TIMEOUT_MS) {
                    Log.w(TAG, "Heartbeat watchdog hard timeout ($elapsed ms > 12s). Server disconnected!")
                    val deadWs = webSocket
                    isConnected = false
                    isConnecting = false
                    webSocket = null
                    try {
                        deadWs?.cancel()
                    } catch (e: Exception) {}

                    if (!isManualDisconnect) {
                        listener.onDisconnected("ไม่สามารถติดต่อกล่องสถานีได้ (ขาดการติดต่อเกิน 12 วินาที)")
                    }
                    return
                } else if (!isTx && elapsed > HEARTBEAT_WARN_TIMEOUT_MS) {
                    // ขาดการติดต่อเกิน 5 วินาที: แจ้งเตือนหน้าปัด UI ทันทีโดยไม่ตัด Socket
                    if (!isManualDisconnect) {
                        listener.onWarning("ติดต่อ Server ไม่ได้เกิน 5 วินาที")
                    }
                } else {
                    // การติดต่อปกติ: เคลียร์คำเตือน
                    listener.onWarningClear()
                }
            }

            // Managed by background watchdogExecutor
        }
    }

    fun isSocketConnected(): Boolean = isConnected

    fun connect(url: String) {
        if (isConnected && currentUrl == url && webSocket != null) {
            Log.d(TAG, "Already connected to $url, sending USER_LOGIN to refresh state")
            if (activeUsername.isNotBlank()) {
                try {
                    val loginJson = org.json.JSONObject().apply {
                        put("type", "USER_LOGIN")
                        put("user", activeUsername)
                        put("security_code", activeSecurityCode)
                    }
                    webSocket?.send(loginJson.toString())
                    webSocket?.send("{\"type\":\"GET_USERS\"}")
                } catch (e: Exception) {
                    Log.e(TAG, "Error sending login refresh: " + e.message)
                }
            }
            return
        }
        if (isConnecting && currentUrl == url) {
            Log.d(TAG, "Already connecting to $url, ignoring redundant connect()")
            return
        }

        currentUrl = url
        isManualDisconnect = false
        isConnecting = true

        // Cancel old socket immediately (fail-fast, do not block or wait for close ACK on dead radio)
        stopWatchdog()
        val oldWs = webSocket
        webSocket = null
        isConnected = false
        try {
            oldWs?.cancel()
        } catch (e: Exception) {}

        Log.d(TAG, "Connecting to WebSocket: $url")
        val request = Request.Builder()
            .url(url)
            .build()

        webSocket = client.newWebSocket(request, object : WebSocketListener() {
            override fun onOpen(ws: WebSocket, response: Response) {
                if (ws !== this@GatewaySocket.webSocket) {
                    Log.w(TAG, "onOpen received for obsolete WebSocket, ignoring.")
                    return
                }
                Log.d(TAG, "WebSocket connected successfully!")
                isConnecting = false
                isConnected = true
                lastReceivedTimestamp = System.currentTimeMillis()
                startWatchdog()
                if (activeUsername.isNotBlank()) {
                    try {
                        val loginJson = org.json.JSONObject().apply {
                            put("type", "USER_LOGIN")
                            put("user", activeUsername)
                            put("security_code", activeSecurityCode)
                        }
                        ws.send(loginJson.toString())
                        ws.send("{\"type\":\"GET_USERS\"}")
                    } catch (e: Exception) {
                        Log.e(TAG, "Error sending auto-login: ${e.message}")
                    }
                }
                listener.onConnected()
            }

            override fun onMessage(ws: WebSocket, text: String) {
                if (ws !== this@GatewaySocket.webSocket) return
                lastReceivedTimestamp = System.currentTimeMillis()
                listener.onTextMessage(text)
            }

            override fun onMessage(ws: WebSocket, bytes: ByteString) {
                if (ws !== this@GatewaySocket.webSocket) return
                lastReceivedTimestamp = System.currentTimeMillis()
                listener.onBinaryMessage(bytes.toByteArray())
            }

            override fun onClosing(ws: WebSocket, code: Int, reason: String) {
                if (ws !== this@GatewaySocket.webSocket) return
                Log.d(TAG, "WebSocket closing: $code / $reason")
                ws.close(1000, null)
            }

            override fun onClosed(ws: WebSocket, code: Int, reason: String) {
                if (ws !== this@GatewaySocket.webSocket) {
                    Log.d(TAG, "onClosed received for obsolete WebSocket, ignoring ($reason)")
                    return
                }
                Log.d(TAG, "WebSocket closed: $reason")
                stopWatchdog()
                val wasConnected = isConnected
                isConnecting = false
                isConnected = false
                webSocket = null
                if (!isManualDisconnect && wasConnected) {
                    listener.onDisconnected(reason.ifEmpty { "การเชื่อมต่อปิดตัวลง" })
                }
            }

            override fun onFailure(ws: WebSocket, t: Throwable, response: Response?) {
                if (ws !== this@GatewaySocket.webSocket) {
                    Log.d(TAG, "onFailure received for obsolete WebSocket, ignoring (${t.message})")
                    return
                }
                Log.e(TAG, "WebSocket error: ${t.message}")
                stopWatchdog()
                val wasConnected = isConnected
                isConnecting = false
                isConnected = false
                webSocket = null
                if (!isManualDisconnect) {
                    listener.onDisconnected(t.message ?: "ข้อผิดพลาดการเชื่อมต่อ")
                }
            }
        })
    }

    private fun startWatchdog() {
        stopWatchdog()
        watchdogExecutor = java.util.concurrent.Executors.newSingleThreadScheduledExecutor { r ->
            Thread(r, "PocWatchdogThread").apply { isDaemon = true }
        }
        watchdogExecutor?.scheduleWithFixedDelay(
            watchdogRunnable,
            WATCHDOG_INTERVAL_MS,
            WATCHDOG_INTERVAL_MS,
            java.util.concurrent.TimeUnit.MILLISECONDS
        )
    }

    private fun stopWatchdog() {
        try {
            watchdogExecutor?.shutdownNow()
            watchdogExecutor = null
        } catch (e: Exception) {}
        mainHandler.removeCallbacks(watchdogRunnable)
    }

    fun sendText(text: String) {
        if (!isConnected && !text.contains("USER_LOGIN") && !text.contains("PING")) {
            return
        }
        lastReceivedTimestamp = System.currentTimeMillis()
        try {
            webSocket?.send(text)
        } catch (e: Exception) {
            Log.e(TAG, "sendText error: ${e.message}")
        }
    }

    fun sendBinary(data: ByteArray) {
        if (!isConnected) return
        val ws = webSocket ?: return
        if (ws.queueSize() > 16384L) {
            // Buffer overrun protection: drop frame if network queue backs up > 16KB, matching Web Browser (ws.bufferedAmount > 8192)
            return
        }
        lastReceivedTimestamp = System.currentTimeMillis()
        try {
            ws.send(data.toByteString())
        } catch (e: Exception) {
            Log.e(TAG, "sendBinary error: " + e.message)
        }
    }

    fun forceDisconnect(reason: String) {
        stopWatchdog()
        val wasConnected = isConnected
        isConnecting = false
        isConnected = false
        val oldWs = webSocket
        webSocket = null
        try {
            oldWs?.cancel()
        } catch (e: Exception) {}
        listener.onDisconnected(reason)
    }

    fun disconnect() {
        isManualDisconnect = true
        stopWatchdog()
        isConnecting = false
        isConnected = false
        val oldWs = webSocket
        webSocket = null
        try {
            oldWs?.close(1000, "User logout")
        } catch (e: Exception) {
            try { oldWs?.cancel() } catch (ex: Exception) {}
            Log.e(TAG, "Error closing WebSocket: ${e.message}")
        }
    }
}
