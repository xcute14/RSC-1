package com.kclink.poc



import android.Manifest

import android.content.Context

import android.content.Intent

import android.content.pm.PackageManager

import android.net.Uri

import android.os.Build

import android.os.Bundle

import android.os.Handler

import android.os.Looper
import android.os.PowerManager
import android.os.VibrationEffect
import android.os.Vibrator

import android.view.KeyEvent

import android.view.WindowManager

import android.webkit.JavascriptInterface

import android.webkit.PermissionRequest

import android.webkit.ValueCallback

import android.webkit.WebChromeClient

import android.webkit.WebSettings

import android.webkit.WebView

import android.webkit.WebViewClient

import android.widget.Toast

import androidx.activity.result.ActivityResultLauncher

import androidx.activity.result.contract.ActivityResultContracts

import androidx.appcompat.app.AppCompatActivity

import androidx.core.app.ActivityCompat

import androidx.core.content.ContextCompat

import androidx.core.content.FileProvider

import kotlinx.coroutines.CoroutineScope

import kotlinx.coroutines.Dispatchers

import kotlinx.coroutines.launch

import okhttp3.OkHttpClient

import okhttp3.Request

import okhttp3.Response

import okhttp3.WebSocket

import okhttp3.WebSocketListener

import android.net.ConnectivityManager

import android.net.NetworkCapabilities

import android.net.Network

import android.net.NetworkRequest

import java.util.concurrent.CountDownLatch

import java.util.concurrent.TimeUnit

import java.io.File

import android.os.Environment

import android.provider.Settings

import android.media.AudioManager

import android.media.ToneGenerator

import android.util.Log

import org.json.JSONObject



class MainActivity : AppCompatActivity(), GatewaySocket.SocketEventListener {



    private lateinit var webView: WebView

    private lateinit var audioEngine: AudioEngine

    private lateinit var rxVoiceRecorder: RxVoiceRecorder

    private lateinit var gatewaySocket: GatewaySocket

    private var vibrator: Vibrator? = null



    private var filePathCallback: ValueCallback<Array<Uri>>? = null

    private val fileChooserLauncher: ActivityResultLauncher<Intent> = registerForActivityResult(

        ActivityResultContracts.StartActivityForResult()

    ) { result ->

        if (result.resultCode == RESULT_OK) {

            val intentData = result.data

            val uris: Array<Uri>? = when {

                intentData?.clipData != null -> {

                    val count = intentData.clipData!!.itemCount

                    Array(count) { i -> intentData.clipData!!.getItemAt(i).uri }

                }

                intentData?.data != null -> arrayOf(intentData.data!!)

                else -> null

            }

            filePathCallback?.onReceiveValue(uris)

        } else {

            filePathCallback?.onReceiveValue(null)

        }

        filePathCallback = null

    }

    private var pendingExportTextContent: String? = null

    private val exportTextFileLauncher: ActivityResultLauncher<Intent> = registerForActivityResult(
        ActivityResultContracts.StartActivityForResult()
    ) { result ->
        val content = pendingExportTextContent
        pendingExportTextContent = null
        if (result.resultCode == RESULT_OK && content != null) {
            val uri = result.data?.data
            if (uri != null) {
                try {
                    contentResolver.openOutputStream(uri)?.use { os ->
                        os.write(content.toByteArray(Charsets.UTF_8))
                        os.flush()
                    }
                    Toast.makeText(this@MainActivity, "ส่งออกไฟล์เรียบร้อยแล้ว", Toast.LENGTH_SHORT).show()
                } catch (e: Exception) {
                    Log.e("MainActivity", "exportTextFile write error", e)
                    Toast.makeText(this@MainActivity, "บันทึกไฟล์ไม่สำเร็จ: ${e.message}", Toast.LENGTH_SHORT).show()
                }
            }
        }
    }



    // Session state moved to companion object + SharedPreferences for lifecycle survival

    @Volatile

    var isTransmitting = false

    @Volatile

    private var isCapturingKey = false

    @Volatile

    private var configuredPttCode: String = "AudioVolumeDown"

    @Volatile

    private var isHardwarePttEnabled: Boolean = true

    @Volatile
    var isPttToggleMode: Boolean = false

    @Volatile
    var currentSecurityCode: String = ""



    private var connectivityManager: ConnectivityManager? = null

    private var networkCallback: ConnectivityManager.NetworkCallback? = null



    private fun registerNetworkCallback() {

        try {

            connectivityManager = getSystemService(Context.CONNECTIVITY_SERVICE) as? ConnectivityManager

            val request = NetworkRequest.Builder()

                .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)

                .build()



            networkCallback = object : ConnectivityManager.NetworkCallback() {

                override fun onAvailable(network: Network) {

                    Log.d("MainActivity", "Zello-Style NetworkCallback: Internet RESTORED! Triggering instant reconnect...")

                    runOnUiThread {

                        if (isUserLoggedIn && gatewayHost.isNotEmpty()) {

                            triggerReconnectNow()

                        }

                    }

                }



                override fun onLost(network: Network) {

                    Log.d("MainActivity", "Zello-Style NetworkCallback: Internet LOST! Cancelling socket immediately...")

                    runOnUiThread {

                        if (isTransmitting) {

                            handlePttUp()

                        }

                        if (::gatewaySocket.isInitialized) {

                            gatewaySocket.forceDisconnect("ขาดการเชื่อมต่ออินเทอร์เน็ต (Wi-Fi หลุด)")

                        }

                    }

                }

            }

            networkCallback?.let {

                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) {
                    connectivityManager?.registerDefaultNetworkCallback(it)
                } else {
                    connectivityManager?.registerNetworkCallback(request, it)
                }

            }

