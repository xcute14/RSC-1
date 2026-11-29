#include "audio_manager.h"
#include "ptt_controller.h"

AudioManager AUDIO;

AudioManager::AudioManager() 
    : _voxThreshold(VOX_DEFAULT_THRESHOLD), 
      _currentAudioLevel(0), 
      _voxTaskHandle(nullptr), 
      _audioStreamCallback(nullptr) {}

void AudioManager::begin() {
    initI2sDac();
    initAdc();

    // Create Audio VOX FreeRTOS Task pinned to Core 1 (Audio Dedicated Core)
    xTaskCreatePinnedToCore(
        AudioManager::voxTaskWrapper,
        "AudioVoxTask",
        4096,               // Stack size
        this,               // Parameter
        configMAX_PRIORITIES - 2, // High priority
        &_voxTaskHandle,
        1                   // Pin to Core 1
    );

    Serial.println("[AUDIO] I2S DAC and Software VOX Task initialized on Core 1");
}

void AudioManager::initI2sDac() {
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = AUDIO_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = AUDIO_DMA_BUF_COUNT,
        .dma_buf_len = AUDIO_DMA_BUF_LEN,
        .use_apll = false,
        .tx_desc_auto_clear = true,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = PIN_I2S_BCK,
        .ws_io_num = PIN_I2S_WS,
        .data_out_num = PIN_I2S_DOUT,
        .data_in_num = I2S_PIN_NO_CHANGE
    };

    i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pin_config);
    i2s_zero_dma_buffer(I2S_NUM_0);
    Serial.println("[AUDIO] PCM5102A I2S DAC configured on GPIO 4(BCK), 5(DOUT), 6(WS)");
}

void AudioManager::initAdc() {
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(ADC1_CHANNEL_0, ADC_ATTEN_DB_12); // GPIO 1 (0 - 3.1V)
    Serial.println("[AUDIO] ADC1_CH0 configured on GPIO 1 with 12dB attenuation");
}

size_t AudioManager::writeAudioToRadio(const uint8_t* pcmData, size_t bytesToWrite) {
    size_t bytesWritten = 0;
    i2s_write(I2S_NUM_0, pcmData, bytesToWrite, &bytesWritten, portMAX_DELAY);
    return bytesWritten;
}

void AudioManager::setVoxThreshold(uint16_t threshold) {
    _voxThreshold = threshold;
    Serial.printf("[AUDIO] VOX Threshold updated to: %d\n", _voxThreshold);
}

uint16_t AudioManager::getVoxThreshold() {
    return _voxThreshold;
}

uint16_t AudioManager::getCurrentAudioLevel() {
    return _currentAudioLevel;
}

void AudioManager::onRadioAudioStream(AudioStreamCallback callback) {
    _audioStreamCallback = callback;
}

void AudioManager::voxTaskWrapper(void* param) {
    static_cast<AudioManager*>(param)->runVoxEngine();
}

void AudioManager::runVoxEngine() {
    const int SAMPLES_PER_CHUNK = 256;
    int16_t pcmBuffer[SAMPLES_PER_CHUNK];
    
    // Dynamic DC Offset tracking (~2048)
    int32_t dcOffset = 2048;
    
    // VOX Timing state variables
    unsigned long voiceTriggeredTime = 0;
    unsigned long lastVoiceDetectedTime = 0;
    bool voxActive = false;

    TickType_t xLastWakeTime = xTaskGetTickCount();
    // 256 samples @ 16kHz = 16ms period
    const TickType_t xFrequency = pdMS_TO_TICKS(16);

    while (true) {
        int32_t maxPeak = 0;
        int64_t sumSquares = 0;

        // Sample ADC chunk
        for (int i = 0; i < SAMPLES_PER_CHUNK; i++) {
            int raw = adc1_get_raw(ADC1_CHANNEL_0);
            
            // Slow tracking filter for DC center point
            dcOffset = (dcOffset * 63 + raw) >> 6;
            int16_t sample = raw - dcOffset;
            
            // Scale 12-bit to 16-bit range for streaming
            pcmBuffer[i] = sample << 4;

            int absVal = abs(sample);
            if (absVal > maxPeak) {
                maxPeak = absVal;
            }
            sumSquares += (int32_t)sample * sample;
        }

        uint16_t rms = sqrt(sumSquares / SAMPLES_PER_CHUNK);
        _currentAudioLevel = rms;

        unsigned long now = millis();

        // Software VOX Decision Engine (Simplex: suppress VOX while APP_TX is active)
        if (PTT.getState() == STATE_APP_TX) {
            voxActive = false;
            voiceTriggeredTime = 0;
            lastVoiceDetectedTime = 0;
        } else if (rms > _voxThreshold) {
            lastVoiceDetectedTime = now;
            if (!voxActive) {
                if (voiceTriggeredTime == 0) {
                    voiceTriggeredTime = now;
                } else if (now - voiceTriggeredTime >= VOX_ATTACK_TIME_MS) {
                    // Attack time satisfied: Radio is transmitting voice!
                    voxActive = true;
                    PTT.setRadioRxActive(true);
                }
            }
        } else {
            voiceTriggeredTime = 0;
            if (voxActive) {
                if (now - lastVoiceDetectedTime >= VOX_HANG_TIME_MS) {
                    // Hang time expired: Silence detected
                    voxActive = false;
                    PTT.setRadioRxActive(false);
                }
            }
        }

        // Stream audio chunk to clients ONLY if radio is legitimately in RX mode
        if (PTT.getState() == STATE_RADIO_RX && voxActive && _audioStreamCallback != nullptr) {
            _audioStreamCallback((const uint8_t*)pcmBuffer, SAMPLES_PER_CHUNK * sizeof(int16_t));
        }

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}
