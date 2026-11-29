#pragma once

#include "config.h"
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

class PttController {
public:
    PttController();
    void begin();

    // Floor Control Requests
    bool requestTransmit(const String& userId);
    bool releaseTransmit(const String& userId);

    // VOX Radio RX triggers
    void setRadioRxActive(bool active);

    // Status Getters
    RadioState getState();
    String getActiveUser();
    bool isBusy();

    // Callbacks for broadcasting state changes
    typedef std::function<void(RadioState state, const String& user, bool busy)> StateChangeCallback;
    void onStateChange(StateChangeCallback callback);

private:
    RadioState _state;
    String _activeUser;
    SemaphoreHandle_t _mutex;
    StateChangeCallback _stateCallback;

    void setHardwarePtt(bool active);
    void notifyStateChange();
};

extern PttController PTT;
