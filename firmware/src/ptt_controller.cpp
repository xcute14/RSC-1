#include "ptt_controller.h"

PttController PTT;

PttController::PttController() 
    : _state(STATE_IDLE), _activeUser(""), _stateCallback(nullptr) {
    _mutex = xSemaphoreCreateMutex();
}

void PttController::begin() {
    pinMode(PIN_PTT_OUT, OUTPUT);
    digitalWrite(PIN_PTT_OUT, LOW); // Start with PTT released
    Serial.println("[PTT] Controller Initialized on GPIO " + String(PIN_PTT_OUT));
}

void PttController::setHardwarePtt(bool active) {
    digitalWrite(PIN_PTT_OUT, active ? HIGH : LOW);
    Serial.printf("[PTT] Hardware Optocoupler Pin %d -> %s\n", 
                  PIN_PTT_OUT, active ? "KEY DOWN (TRANSMIT)" : "RELEASED (IDLE)");
}

bool PttController::requestTransmit(const String& userId) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(50)) != pdTRUE) {
        return false;
    }

    bool granted = false;
    // Allow transmit if IDLE, or preempting RADIO_RX (app user transmits over radio RX), or re-granting same user
    if (_state == STATE_IDLE || _state == STATE_RADIO_RX || (_state == STATE_APP_TX && _activeUser == userId)) {
        _state = STATE_APP_TX;
        _activeUser = userId;
        setHardwarePtt(true);
        granted = true;
        Serial.printf("[FLOOR] TX Granted to user: %s (Preempting RX if active)\n", userId.c_str());
    } else {
        Serial.printf("[FLOOR] TX Denied to %s (Channel busy by %s)\n", 
                      userId.c_str(), _activeUser.c_str());
    }

    xSemaphoreGive(_mutex);

    if (granted) {
        notifyStateChange();
    }
    return granted;
}

bool PttController::releaseTransmit(const String& userId) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(50)) != pdTRUE) {
        return false;
    }

    bool released = false;
    if (_state == STATE_APP_TX && (_activeUser == userId || userId == "FORCE_RELEASE")) {
        setHardwarePtt(false);
        _state = STATE_IDLE;
        _activeUser = "";
        released = true;
        Serial.printf("[FLOOR] TX Released by user: %s\n", userId.c_str());
    }

    xSemaphoreGive(_mutex);

    if (released) {
        notifyStateChange();
    }
    return released;
}

void PttController::setRadioRxActive(bool active) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return;
    }

    bool changed = false;
    if (active) {
        // If radio starts receiving and channel is idle
        if (_state == STATE_IDLE) {
            _state = STATE_RADIO_RX;
            _activeUser = "RADIO_RX";
            changed = true;
            Serial.println("[FLOOR] Software VOX Triggered: Radio RX Active");
        }
    } else {
        // If radio stops receiving
        if (_state == STATE_RADIO_RX) {
            _state = STATE_IDLE;
            _activeUser = "";
            changed = true;
            Serial.println("[FLOOR] Software VOX Dropped: Channel Clear");
        }
    }

    xSemaphoreGive(_mutex);

    if (changed) {
        notifyStateChange();
    }
}

RadioState PttController::getState() {
    RadioState s;
    xSemaphoreTake(_mutex, portMAX_DELAY);
    s = _state;
    xSemaphoreGive(_mutex);
    return s;
}

String PttController::getActiveUser() {
    String u;
    xSemaphoreTake(_mutex, portMAX_DELAY);
    u = _activeUser;
    xSemaphoreGive(_mutex);
    return u;
}

bool PttController::isBusy() {
    return getState() != STATE_IDLE;
}

void PttController::onStateChange(StateChangeCallback callback) {
    _stateCallback = callback;
}

void PttController::notifyStateChange() {
    if (_stateCallback) {
        _stateCallback(_state, _activeUser, _state != STATE_IDLE);
    }
}
