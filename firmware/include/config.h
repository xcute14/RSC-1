#pragma once

#include <Arduino.h>

// ============================================================================
// HARDWARE PIN DEFINITIONS (POC-LINK V2 / ESP32-S3 DevKitC-1 N16R8)
// ============================================================================

// 1. Audio Input (Radio SPK -> Voltage Divider -> ADC)
#define PIN_AUDIO_IN_ADC      1    // ADC1_CH0

// 2. I2S Audio Output (PCM5102A DAC -> Radio MIC)
#define PIN_I2S_BCK           4    // I2S Bit Clock (BCLK)
#define PIN_I2S_DOUT          5    // I2S Serial Data Out (DIN on PCM5102A)
#define PIN_I2S_WS            6    // I2S Word Select / LRCK

// 3. PTT Control (Optocoupler PC817 -> Radio PTT Jack)
#define PIN_PTT_OUT           7    // HIGH = Radio Transmit (Key down), LOW = Idle (Release)

// 4. USB Host UVC Camera (ICOM IC-2300 LCD S-Meter & OCR Reader)
#define PIN_USB_DN            19   // Native USB D-
#define PIN_USB_DP            20   // Native USB D+

// 5. On-Board Status LED (WS2812 RGB on GPIO 48)
#define PIN_RGB_LED           48

// ============================================================================
// AUDIO & SOFTWARE VOX CONFIGURATION
// ============================================================================
#define AUDIO_SAMPLE_RATE     16000   // 16 kHz sample rate (Standard Voice Quality)
#define AUDIO_BITS_PER_SAMPLE 16      // 16-bit PCM
#define AUDIO_DMA_BUF_COUNT   8       // Number of DMA buffers
#define AUDIO_DMA_BUF_LEN     256     // Samples per DMA buffer

// VOX Engine Parameters
#define VOX_DEFAULT_THRESHOLD 350     // Peak-to-peak or RMS ADC threshold above baseline
#define VOX_ATTACK_TIME_MS    25      // Audio duration required to trigger RX state
#define VOX_HANG_TIME_MS      650     // Hold time (Release delay) to prevent squelch chatter

// ============================================================================
// NETWORK & SERVER CONFIGURATION
// ============================================================================
// Wi-Fi Access Point (Fallback / Standalone Mode)
#define WIFI_AP_SSID          "KCLINK RSC-1"
#define WIFI_AP_PASS          "123454321"

// Default Station Credentials (Can also be configured via Web UI)
#define WIFI_STA_SSID         "Home_WiFi"
#define WIFI_STA_PASS         "WiFi_Password"

#define HTTP_SERVER_PORT      80
#define WS_PATH               "/ws"

// ============================================================================
// SYSTEM STATES & FLOOR CONTROL
// ============================================================================
enum RadioState {
    STATE_IDLE = 0,         // Ready / Squelched (Channel clear)
    STATE_RADIO_RX = 1,     // Incoming audio from Radio (VOX detected, broadcasting to apps)
    STATE_APP_TX = 2        // App client is transmitting (Radio PTT active, playing to radio MIC)
};
