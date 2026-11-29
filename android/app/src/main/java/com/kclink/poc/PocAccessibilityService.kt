package com.kclink.poc

import android.accessibilityservice.AccessibilityService
import android.util.Log
import android.view.KeyEvent
import android.view.accessibility.AccessibilityEvent

class PocAccessibilityService : AccessibilityService() {

    companion object {
        private const val TAG = "PocAccessibility"
        @Volatile
        var isServiceRunning = false
    }

    override fun onServiceConnected() {
        super.onServiceConnected()
        isServiceRunning = true
        Log.d(TAG, "PocAccessibilityService connected and filtering PTT keys")
    }

    override fun onKeyEvent(event: KeyEvent): Boolean {
        val keyCode = event.keyCode
        val action = event.action

        val main = MainActivity.instance
        if (main != null && main.isHardwarePttActive()) {
            if (main.isMatchingPttKeyCode(keyCode)) {
                if (action == KeyEvent.ACTION_DOWN) {
                    if (event.repeatCount == 0) {
                        Log.d(TAG, "Screen-off PTT DOWN intercepted: keyCode=$keyCode")
                        main.triggerHardwarePtt(true)
                    }
                    return true
                } else if (action == KeyEvent.ACTION_UP) {
                    Log.d(TAG, "Screen-off PTT UP intercepted: keyCode=$keyCode")
                    if (!main.isPttToggleMode) {
                        main.triggerHardwarePtt(false)
                    }
                    return true
                }
            }
        }
        return super.onKeyEvent(event)
    }

    override fun onAccessibilityEvent(event: AccessibilityEvent?) {
        // Not used
    }

    override fun onInterrupt() {
        Log.w(TAG, "PocAccessibilityService interrupted")
    }

    override fun onDestroy() {
        isServiceRunning = false
        super.onDestroy()
        Log.d(TAG, "PocAccessibilityService destroyed")
    }
}
