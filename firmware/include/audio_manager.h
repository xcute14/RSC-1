#pragma once

#include "config.h"
#include <driver/i2s.h>
#include <driver/adc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

class AudioManager {
public:
    AudioManager();
    void begin();

    // Send audio coming from App to Radio MIC via I2S PCM5102A
    size_t writeAudioToRadio(const uint8_t* pcmData, size_t bytesToWrite);

    // Dynamic threshold adjustment
    void setVoxThreshold(uint16_t threshold);
    uint16_t getVoxThreshold();
    uint16_t getCurrentAudioLevel();

    // Audio stream callback (for streaming Radio RX audio to WebSocket clients)
    typedef std::function<void(const uint8_t* pcmBuffer, size_t length)> AudioStreamCallback;
    void onRadioAudioStream(AudioStreamCallback callback);

    // FreeRTOS Task entry
    static void voxTaskWrapper(void* param);

private:
    uint16_t _voxThreshold;
    uint16_t _currentAudioLevel;
    TaskHandle_t _voxTaskHandle;
    AudioStreamCallback _audioStreamCallback;

    void initI2sDac();
    void initAdc();
    void runVoxEngine();
};

extern AudioManager AUDIO;
