#include <Arduino.h>
#include "config.h"
#include "ptt_controller.h"
#include "audio_manager.h"
#include "network_manager.h"

// System Heartbeat Timing
static unsigned long lastTelemetryTime = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n========================================================");
    Serial.println("  POC LINK BOX VERSION 2 (ESP32-S3 STANDALONE GATEWAY)  ");
    Serial.println("  Radio Target: ICOM IC-2300 (Optical S-Meter & OCR)    ");
    Serial.println("========================================================\n");

    // 1. Initialize PTT Controller & Optocoupler Pin
    PTT.begin();

    // 2. Initialize Audio System (I2S DAC + Software VOX Task on Core 1)
    AUDIO.begin();

    // 3. Initialize Network & Web Server (LittleFS + WebSocket on Core 0)
    NETWORK.begin();

    // 4. Hook Event Callbacks between subsystems
    // Broadcast PTT & Channel State changes to all connected apps
    PTT.onStateChange([](RadioState state, const String& user, bool busy) {
        NETWORK.broadcastState(state, user, busy);
    });

    // Stream incoming Radio Audio (from VOX ADC) to all connected clients
    AUDIO.onRadioAudioStream([](const uint8_t* pcmBuffer, size_t length) {
        NETWORK.broadcastAudioChunk(pcmBuffer, length);
    });

    Serial.println("\n[SYSTEM] Gateway Initialization Complete. Ready for Operation.\n");
}

void loop() {
    unsigned long now = millis();

    // Periodic System Telemetry (Every 5 seconds)
    if (now - lastTelemetryTime >= 5000) {
        lastTelemetryTime = now;

        Serial.printf("[STATUS] Clients: %u | State: %s | Active: %s | VOX Level: %u (Thresh: %u) | Free Heap: %u KB\n",
                      NETWORK.getConnectedClientCount(),
                      (PTT.getState() == STATE_APP_TX) ? "APP_TX" : 
                      (PTT.getState() == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE",
                      PTT.getActiveUser().isEmpty() ? "None" : PTT.getActiveUser().c_str(),
                      AUDIO.getCurrentAudioLevel(),
                      AUDIO.getVoxThreshold(),
                      ESP.getFreeHeap() / 1024);
    }

    // Yield CPU time to lower-priority tasks
    vTaskDelay(pdMS_TO_TICKS(50));
}