            Log.d("MainActivity", "NetworkCallback registered successfully")

        } catch (e: Exception) {

            Log.w("MainActivity", "Failed to register NetworkCallback: ${e.message}")

        }

    }



    private fun unregisterNetworkCallback() {

        try {

            networkCallback?.let {

                connectivityManager?.unregisterNetworkCallback(it)

            }

            networkCallback = null

        } catch (e: Exception) {}

    }



    fun triggerReconnectNow() {
        reconnectHandler.removeCallbacks(reconnectRunnable)
        if (!gatewaySocket.isSocketConnected() && !gatewaySocket.isConnecting) {
            reconnectHandler.post(reconnectRunnable)
        }
    }



    private val reconnectHandler = Handler(Looper.getMainLooper())

    private val reconnectRunnable = object : Runnable {

        override fun run() {

            if (!isUserLoggedIn) {

                return

            }

            if (!gatewaySocket.isSocketConnected() && !gatewaySocket.isConnecting && gatewayHost.isNotEmpty()) {

                Log.d("MainActivity", "Auto-reconnecting to $gatewayHost:$gatewayPort...")

                var cleanHost = gatewayHost.replace(Regex("^https?://", RegexOption.IGNORE_CASE), "")

                    .replace(Regex("^wss?://", RegexOption.IGNORE_CASE), "")

                    .trim()

                    .split("/")[0]

                var p = gatewayPort.toIntOrNull() ?: 80

                if (cleanHost.contains(":")) {

                    val parts = cleanHost.split(":")

                    cleanHost = parts[0]

                    val customPort = parts[1].toIntOrNull()

                    if (customPort != null) p = customPort

                }

                gatewaySocket.connect("ws://$cleanHost:$p/ws")


            }

        }

    }



    companion object {

        private const val PERMISSION_REQ_CODE = 1001

        @Volatile

        var instance: MainActivity? = null

        @Volatile
        var isUserLoggedIn: Boolean = false

        @Volatile
        var currentUser: String = "ANDROID"

        @Volatile
        var gatewayHost: String = "192.168.1.245"

        @Volatile
        var gatewayPort: String = "80"

    }



    override fun onCreate(savedInstanceState: Bundle?) {

        super.onCreate(savedInstanceState)

        instance = this

        setContentView(R.layout.activity_main)



        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O_MR1) {

            setShowWhenLocked(true)

            setTurnScreenOn(true)

        } else {

            @Suppress("DEPRECATION")

            window.addFlags(

                WindowManager.LayoutParams.FLAG_SHOW_WHEN_LOCKED or

                WindowManager.LayoutParams.FLAG_DISMISS_KEYGUARD or

                WindowManager.LayoutParams.FLAG_TURN_SCREEN_ON

            )

        }



        val prefs = getSharedPreferences("kclink_poc", Context.MODE_PRIVATE)
        currentSecurityCode = (prefs.getString("security_code", "") ?: "").replace(Regex("\\s+"), "")
        if (!isUserLoggedIn) {
            isUserLoggedIn = prefs.getBoolean("is_logged_in", false)
            val savedUser = prefs.getString("current_user", "") ?: ""
            if (savedUser.isNotBlank()) currentUser = savedUser
            val savedHost = prefs.getString("gateway_host", "") ?: ""
            if (savedHost.isNotBlank()) gatewayHost = savedHost
            val savedPort = prefs.getString("gateway_port", "80") ?: "80"
            if (savedPort.isNotBlank()) gatewayPort = savedPort
        }

        vibrator = getSystemService(Context.VIBRATOR_SERVICE) as? Vibrator

        audioEngine = AudioEngine(this).apply {
            onMicDeviceChanged = { micLabel ->
                runOnUiThread {
                    try {
                        val safeLbl = JSONObject.quote(micLabel)
                        webView.evaluateJavascript(
                            "if (!isTxActive && typeof updateMicUI === 'function') updateMicUI('ready', $safeLbl);",
                            null
                        )
                    } catch (e: Exception) {}
                }
            }
        }

        gatewaySocket = GatewaySocket(this)
        gatewaySocket.activeSecurityCode = currentSecurityCode

        rxVoiceRecorder = RxVoiceRecorder(this).apply {
            onClipSavedListener = {
                try {
                    webView.evaluateJavascript("if (typeof onNativeRxClipSaved === 'function') onNativeRxClipSaved();", null)
                } catch (_: Exception) {}
            }
            onPlaybackEndedListener = {
                try {
                    webView.evaluateJavascript("if (typeof onNativeRxPlaybackEnded === 'function') onNativeRxPlaybackEnded();", null)
                } catch (_: Exception) {}
            }
        }
        if (currentUser.isNotBlank()) {
            gatewaySocket.activeUsername = currentUser
        }



        // กำหนดให้ปุ่มปรับระดับเสียงของเครื่องควบคุม Media Volume (STREAM_MUSIC) โดยตรง
        volumeControlStream = AudioManager.STREAM_MUSIC
        ensureNormalAudioMode()
        acquireLowLatencyWifiLock()

        setupWebView()

        checkPermissions()

        registerNetworkCallback()

    }



    private fun checkPermissions() {

        val permissions = mutableListOf(Manifest.permission.RECORD_AUDIO)

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {

            permissions.add(Manifest.permission.POST_NOTIFICATIONS)

        }

        val needed = permissions.filter {

            ContextCompat.checkSelfPermission(this, it) != PackageManager.PERMISSION_GRANTED

        }

        if (needed.isNotEmpty()) {

            ActivityCompat.requestPermissions(this, needed.toTypedArray(), PERMISSION_REQ_CODE)

        }

        ensureBatteryOptimizationIgnored()

    }

    private fun ensureBatteryOptimizationIgnored() {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.M) return
        try {
            val pm = getSystemService(Context.POWER_SERVICE) as? PowerManager ?: return
            if (!pm.isIgnoringBatteryOptimizations(packageName)) {
                val intent = Intent(android.provider.Settings.ACTION_REQUEST_IGNORE_BATTERY_OPTIMIZATIONS).apply {
                    data = Uri.parse("package:$packageName")
                }
                startActivity(intent)
            }
        } catch (e: Exception) {
            Log.w("MainActivity", "Battery optimization request skipped: ${e.message}")
        }
    }



    private fun setupWebView() {

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.KITKAT) {

            WebView.setWebContentsDebuggingEnabled(true)

        }

        webView = findViewById(R.id.webView)

        val settings = webView.settings

        settings.javaScriptEnabled = true

        settings.domStorageEnabled = true

        settings.allowFileAccess = true
        settings.allowContentAccess = true
        settings.allowFileAccessFromFileURLs = true
        settings.allowUniversalAccessFromFileURLs = true

        settings.mediaPlaybackRequiresUserGesture = false

        settings.cacheMode = WebSettings.LOAD_NO_CACHE

        settings.useWideViewPort = true

        settings.loadWithOverviewMode = true



        webView.webChromeClient = object : WebChromeClient() {
            override fun onPermissionRequest(request: PermissionRequest?) {
                runOnUiThread {
                    if (request == null) return@runOnUiThread
                    // ปฏิเสธสิทธิ์ AUDIO_CAPTURE ของ WebView เพื่อไม่ให้ Chromium เปิดไมค์ซ้อนในโหมด MODE_IN_COMMUNICATION
                    // ซึ่งจะไปกระตุ้นวงจรตัดเสียงสะท้อน (Hardware AEC / Audio Ducking) ให้กดหรี่เสียงลำโพงตอนรับวิทยุ (RADIO_RX)
                    val nonAudioResources = request.resources.filter {
                        it != PermissionRequest.RESOURCE_AUDIO_CAPTURE
                    }.toTypedArray()
                    if (nonAudioResources.isNotEmpty()) {
                        request.grant(nonAudioResources)
                    } else {
                        request.deny()
                    }
                    ensureNormalAudioMode()
                }
            }



            override fun onShowFileChooser(

                webView: WebView?,

                filePathCallback: ValueCallback<Array<Uri>>?,

                fileChooserParams: FileChooserParams?

            ): Boolean {

                this@MainActivity.filePathCallback?.onReceiveValue(null)

                this@MainActivity.filePathCallback = filePathCallback



                var intent = fileChooserParams?.createIntent()

                if (intent == null) {

                    intent = Intent(Intent.ACTION_GET_CONTENT).apply {

                        type = "audio/*"

                        addCategory(Intent.CATEGORY_OPENABLE)

                    }

                }

                if (!intent.hasExtra(Intent.EXTRA_MIME_TYPES)) {

                    intent.putExtra(

                        Intent.EXTRA_MIME_TYPES,

                        arrayOf("audio/*", "audio/mpeg", "audio/mp3", "audio/wav", "audio/ogg", "audio/x-wav", "audio/m4a")

                    )

                }

                try {

                    fileChooserLauncher.launch(Intent.createChooser(intent, "เลือกไฟล์เสียงวิทยุ"))

                    return true

                } catch (e: Exception) {

                    Log.e("MainActivity", "Failed to launch file chooser", e)

                    this@MainActivity.filePathCallback?.onReceiveValue(null)

                    this@MainActivity.filePathCallback = null

                    return false

                }

            }

        }

        webView.webViewClient = object : WebViewClient() {

            override fun onPageFinished(view: WebView?, url: String?) {

                super.onPageFinished(view, url)

                injectNativeBridge()

            }

        }



        webView.addJavascriptInterface(WebAppInterface(), "NativeBridge")

        webView.clearCache(true)

        webView.loadUrl("file:///android_asset/index.html")

    }



    private fun injectNativeBridge() {
        val dm = resources.displayMetrics
        val widthDp = (dm.widthPixels / dm.density).toInt()
        val heightDp = (dm.heightPixels / dm.density).toInt()
        val density = dm.density
        val user = if (isUserLoggedIn) currentUser else ""
        val loggedIn = isUserLoggedIn && user.isNotBlank()
        val js = """
            (function() {
                window.IS_NATIVE_ANDROID = true;
                window.ANDROID_SCREEN_WIDTH_DP = $widthDp;
                window.ANDROID_SCREEN_HEIGHT_DP = $heightDp;
                window.ANDROID_SCREEN_DENSITY = $density;
                console.log("[NATIVE] Android Native Audio Bridge Initialized! Screen: " + $widthDp + "x" + $heightDp + " dp");
                if (typeof applyAndroidAppLayout === 'function') {
                    applyAndroidAppLayout($widthDp, $heightDp);
                }
                const savedPttCode = localStorage.getItem("kclink_ptt_code") || "AudioVolumeDown";
                if (window.NativeBridge && window.NativeBridge.updateConfiguredPttKey) {
                    window.NativeBridge.updateConfiguredPttKey(savedPttCode);
                }
                const savedHwPtt = (localStorage.getItem("kclink_use_hw_ptt") !== "false");
                if (window.NativeBridge && window.NativeBridge.setHardwarePttEnabled) {
                    window.NativeBridge.setHardwarePttEnabled(savedHwPtt);
                }
                if (typeof applyAudioGains === 'function') {
                    applyAudioGains();
                }
                if ($loggedIn && "$user".length > 0) {
                    console.log("[NATIVE] Restoring already active session: $user");
                    myCallsign = "$user";
                    isLoggedIn = true;
                    sessionStorage.setItem("kclink_callsign", "$user");
                    if (typeof updateAuthUI === 'function') updateAuthUI();
                    if (typeof updateOperatorStatus === 'function') updateOperatorStatus('STANDBY');
                    if (typeof updateHeaderConnectionUI === 'function') updateHeaderConnectionUI(true);
                }
            })();
        """.trimIndent()
        webView.evaluateJavascript(js, null)
    }



    inner class WebAppInterface {

        @JavascriptInterface
        fun isNativeLoggedIn(): Boolean = isUserLoggedIn

        @JavascriptInterface
        fun getNativeCallsign(): String = if (isUserLoggedIn) currentUser else ""

        @JavascriptInterface
        fun getScreenWidthDp(): Int {

            val dm = resources.displayMetrics

            return (dm.widthPixels / dm.density).toInt()

        }



        @JavascriptInterface

        fun getScreenHeightDp(): Int {

            val dm = resources.displayMetrics

            return (dm.heightPixels / dm.density).toInt()

        }



        @JavascriptInterface

        fun startPtt() {

            runOnUiThread {

                handlePttDown()

            }

        }



        @JavascriptInterface

        fun stopPtt() {

            runOnUiThread {

                handlePttUp()

            }

        }



        @JavascriptInterface

        fun setKeyCaptureMode(capturing: Boolean) {

            runOnUiThread {
                isCapturingKey = capturing
                if (capturing && !PocService.isServiceRunning) {
                    startPocBackgroundService()
                }
                Log.d("MainActivity", "NativeBridge: setKeyCaptureMode=$capturing")
            }

        }



        @JavascriptInterface

        fun updateConfiguredPttKey(code: String) {

            runOnUiThread {

                configuredPttCode = code

                Log.d("MainActivity", "NativeBridge: updateConfiguredPttKey=$code")

            }

        }



        @JavascriptInterface

        fun setHardwarePttEnabled(enabled: Boolean) {

            runOnUiThread {

                isHardwarePttEnabled = enabled

                Log.d("MainActivity", "NativeBridge: setHardwarePttEnabled=$enabled")

            }

        }



        @JavascriptInterface
        fun updatePttToggleMode(enabled: Boolean) {
            runOnUiThread {
                isPttToggleMode = enabled
                Log.d("MainActivity", "NativeBridge: updatePttToggleMode=$enabled")
            }
        }

        @JavascriptInterface
        fun setServerSecurityCode(code: String) {
            val clean = code.replace(Regex("\\s+"), "")
            currentSecurityCode = clean
            if (::gatewaySocket.isInitialized) {
                gatewaySocket.activeSecurityCode = clean
            }
            getSharedPreferences("kclink_poc", Context.MODE_PRIVATE)
                .edit()
                .putString("security_code", clean)
                .apply()
        }

        @JavascriptInterface

        fun setLoginState(loggedIn: Boolean, callsign: String) {

            runOnUiThread {

                isUserLoggedIn = loggedIn

                if (callsign.isNotBlank()) {

                    currentUser = callsign

                    gatewaySocket.activeUsername = currentUser

                }

                val prefs = getSharedPreferences("kclink_poc", Context.MODE_PRIVATE)
                prefs.edit()
                    .putBoolean("is_logged_in", loggedIn)
                    .putString("current_user", currentUser)
                    .putString("gateway_host", gatewayHost)
                    .putString("gateway_port", gatewayPort)
                    .apply()


                if (loggedIn) {

                    startPocBackgroundService()

                    if (gatewaySocket.isSocketConnected() && currentUser.isNotBlank()) {

                        val loginJson = JSONObject().apply {

                            put("type", "USER_LOGIN")

                            put("user", currentUser)

                            put("security_code", currentSecurityCode)

                        }

                        gatewaySocket.sendText(loginJson.toString())

                        gatewaySocket.sendText("{\"type\":\"GET_USERS\"}")

                    }

                } else {

                    if (isTransmitting) {

                        handlePttUp()

                    }

                    stopPocBackgroundService()

                    reconnectHandler.removeCallbacks(reconnectRunnable)

                }

                Log.d("MainActivity", "NativeBridge: setLoginState=$loggedIn, user=$currentUser")

            }

        }



        @JavascriptInterface

        fun connectGateway(host: String, port: String, callsign: String) {

            runOnUiThread {

                gatewayHost = host.ifEmpty { "192.168.1.245" }

                gatewayPort = port.ifEmpty { "80" }

                currentUser = callsign.ifEmpty { "E20JMO" }

                gatewaySocket.activeUsername = currentUser

                isUserLoggedIn = true

                startPocBackgroundService()



                var cleanHost = gatewayHost.replace(Regex("^https?://", RegexOption.IGNORE_CASE), "")

                    .replace(Regex("^wss?://", RegexOption.IGNORE_CASE), "")

                    .trim()

                    .split("/")[0]



                var finalPort = gatewayPort.toIntOrNull() ?: 80

                if (cleanHost.contains(":")) {

                    val parts = cleanHost.split(":")

                    cleanHost = parts[0]

                    val p = parts[1].toIntOrNull()

                    if (p != null) finalPort = p

                }



                val url = "ws://$cleanHost:$finalPort/ws"

                Log.d("MainActivity", "NativeBridge connecting to: $url")

                gatewaySocket.connect(url)

            }

        }



        @JavascriptInterface

        fun isStationConnected(): Boolean {

            return gatewaySocket.isSocketConnected()

        }



        @JavascriptInterface

        fun sendWsCommand(jsonStr: String) {

            runOnUiThread {

                try {

                    if (::gatewaySocket.isInitialized && gatewaySocket.isSocketConnected()) {

                        gatewaySocket.sendText(jsonStr)

                    }

                } catch (e: Exception) {

                    Log.e("MainActivity", "sendWsCommand error: ${e.message}")

                }

            }

        }



        @JavascriptInterface

        fun disconnectGateway() {

            runOnUiThread {

                if (isUserLoggedIn && currentUser.isNotBlank()) {

                    try {

                        val logoutJson = JSONObject().apply {

                            put("type", "USER_LOGOUT")

                            put("user", currentUser)

                        }

                        gatewaySocket.sendText(logoutJson.toString())

                    } catch (e: Exception) {}

                }

                isUserLoggedIn = false

                stopPocBackgroundService()

                reconnectHandler.removeCallbacks(reconnectRunnable)

                gatewaySocket.disconnect()

            }

        }



        @JavascriptInterface

        fun isAccessibilityServiceEnabled(): Boolean {

            return isAccessibilityServiceGranted()

        }



        @JavascriptInterface

        fun openAccessibilitySettings() {

            runOnUiThread {

                try {

                    val intent = Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS).apply {

                        addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)

                    }

                    startActivity(intent)

                    Toast.makeText(this@MainActivity, "กรุณาเปิดสิทธิ์การเข้าถึง (Accessibility) สำหรับ 'KCLINK RSC-1'", Toast.LENGTH_LONG).show()

                } catch (e: Exception) {

                    Log.e("MainActivity", "Failed to open accessibility settings", e)

                }

            }

        }



        @JavascriptInterface

        fun testConnection(host: String, portStr: String): String {

            var cleanHost = host.replace(Regex("^https?://", RegexOption.IGNORE_CASE), "")

                .replace(Regex("^wss?://", RegexOption.IGNORE_CASE), "")

                .trim()

                .split("/")[0]



            var port = portStr.toIntOrNull() ?: 80

            if (cleanHost.contains(":")) {

                val parts = cleanHost.split(":")

                cleanHost = parts[0]

                val p = parts[1].toIntOrNull()

                if (p != null) port = p

            }



            if (cleanHost.isEmpty()) {

                return "กรุณาระบุชื่อ Host หรือ IP ปลายทาง"

            }



            // 1. ตรวจสอบกรณีเลือก Local IP (เช่น 192.168.x.x, 10.x.x.x) แต่โทรศัพท์กำลังใช้ Cellular / Mobile Data นอกบ้าน

            val isLocalIp = cleanHost.startsWith("192.168.") || cleanHost.startsWith("10.") ||

                    cleanHost.startsWith("127.") || cleanHost.equals("localhost", ignoreCase = true)

            if (isLocalIp) {

                try {

                    val connMgr = getSystemService(Context.CONNECTIVITY_SERVICE) as ConnectivityManager

                    val activeNetwork = connMgr.activeNetwork

                    val caps = connMgr.getNetworkCapabilities(activeNetwork)

                    val isWifi = caps?.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) == true

                    val isEthernet = caps?.hasTransport(NetworkCapabilities.TRANSPORT_ETHERNET) == true

                    if (!isWifi && !isEthernet) {

                        return "คุณกำลังใช้งานอินเทอร์เน็ตมือถือนอกบ้าน ไม่สามารถติดต่อ IP ภายในบ้าน ($cleanHost:$port) ได้ กรุณาเชื่อมต่อ Wi-Fi ที่บ้าน หรือเลือกโปรไฟล์ Server DDNS/Cloud"

                    }

                } catch (e: Exception) {

                    Log.w("MainActivity", "Error checking network transport: ${e.message}")

                }

            }



            // 2. ทดสอบการเชื่อมต่อระดับ Application Layer (HTTP /api/status หรือ WebSocket Handshake)

            return try {

                val client = OkHttpClient.Builder()

                    .connectTimeout(3000, TimeUnit.MILLISECONDS)

                    .readTimeout(3000, TimeUnit.MILLISECONDS)

                    .writeTimeout(3000, TimeUnit.MILLISECONDS)

                    .build()



                // 2.1 ลองเรียก HTTP GET /api/status ก่อน (ESP32-S3 ของ KCLINK มี endpoint นี้)

                var httpOk = false

                var httpErrorReason = ""

                try {

                    val request = Request.Builder()

                        .url("http://$cleanHost:$port/api/status")

                        .header("User-Agent", "KCLINK-RSC1-Android")

                        .build()

                    val resp = client.newCall(request).execute()

                    if (resp.isSuccessful) {

                        val bodyText = resp.body?.string() ?: ""

                        if (bodyText.contains("status") || bodyText.contains("OK") || bodyText.contains("model") || bodyText.contains("ICOM")) {

                            return "OK"

                        }

                    }

                } catch (e: Exception) {

                    httpErrorReason = e.message ?: e.javaClass.simpleName

                }



                // 2.2 ลองเรียก HTTP GET / (กรณีหน้าเว็บ LittleFS)

                try {

                    val requestRoot = Request.Builder()

                        .url("http://$cleanHost:$port/")

                        .header("User-Agent", "KCLINK-RSC1-Android")

                        .build()

                    val resp = client.newCall(requestRoot).execute()

                    if (resp.isSuccessful) {

                        val bodyText = resp.body?.string() ?: ""

                        if (bodyText.contains("POC-LINK") || bodyText.contains("KCLINK") || bodyText.contains("Radio") || bodyText.contains("ICOM")) {

                            return "OK"

                        }

                    }

                } catch (e: Exception) {}



                // 2.3 ทดสอบตัวจริง: ทำ WebSocket Handshake ไปที่ ws://$cleanHost:$port/ws

                val latch = CountDownLatch(1)

                var wsSuccess = false

                var wsFailureMsg = ""



                val wsRequest = Request.Builder()

                    .url("ws://$cleanHost:$port/ws")

                    .build()



                val testWs = client.newWebSocket(wsRequest, object : WebSocketListener() {

                    override fun onOpen(webSocket: WebSocket, response: Response) {

                        wsSuccess = true

                        webSocket.close(1000, "probe_done")

                        latch.countDown()

                    }



                    override fun onFailure(webSocket: WebSocket, t: Throwable, response: Response?) {

                        wsFailureMsg = when (t) {

                            is java.net.UnknownHostException -> "ไม่พบชื่อโฮสต์นี้ (Unknown Host) โปรดตรวจสอบชื่อ DDNS"

                            is java.net.SocketTimeoutException -> "หมดเวลาเชื่อมต่อ (Timeout 3s) กล่องสถานีไม่ตอบสนอง"

                            is java.net.ConnectException -> "การเชื่อมต่อถูกปฏิเสธ (Connection Refused) พอร์ต $port ปิดอยู่ หรือยังไม่ได้เปิดกล่องสถานี"

                            else -> t.message ?: "ไม่สามารถติดต่อ WebSocket ปลายทางได้"

                        }

                        latch.countDown()

                    }

                })



                val completed = latch.await(3500, TimeUnit.MILLISECONDS)

                if (completed && wsSuccess) {

                    "OK"

                } else {

                    if (wsFailureMsg.isNotEmpty()) {

                        wsFailureMsg

                    } else if (httpErrorReason.isNotEmpty()) {

                        "ไม่สามารถติดต่อ Server ได้ ($httpErrorReason)"

                    } else {

                        "หมดเวลาเชื่อมต่อ (Timeout) ไม่สามารถติดต่อกล่องสถานี $cleanHost:$port ได้"

                    }

                }

            } catch (e: java.net.UnknownHostException) {

                "ไม่พบชื่อโดเมนนี้ (Unknown Host) ตรวจสอบตัวสะกด DDNS"

            } catch (e: java.net.SocketTimeoutException) {

                "หมดเวลาเชื่อมต่อ (Timeout) ปลายทางไม่ตอบสนอง หรือยังไม่ได้ Forward Port $port"

            } catch (e: java.net.ConnectException) {

                "การเชื่อมต่อถูกปฏิเสธ (Connection Refused) พอร์ต $port ปิดอยู่ หรือไม่ตรงกับกล่อง"

            } catch (e: Exception) {

                e.message ?: "ไม่สามารถเชื่อมต่อได้"

            }

        }



        @JavascriptInterface

        fun checkUserDuplicate(host: String, portStr: String, userToCheck: String): String {

            // ไม่บล็อกการเชื่อมต่อ/Login ของ User เพราะระบบรองรับการเชื่อมต่อใหม่ (Reconnect) และระบบเซิร์ฟเวอร์จะตัด Session เก่าให้อัตโนมัติ

            return "OK"

        }



        @JavascriptInterface

        fun vibrate(ms: Long) {

            triggerVibration(ms)

        }



        @JavascriptInterface

        fun openBrowser(url: String) {

            runOnUiThread {

                try {

                    val intent = Intent(Intent.ACTION_VIEW, Uri.parse(url))

                    intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)

                    startActivity(intent)

                } catch (e: Exception) {

                    Log.e("MainActivity", "Failed to open browser for: $url", e)

                }

            }

        }



        @JavascriptInterface

        fun exitApp() {

            runOnUiThread {

                try {

                    Log.d("MainActivity", "NativeBridge: exitApp requested by user - terminating completely")

                    isUserLoggedIn = false

                    stopPocBackgroundService()

                    reconnectHandler.removeCallbacks(reconnectRunnable)

                    if (::gatewaySocket.isInitialized) {

                        gatewaySocket.disconnect()

                    }

                    if (::audioEngine.isInitialized) {

                        audioEngine.release()

                    }

                    try { finishAndRemoveTask() } catch(e: Exception) {}

                    finishAffinity()

                    android.os.Process.killProcess(android.os.Process.myPid())

                    System.exit(0)

                } catch (e: Exception) {

                    Log.e("MainActivity", "Error during exitApp", e)

                    finishAffinity()

                }

            }

        }



        @JavascriptInterface
        fun setSpeakerMuted(muted: Boolean) {
            runOnUiThread {
                try {
                    isSpeakerMuted = muted
                    if (::audioEngine.isInitialized) {
                        audioEngine.setSpeakerMuted(muted)
                    }
                    Log.d("MainActivity", "NativeBridge setSpeakerMuted: muted=$muted")
                } catch (e: Exception) {
                    Log.e("MainActivity", "setSpeakerMuted error: ${e.message}")
                }
            }
        }

        @JavascriptInterface

        fun setAudioGains(micGain: Double, speakerGain: Double, agc: Boolean, ns: Boolean) {

            runOnUiThread {

                try {

                    if (::audioEngine.isInitialized) {

                        audioEngine.setAudioGains(micGain.toFloat(), speakerGain.toFloat(), agc, ns)

                    }

                } catch (e: Exception) {

                    Log.e("MainActivity", "setAudioGains error: ${e.message}")

                }

            }

        }

        @JavascriptInterface
        fun setTxNoiseFilter(enabled: Boolean) {
            runOnUiThread {
                try {
                    if (::audioEngine.isInitialized) {
                        audioEngine.isTxNoiseFilterEnabled = enabled
                        Log.d("MainActivity", "NativeBridge: setTxNoiseFilter=$enabled")
                    }
                } catch (e: Exception) {
                    Log.e("MainActivity", "setTxNoiseFilter error: ${e.message}")
                }
            }
        }

        @JavascriptInterface
        fun setAudioToneEq(rxBass: Int, rxMid: Int, rxTreble: Int, txBass: Int, txMid: Int, txTreble: Int, limiter: Boolean) {
            runOnUiThread {
                try {
                    if (::audioEngine.isInitialized) {
                        audioEngine.setAudioToneEq(rxBass, rxMid, rxTreble, txBass, txMid, txTreble, limiter)
                        Log.d("MainActivity", "NativeBridge: setAudioToneEq rx=($rxBass,$rxMid,$rxTreble) tx=($txBass,$txMid,$txTreble)")
                    }
                } catch (e: Exception) {
                    Log.e("MainActivity", "setAudioToneEq error: ${e.message}")
                }
            }
        }



        @JavascriptInterface
        fun getActiveMicName(): String {
            return try {
                if (::audioEngine.isInitialized) {
                    audioEngine.getActiveMicDisplayName()
                } else {
                    "ไมค์ Native"
                }
            } catch (e: Exception) {
                "ไมค์ Native"
            }
        }

        @JavascriptInterface
        fun getRxVoicePrefs(): String {
            return if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.getPrefsJson() else "{\"enabled\":false,\"autoDownload\":false}"
        }

        @JavascriptInterface
        fun setRxVoicePrefs(enabled: Boolean, autoDownload: Boolean) {
            if (::rxVoiceRecorder.isInitialized) {
                rxVoiceRecorder.setPrefs(enabled, autoDownload)
            }
        }

        @JavascriptInterface
        fun getRxVoiceList(): String {
            return if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.getListJson() else "[]"
        }

        @JavascriptInterface
        fun playRxVoiceClip(id: String): String {
            return if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.playOrStopClip(id) else "ERROR"
        }

        @JavascriptInterface
        fun stopRxVoicePlayback() {
            if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.stopPlayback()
        }

        @JavascriptInterface
        fun downloadRxVoiceClip(id: String): Boolean {
            if (!::rxVoiceRecorder.isInitialized) return false
            val savedPath = rxVoiceRecorder.exportToDownloads(id)
            runOnUiThread {
                if (savedPath != null) {
                    Toast.makeText(this@MainActivity, "บันทึกไฟล์แล้ว: $savedPath", Toast.LENGTH_SHORT).show()
                } else {
                    Toast.makeText(this@MainActivity, "บันทึกไฟล์ไม่สำเร็จ", Toast.LENGTH_SHORT).show()
                }
            }
            return savedPath != null
        }

        @JavascriptInterface
        fun deleteRxVoiceClip(id: String): Boolean {
            return if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.deleteClip(id) else false
        }

        @JavascriptInterface
        fun clearAllRxVoiceClips() {
            if (::rxVoiceRecorder.isInitialized) rxVoiceRecorder.clearAll()
        }

        @JavascriptInterface
        fun exportTextFile(fileName: String, content: String) {
            pendingExportTextContent = content
            runOnUiThread {
                try {
                    val intent = Intent(Intent.ACTION_CREATE_DOCUMENT).apply {
                        addCategory(Intent.CATEGORY_OPENABLE)
                        type = "text/plain"
                        putExtra(Intent.EXTRA_TITLE, fileName.ifBlank { "memory.txt" })
                    }
                    exportTextFileLauncher.launch(intent)
                } catch (e: Exception) {
                    pendingExportTextContent = null
                    Log.e("MainActivity", "Failed to launch create document", e)
                    Toast.makeText(this@MainActivity, "ไม่สามารถเปิดหน้าต่างเลือกที่บันทึกไฟล์ได้", Toast.LENGTH_SHORT).show()
                }
            }
        }

        @JavascriptInterface

        fun getAppVersion(): String {

            return try {

                val pInfo = packageManager.getPackageInfo(packageName, 0)

                pInfo.versionName ?: "1.0"

            } catch (e: Exception) {

                "1.0"

            }

        }



        @JavascriptInterface

        fun downloadAndInstallApk(downloadUrl: String, fileName: String) {

            Log.d("MainActivity", "NativeBridge: downloadAndInstallApk url=$downloadUrl, file=$fileName")

            runOnUiThread {

                Toast.makeText(this@MainActivity, "กำลังเริ่มดาวน์โหลดการอัปเดต...", Toast.LENGTH_SHORT).show()

            }

            CoroutineScope(Dispatchers.IO).launch {

                try {

                    val client = OkHttpClient.Builder().build()

                    val request = Request.Builder()

                        .url(downloadUrl)

                        .header("User-Agent", "KCLINK-RSC1-Android")

                        .build()

                    val response = client.newCall(request).execute()

                    if (!response.isSuccessful) {

                        val code = response.code

                        Log.e("MainActivity", "APK download failed: HTTP $code")

                        runOnUiThread {

                            Toast.makeText(this@MainActivity, "ดาวน์โหลดล้มเหลว (HTTP $code)", Toast.LENGTH_LONG).show()

                            webView.evaluateJavascript("if(window.onApkDownloadError) window.onApkDownloadError('HTTP $code');", null)

                        }

                        return@launch

                    }

                    val body = response.body ?: throw Exception("Empty response body")

                    val totalBytes = body.contentLength()

                    val destDir = getExternalFilesDir(Environment.DIRECTORY_DOWNLOADS) ?: cacheDir

                    val safeFileName = if (fileName.endsWith(".apk", ignoreCase = true)) fileName else "$fileName.apk"

                    val apkFile = File(destDir, safeFileName)

                    if (apkFile.exists()) {

                        apkFile.delete()

                    }



                    var downloadedBytes = 0L

                    body.byteStream().use { input ->

                        apkFile.outputStream().use { output ->

                            val buffer = ByteArray(16 * 1024)

                            var read: Int

                            var lastPercent = -1

                            while (input.read(buffer).also { read = it } != -1) {

                                output.write(buffer, 0, read)

                                downloadedBytes += read

                                if (totalBytes > 0) {

                                    val percent = ((downloadedBytes * 100) / totalBytes).toInt()

                                    if (percent != lastPercent) {

                                        lastPercent = percent

                                        runOnUiThread {

                                            webView.evaluateJavascript("if(window.onApkDownloadProgress) window.onApkDownloadProgress($percent);", null)

                                        }

                                    }

                                }

                            }

                            output.flush()

                        }

                    }



                    Log.d("MainActivity", "APK download complete: ${apkFile.absolutePath} (${apkFile.length()} bytes)")

                    runOnUiThread {

                        webView.evaluateJavascript("if(window.onApkDownloadComplete) window.onApkDownloadComplete();", null)

                        installApkFile(apkFile)

                    }

                } catch (e: Exception) {

                    Log.e("MainActivity", "Exception downloading APK", e)

                    runOnUiThread {

                        val errMsg = e.message ?: "Download Error"

                        Toast.makeText(this@MainActivity, "ข้อผิดพลาด: $errMsg", Toast.LENGTH_LONG).show()

                        val safeMsg = errMsg.replace("'", "\\'")

                        webView.evaluateJavascript("if(window.onApkDownloadError) window.onApkDownloadError('$safeMsg');", null)

                    }

                }

            }

        }

    }



    private fun installApkFile(apkFile: File) {

        try {

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {

                if (!packageManager.canRequestPackageInstalls()) {

                    Toast.makeText(this, "โปรดเปิดสิทธิ์ 'อนุญาตให้ติดตั้งแอปจากแหล่งที่ไม่รู้จัก'", Toast.LENGTH_LONG).show()

                    val permIntent = Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES).apply {

                        data = Uri.parse("package:$packageName")

                        addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)

                    }

                    startActivity(permIntent)

                }

            }

            val apkUri = FileProvider.getUriForFile(

                this,

                "${packageName}.fileprovider",

                apkFile

            )

            val installIntent = Intent(Intent.ACTION_VIEW).apply {

                setDataAndType(apkUri, "application/vnd.android.package-archive")

                addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)

                addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)

            }

            startActivity(installIntent)

        } catch (e: Exception) {

            Log.e("MainActivity", "Failed to launch APK installer", e)

            Toast.makeText(this, "ไม่สามารถเปิดตัวติดตั้งได้: ${e.message}", Toast.LENGTH_LONG).show()

        }

    }



    @Volatile
    private var remoteTxUser: String = ""

    fun handlePttDown() {

        if (!isUserLoggedIn) {

            triggerVibration(100)

            playErrorTone()

            Toast.makeText(this, "กรุณาเข้าสู่ระบบก่อนใช้งาน PTT", Toast.LENGTH_SHORT).show()

            webView.evaluateJavascript("if (typeof showToast === 'function') showToast('กรุณาเข้าสู่ระบบก่อนใช้งาน PTT', 3000);", null)

            return

        }



        if (!gatewaySocket.isSocketConnected()) {

            triggerVibration(100)

            playErrorTone()

            Toast.makeText(this, "⚠️ ไม่สามารถส่งวิทยุได้: >Server Connection Lost<", Toast.LENGTH_SHORT).show()

            webView.evaluateJavascript("if (typeof showToast === 'function') showToast('⚠️ ไม่สามารถส่งวิทยุได้: >Server Connection Lost<', 3500);", null)

            return

        }



        if (remoteTxUser.isNotBlank() && !remoteTxUser.equals(currentUser, ignoreCase = true)) {

            triggerVibration(100)

            playErrorTone()

            val msg = "ช่องไม่ว่าง($remoteTxUser กำลังส่ง)"

            val escapedMsg = JSONObject.quote(msg)

            webView.evaluateJavascript("if (typeof showToast === 'function') showToast($escapedMsg, 2000);", null)

            return

        }



        if (isTransmitting) return

        isTransmitting = true

        if (::gatewaySocket.isInitialized) {
            gatewaySocket.isTransmittingActive = true
            gatewaySocket.refreshLastReceived()
        }



        // Simplex Half-Duplex: ตัดเสียงรับและคิวเล่นเสียงลำโพงทันที (ไม่รับเสียงใดๆ ในขณะกดคีย์ส่ง)

        audioEngine.setTransmitting(true)



        triggerVibration(40)

        // PTT tones are handled by the Web Audio tone engine according to user settings



        // 1. ส่งสัญญาณบอกสถานะกดคีย์ไปยัง ESP32-S3

        val json = JSONObject().apply {

            put("type", "PTT_DOWN")

            put("user", currentUser)

        }

        gatewaySocket.sendText(json.toString())



        // 2. เริ่มอัดเสียงไมค์และสตรีมไบนารี 16kHz PCM

        audioEngine.startRecording { chunk ->

            if (isTransmitting) {

                gatewaySocket.sendBinary(audioEngine.encodeAdpcm8kPacket(chunk))

            }

        }



        // 3. ปรับ UI หน้าปัด

        webView.evaluateJavascript("if (typeof setVisualPttState === 'function') setVisualPttState(true);", null)

    }



    fun handlePttUp() {

        if (!isTransmitting) return

        isTransmitting = false

        if (::gatewaySocket.isInitialized) {
            gatewaySocket.isTransmittingActive = false
            gatewaySocket.refreshLastReceived()
        }

        triggerVibration(25)

        // PTT tones are handled by the Web Audio tone engine according to user settings



        // 1. หยุดอัดเสียงไมค์และคืนสถานะการรับเสียง

        audioEngine.stopRecording()

        audioEngine.setTransmitting(false)



        // 2. ส่งสัญญาณปล่อยคีย์ไปยัง ESP32-S3

        val json = JSONObject().apply {

            put("type", "PTT_UP")

            put("user", currentUser)

        }

        gatewaySocket.sendText(json.toString())



        // 3. ปรับ UI หน้าปัด

        webView.evaluateJavascript("if (typeof setVisualPttState === 'function') setVisualPttState(false);", null)

    }



    fun startPocBackgroundService() {

        try {

            val intent = Intent(this, PocService::class.java)

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {

                startForegroundService(intent)

            } else {

                startService(intent)

            }

            Log.d("MainActivity", "PocService background foreground service started")

        } catch (e: Exception) {

            Log.e("MainActivity", "Failed to start PocService: ${e.message}")

        }

    }



    fun stopPocBackgroundService() {

        try {

            stopService(Intent(this, PocService::class.java))

            Log.d("MainActivity", "PocService background foreground service stopped")

        } catch (e: Exception) {

            Log.e("MainActivity", "Failed to stop PocService: ${e.message}")

        }

    }



    private var toneGenerator: ToneGenerator? = null



    private fun playPttTone(isStart: Boolean) {

        try {

            if (toneGenerator == null) {

                toneGenerator = ToneGenerator(AudioManager.STREAM_MUSIC, 95)

            }

            if (isStart) {

                toneGenerator?.startTone(ToneGenerator.TONE_PROP_BEEP, 80)

            } else {

                toneGenerator?.startTone(ToneGenerator.TONE_PROP_PROMPT, 120)

            }

        } catch (e: Exception) {

            Log.w("MainActivity", "Tone generation notice: ${e.message}")

        }

    }



    private fun playErrorTone() {
        try {
            if (toneGenerator == null) {
                toneGenerator = ToneGenerator(AudioManager.STREAM_MUSIC, 95)
            }
            toneGenerator?.startTone(ToneGenerator.TONE_PROP_NACK, 140)
        } catch (e: Exception) {
            Log.w("MainActivity", "Error tone generation notice: ${e.message}")
        }
    }

    private fun playTotTimeoutTone() {
        val h = Handler(Looper.getMainLooper())
        val delays = longArrayOf(150L, 420L, 690L)
        for (d in delays) {
            h.postDelayed({
                try {
                    if (toneGenerator == null) {
                        toneGenerator = ToneGenerator(AudioManager.STREAM_MUSIC, 100)
                    }
                    toneGenerator?.startTone(ToneGenerator.TONE_PROP_NACK, 180)
                } catch (e: Exception) {
                    Log.w("MainActivity", "TOT tone generation notice: ${e.message}")
                }
            }, d)
        }
    }



    // Hardware key events are intercepted dynamically and exclusively via dispatchKeyEvent



    private fun triggerVibration(durationMs: Long) {

        try {

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {

                vibrator?.vibrate(VibrationEffect.createOneShot(durationMs, VibrationEffect.DEFAULT_AMPLITUDE))

            } else {

                @Suppress("DEPRECATION")

                vibrator?.vibrate(durationMs)

            }

        } catch (e: Exception) {}

    }



    // ========================================================================

    // GATEWAY SOCKET EVENT CALLBACKS

    // ========================================================================

    override fun onConnected() {

        runOnUiThread {

            reconnectHandler.removeCallbacks(reconnectRunnable)



            // ส่งคำสั่ง Login เข้าระบบสถานี (เฉพาะเมื่อผู้ใช้เข้าสู่ระบบแล้ว)

            if (isUserLoggedIn && currentUser.isNotBlank()) {

                val loginJson = JSONObject().apply {

                    put("type", "USER_LOGIN")

                    put("user", currentUser)

                    put("security_code", currentSecurityCode)

                }

                gatewaySocket.sendText(loginJson.toString())

                gatewaySocket.sendText("{\"type\":\"GET_USERS\"}")

            }



            // แจ้งหน้าเว็บว่าเชื่อมต่อสำเร็จ

            webView.evaluateJavascript("""

                if (typeof onNativeSocketConnected === 'function') {

                    onNativeSocketConnected();

                } else {

                    document.getElementById('status-dot')?.classList.add('online');

                    const txt = document.getElementById('status-text');

                    if (txt) txt.innerText = 'เชื่อมต่อแล้ว (Native)';

                }

            """.trimIndent(), null)

        }

    }



    override fun onWarning(reason: String) {
        if (isTransmitting) {
            Log.d("MainActivity", "Suppressing onWarning during active transmission")
            return
        }
        runOnUiThread {
            webView.evaluateJavascript("if (typeof updateStationConnectionWarning === 'function') updateStationConnectionWarning(true, '$reason');", null)
        }
    }

    override fun onWarningClear() {

        runOnUiThread {

            webView.evaluateJavascript("if (typeof updateStationConnectionWarning === 'function') updateStationConnectionWarning(false);", null)

        }

    }



    override fun onDisconnected(reason: String) {

        runOnUiThread {

            remoteTxUser = ""
            if (::rxVoiceRecorder.isInitialized) {
                rxVoiceRecorder.finalizeClip()
            }

            if (isTransmitting) {

                handlePttUp()

            }

            webView.evaluateJavascript("""

                if (typeof onNativeSocketDisconnected === 'function') {

                    onNativeSocketDisconnected('$reason');

                } else {

                    document.getElementById('status-dot')?.classList.remove('online');

                    const txt = document.getElementById('status-text');

                    if (txt) txt.innerText = 'ขาดการเชื่อมต่อ';

                }

            """.trimIndent(), null)



            // เริ่มวนพยายามต่อใหม่อัตโนมัติเมื่อกล่องเปิดเครื่องกลับมา (เฉพาะเมื่อยังล็อกอินอยู่)

            reconnectHandler.removeCallbacks(reconnectRunnable)

            if (isUserLoggedIn) {

                reconnectHandler.postDelayed(reconnectRunnable, 2500L)

            }

        }

    }



    override fun onTextMessage(text: String) {

        runOnUiThread {

            try {

                val json = JSONObject(text)

                val msgType = json.optString("type")

                if (msgType == "TOT_TIMEOUT") {
                    val timedOutUser = json.optString("user", "")
                    if (isTransmitting && (timedOutUser.isBlank() || timedOutUser.equals(currentUser, ignoreCase = true))) {
                        isTransmitting = false
                        if (::gatewaySocket.isInitialized) {
                            gatewaySocket.isTransmittingActive = false
                        }
                        audioEngine.stopRecording()
                        audioEngine.setTransmitting(false)
                        triggerVibration(250)
                        playTotTimeoutTone()
                    }
                } else if (msgType == "PTT_DENIED") {
                    val holder = json.optString("holder", "")
                    if (holder.isNotBlank() && holder != "NONE" && holder != "RADIO_RX" && !holder.equals(currentUser, ignoreCase = true)) {
                        remoteTxUser = holder
                    }
                    if (isTransmitting) {
                        isTransmitting = false
                        if (::gatewaySocket.isInitialized) {
                            gatewaySocket.isTransmittingActive = false
                        }
                        audioEngine.stopRecording()
                        audioEngine.setTransmitting(false)
                        triggerVibration(100)
                        playErrorTone()
                    }
                } else if (msgType == "STATE") {
                    val st = json.optString("state")
                    val txUser = json.optString("user", "")
                    if (st == "APP_TX") {
                        if (txUser.isNotBlank() && !txUser.equals(currentUser, ignoreCase = true)) {
                            remoteTxUser = txUser
                            if (isTransmitting) {
                                isTransmitting = false
                                if (::gatewaySocket.isInitialized) {
                                    gatewaySocket.isTransmittingActive = false
                                }
                                audioEngine.stopRecording()
                                audioEngine.setTransmitting(false)
                                triggerVibration(100)
                                playErrorTone()
                            }
                        } else if (txUser.equals(currentUser, ignoreCase = true)) {
                            remoteTxUser = ""
                        }
                    } else if (st == "IDLE" || st == "RADIO_RX") {
                        if (st == "IDLE" && ::rxVoiceRecorder.isInitialized) {
                            rxVoiceRecorder.finalizeClip()
                        }
                        remoteTxUser = ""
                    }
                } else if (msgType == "USER_LIST") {
                    val spk = json.optString("speaker", "")
                    if (spk.isNotBlank() && spk != "RADIO_RX" && !spk.equals(currentUser, ignoreCase = true)) {
                        remoteTxUser = spk
                    } else if (spk.isEmpty()) {
                        remoteTxUser = ""
                    }
                }

                if (msgType == "LOGIN_REJECTED") {

                    Log.w("MainActivity", "Server rejected login: $text")

                    if (json.optString("reason") == "DUPLICATE_USER") {

                        reconnectHandler.postDelayed({

                            if (isUserLoggedIn && currentUser.isNotBlank() && gatewaySocket.isSocketConnected()) {

                                Log.d("MainActivity", "Retrying USER_LOGIN after DUPLICATE_USER rejection...")

                                gatewaySocket.sendText(JSONObject().apply {

                                    put("type", "USER_LOGIN")

                                    put("user", currentUser)

                                    put("security_code", currentSecurityCode)

                                }.toString())

                            }

                        }, 2000L)

                    } else {

                        isUserLoggedIn = false
                        if (::gatewaySocket.isInitialized) {
                            gatewaySocket.activeUsername = ""
                            gatewaySocket.disconnect()
                        }

                        stopPocBackgroundService()

                        reconnectHandler.removeCallbacks(reconnectRunnable)

                    }

                }

            } catch (e: Exception) {}



            // ส่ง JSON เข้าสู่ฟังก์ชันรับข้อมูลของหน้าเว็บเพื่ออัปเดตหน้าปัด (S-Meter, ความถี่, ผู้พูด)

            val escaped = JSONObject.quote(text)

            webView.evaluateJavascript("""

                try {

                    const raw = $escaped;

                    const data = JSON.parse(raw);

                    if (typeof handleGatewayMessage === 'function') {

                        handleGatewayMessage(data);

                    }

                } catch(e) {}

            """.trimIndent(), null)

        }

    }



    @Volatile
    private var isSpeakerMuted = false

    private var lastMeterUpdateTime = 0L
    private var lastAudioModeCheckTime = 0L

    private fun ensureNormalAudioMode() {
        try {
            val am = getSystemService(Context.AUDIO_SERVICE) as? AudioManager ?: return
            if (am.mode != AudioManager.MODE_NORMAL) {
                Log.w("MainActivity", "Restoring AudioManager mode from ${am.mode} -> MODE_NORMAL to prevent communication volume ducking")
                am.mode = AudioManager.MODE_NORMAL
            }
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                try {
                    am.clearCommunicationDevice()
                } catch (e: Exception) {}
            } else {
                @Suppress("DEPRECATION")
                if (am.isSpeakerphoneOn) {
                    // Keep normal media routing on main loudspeaker
                }
            }
        } catch (e: Exception) {
            Log.w("MainActivity", "ensureNormalAudioMode warning: ${e.message}")
        }
    }

    override fun onBinaryMessage(data: ByteArray) {

        // เล่นเสียงที่ได้รับมาจากวิทยุ (RADIO_RX) ตรงผ่าน AudioTrack เฉพาะเมื่อเข้าสู่ระบบแล้ว และไม่ได้ปิดเสียงลำโพง (Muted)
        if (!isTransmitting && isUserLoggedIn) {
            val now = System.currentTimeMillis()
            if (now - lastAudioModeCheckTime >= 2000L) {
                lastAudioModeCheckTime = now
                ensureNormalAudioMode()
            }
            val pcmData = audioEngine.decodeIncomingAudio(data)
            if (::rxVoiceRecorder.isInitialized) {
                val src = if (remoteTxUser.isNotBlank()) remoteTxUser else "Radio RX"
                rxVoiceRecorder.capturePcmChunk(pcmData, src)
            }
            if (!isSpeakerMuted) {
                audioEngine.playDecodedPcm(pcmData)
            }

            // คำนวณระดับพลังเสียง (RMS) เพื่ออัปเดตเข็ม S-Meter ในหน้าจอ WebView แบบ Real-time
            // ทำงานต่อเนื่องเสมอแม้จะ Mute ลำโพง เพื่อให้ผู้ใช้ Standby ดูระดับสัญญาณและเสียงพูดได้เหมือนหน้าเว็บ
            if (now - lastMeterUpdateTime >= 35L) {
                lastMeterUpdateTime = now
                val rms = audioEngine.computePcm16Rms(pcmData)
                if (rms >= 0.0) {
                    val bars = Math.min(12, Math.max(1, (rms * 45).toInt()))
                    runOnUiThread {
                        webView.evaluateJavascript("if (typeof onNativeAudioLevel === 'function') onNativeAudioLevel($bars, $rms);", null)
                    }
                }
            }
        }
    }



    override fun dispatchKeyEvent(event: KeyEvent): Boolean {

        val keyCode = event.keyCode



        // 1. If in Key Capture Mode (Learning new key)

        if (isCapturingKey) {

            if (event.action == KeyEvent.ACTION_DOWN) {

                if (keyCode == KeyEvent.KEYCODE_BACK) {

                    runOnUiThread {

                        webView.evaluateJavascript("if (typeof cancelKeyCapture === 'function') cancelKeyCapture();", null)

                    }

                    isCapturingKey = false

                    return true

                }

                if (captureHardwareKey(keyCode)) {
                    return true
                }

            } else if (event.action == KeyEvent.ACTION_UP) {

                return true

            }

        }



        // 2. If matching configured PTT key (and hardware PTT enabled)

        if (isHardwarePttEnabled) {

            val (code, name, label) = parseKeyEventInfo(event)

            if (isMatchingPttKey(keyCode, code, name)) {

                val isDown = (event.action == KeyEvent.ACTION_DOWN)

                val repeat = (event.repeatCount > 0)

                val escapedCode = JSONObject.quote(code)

                val escapedName = JSONObject.quote(name)

                val escapedLabel = JSONObject.quote(label)

                runOnUiThread {

                    webView.evaluateJavascript("if (typeof onNativeHardwareKey === 'function') onNativeHardwareKey($escapedCode, $escapedName, $escapedLabel, $isDown, $repeat);", null)

                }

                return true

            }

        }



        // 3. Hardware Volume Up / Down Control (เมื่อปุ่มนั้นไม่ได้ถูกตั้งค่าเป็น PTT)

        if (keyCode == KeyEvent.KEYCODE_VOLUME_UP || keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) {

            val audioManager = getSystemService(Context.AUDIO_SERVICE) as? AudioManager

            if (audioManager != null) {

                if (event.action == KeyEvent.ACTION_DOWN) {

                    val direction = if (keyCode == KeyEvent.KEYCODE_VOLUME_UP) {

                        AudioManager.ADJUST_RAISE

                    } else {

                        AudioManager.ADJUST_LOWER

                    }

                    audioManager.adjustStreamVolume(

                        AudioManager.STREAM_MUSIC,

                        direction,

                        AudioManager.FLAG_SHOW_UI or AudioManager.FLAG_PLAY_SOUND

                    )

                }

                return true

            }

        }



        return super.dispatchKeyEvent(event)

    }



    fun isAccessibilityServiceGranted(): Boolean {

        if (PocAccessibilityService.isServiceRunning) return true

        try {

            val expected = "${packageName}/${PocAccessibilityService::class.java.canonicalName}"

            val shortExpected = "${packageName}/.PocAccessibilityService"

            val enabledServices = Settings.Secure.getString(

                contentResolver,

                Settings.Secure.ENABLED_ACCESSIBILITY_SERVICES

            ) ?: return false

            val colonSplitter = android.text.TextUtils.SimpleStringSplitter(':')

            colonSplitter.setString(enabledServices)

            while (colonSplitter.hasNext()) {

                val comp = colonSplitter.next()

                if (comp.equals(expected, ignoreCase = true) || comp.equals(shortExpected, ignoreCase = true)) {

                    return true

                }

            }

        } catch (e: Exception) {

            Log.e("MainActivity", "Error checking accessibility setting: ${e.message}")

        }

        return false

    }



    fun isHardwarePttActive(): Boolean {

        return isHardwarePttEnabled

    }



    fun isTransmittingActive(): Boolean = isTransmitting



    fun getConfiguredPttCode(): String = configuredPttCode



    fun getCurrentUser(): String = if (isUserLoggedIn) currentUser else ""



    fun isCapturingHardwareKey(): Boolean = isCapturingKey

    fun captureHardwareKey(keyCode: Int): Boolean {
        if (!isCapturingKey || keyCode == KeyEvent.KEYCODE_BACK) return false

        val (code, name, label) = parseKeyEventInfo(keyCode)
        Log.d("MainActivity", "Hardware key captured: code=$code, name=$name, label=$label (keyCode=$keyCode)")
        val escapedCode = JSONObject.quote(code)
        val escapedName = JSONObject.quote(name)
        val escapedLabel = JSONObject.quote(label)
        runOnUiThread {
            webView.evaluateJavascript("if (typeof onNativeHardwareKey === 'function') onNativeHardwareKey($escapedCode, $escapedName, $escapedLabel, true, false);", null)
        }
        isCapturingKey = false
        return true
    }

    fun isMatchingPttKeyCode(keyCode: Int): Boolean {

        val (code, name, _) = parseKeyEventInfo(keyCode)

        return isMatchingPttKey(keyCode, code, name)

    }



    fun triggerHardwarePtt(isDown: Boolean) {
        runOnUiThread {
            if (isPttToggleMode) {
                // In Toggle Mode, ACTION_DOWN toggles state (ON -> OFF or OFF -> ON). ACTION_UP is ignored.
                if (isDown) {
                    if (isTransmitting) {
                        handlePttUp()
                    } else {
                        handlePttDown()
                    }
                }
            } else {
                // In Hold Mode, ACTION_DOWN starts PTT, ACTION_UP stops PTT
                if (isDown) {
                    handlePttDown()
                } else {
                    handlePttUp()
                }
            }
        }
    }



    private fun isMatchingPttKey(keyCode: Int, code: String, name: String): Boolean {

        val target = configuredPttCode.lowercase()

        val c = code.lowercase()

        val n = name.lowercase()



        // Match volume keys

        if ((target == "audiovolumedown" || target == "volumedown") && keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) return true

        if ((target == "audiovolumeup" || target == "volumeup") && keyCode == KeyEvent.KEYCODE_VOLUME_UP) return true



        // Match headset / media keys

        if (target == "headsethook" && keyCode == KeyEvent.KEYCODE_HEADSETHOOK) return true

        if (target == "mediaplaypause" || target == "mediaplay" || target == "mediapause") {
            if (keyCode == KeyEvent.KEYCODE_MEDIA_PLAY_PAUSE ||
                keyCode == KeyEvent.KEYCODE_MEDIA_PLAY ||
                keyCode == KeyEvent.KEYCODE_MEDIA_PAUSE ||
                keyCode == KeyEvent.KEYCODE_HEADSETHOOK) return true
        }



        // General code/name match

        if (target.isNotEmpty() && (c == target || n == target)) return true



        return false

    }



    fun parseKeyEventInfo(keyCode: Int): Triple<String, String, String> {

        return when (keyCode) {

            KeyEvent.KEYCODE_VOLUME_DOWN -> Triple("AudioVolumeDown", "VolumeDown", "ปุ่มลดเสียง (Volume Down)")

            KeyEvent.KEYCODE_VOLUME_UP -> Triple("AudioVolumeUp", "VolumeUp", "ปุ่มเพิ่มเสียง (Volume Up)")

            KeyEvent.KEYCODE_HEADSETHOOK -> Triple("HeadsetHook", "HeadsetHook", "ปุ่มหูฟัง (Headset Hook)")

            KeyEvent.KEYCODE_MEDIA_PLAY_PAUSE -> Triple("MediaPlayPause", "MediaPlayPause", "ปุ่มหูฟัง/มีเดีย (Play/Pause)")

            KeyEvent.KEYCODE_MEDIA_PLAY -> Triple("MediaPlay", "MediaPlay", "ปุ่มเล่น (Media Play)")

            KeyEvent.KEYCODE_MEDIA_PAUSE -> Triple("MediaPause", "MediaPause", "ปุ่มหยุด (Media Pause)")

            KeyEvent.KEYCODE_MEDIA_NEXT -> Triple("MediaTrackNext", "MediaTrackNext", "ปุ่มถัดไป (Media Next)")

            KeyEvent.KEYCODE_MEDIA_PREVIOUS -> Triple("MediaTrackPrevious", "MediaTrackPrevious", "ปุ่มก่อนหน้า (Media Previous)")

            KeyEvent.KEYCODE_CAMERA -> Triple("Camera", "Camera", "ปุ่มกล้อง (Camera Key)")

            KeyEvent.KEYCODE_CALL -> Triple("Call", "Call", "ปุ่มโทร (Call Key)")

            KeyEvent.KEYCODE_SPACE -> Triple("Space", " ", "ปุ่ม Spacebar")

            KeyEvent.KEYCODE_ENTER -> Triple("Enter", "Enter", "ปุ่ม Enter")

            KeyEvent.KEYCODE_DPAD_CENTER -> Triple("Select", "Select", "ปุ่มกลาง (DPad Center)")

            KeyEvent.KEYCODE_DPAD_UP -> Triple("ArrowUp", "ArrowUp", "ปุ่มลูกศรขึ้น (Arrow Up)")

            KeyEvent.KEYCODE_DPAD_DOWN -> Triple("ArrowDown", "ArrowDown", "ปุ่มลูกศรลง (Arrow Down)")

            KeyEvent.KEYCODE_BUTTON_1, KeyEvent.KEYCODE_BUTTON_A -> Triple("ButtonA", "ButtonA", "ปุ่มบลูทูธ (Button A / 1)")

            KeyEvent.KEYCODE_BUTTON_2, KeyEvent.KEYCODE_BUTTON_B -> Triple("ButtonB", "ButtonB", "ปุ่มบลูทูธ (Button B / 2)")

            KeyEvent.KEYCODE_BUTTON_3, KeyEvent.KEYCODE_BUTTON_X -> Triple("ButtonX", "ButtonX", "ปุ่มบลูทูธ (Button X / 3)")

            KeyEvent.KEYCODE_BUTTON_4, KeyEvent.KEYCODE_BUTTON_Y -> Triple("ButtonY", "ButtonY", "ปุ่มบลูทูธ (Button Y / 4)")

            KeyEvent.KEYCODE_F1 -> Triple("F1", "F1", "ปุ่ม F1")

            KeyEvent.KEYCODE_F2 -> Triple("F2", "F2", "ปุ่ม F2")

            KeyEvent.KEYCODE_F3 -> Triple("F3", "F3", "ปุ่ม F3")

            KeyEvent.KEYCODE_F4 -> Triple("F4", "F4", "ปุ่ม F4")

            KeyEvent.KEYCODE_F5 -> Triple("F5", "F5", "ปุ่ม F5")

            KeyEvent.KEYCODE_F6 -> Triple("F6", "F6", "ปุ่ม F6")

            KeyEvent.KEYCODE_F7 -> Triple("F7", "F7", "ปุ่ม F7")

            KeyEvent.KEYCODE_F8 -> Triple("F8", "F8", "ปุ่ม F8")

            else -> {

                val cleanName = KeyEvent.keyCodeToString(keyCode).removePrefix("KEYCODE_")

                Triple(cleanName, cleanName, "ปุ่ม $cleanName (Key $keyCode)")

            }

        }

    }



    private fun parseKeyEventInfo(event: KeyEvent): Triple<String, String, String> {

        return parseKeyEventInfo(event.keyCode)

    }



    private var activityWifiLock: android.net.wifi.WifiManager.WifiLock? = null

    private fun acquireLowLatencyWifiLock() {
        try {
            val wm = applicationContext.getSystemService(Context.WIFI_SERVICE) as? android.net.wifi.WifiManager ?: return
            if (activityWifiLock == null) {
                activityWifiLock = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
                    wm.createWifiLock(android.net.wifi.WifiManager.WIFI_MODE_FULL_LOW_LATENCY, "kclink:main_low_latency_wifi")
                } else {
                    @Suppress("DEPRECATION")
                    wm.createWifiLock(android.net.wifi.WifiManager.WIFI_MODE_FULL_HIGH_PERF, "kclink:main_low_latency_wifi")
                }.apply {
                    setReferenceCounted(false)
                }
            }
            if (activityWifiLock?.isHeld == false) {
                activityWifiLock?.acquire()
                Log.d("MainActivity", "Low-Latency WifiLock acquired")
            }
        } catch (e: Exception) {
            Log.w("MainActivity", "Failed to acquire Low-Latency WifiLock: ${e.message}")
        }
    }

    override fun onResume() {
        super.onResume()
        ensureNormalAudioMode()
        acquireLowLatencyWifiLock()
        Log.d("MainActivity", "onResume: isUserLoggedIn=$isUserLoggedIn, user=$currentUser")
        if (isUserLoggedIn && currentUser.isNotBlank()) {
            val user = currentUser
            webView.evaluateJavascript("""
                (function() {
                    try {
                        if (typeof isLoggedIn !== 'undefined' && (!isLoggedIn || !myCallsign)) {
                            console.log("[NATIVE-SYNC] Restoring active login session on onResume for: $user");
                            myCallsign = "$user";
                            isLoggedIn = true;
                            sessionStorage.setItem("kclink_callsign", "$user");
                            if (typeof updateAuthUI === 'function') updateAuthUI();
                            if (typeof updateOperatorStatus === 'function') updateOperatorStatus(isTxActive ? 'TALKING' : 'STANDBY');
                            if (typeof updateHeaderConnectionUI === 'function') updateHeaderConnectionUI(true);
                        }
                    } catch(e) { console.error("[NATIVE-SYNC] Error:", e); }
                })();
            """.trimIndent(), null)
        }
    }

    override fun onDestroy() {

        super.onDestroy()

        if (::rxVoiceRecorder.isInitialized) {
            rxVoiceRecorder.release()
        }

        try {
            if (activityWifiLock?.isHeld == true) {
                activityWifiLock?.release()
            }
        } catch (e: Exception) {}

        unregisterNetworkCallback()

        if (instance == this) {

            instance = null

        }

        stopPocBackgroundService()

        reconnectHandler.removeCallbacks(reconnectRunnable)

        try {

            toneGenerator?.release()

            toneGenerator = null

        } catch (e: Exception) {}

        if (::audioEngine.isInitialized) {

            audioEngine.release()

        }

        if (::gatewaySocket.isInitialized) {

            gatewaySocket.disconnect()

        }

    }

}

