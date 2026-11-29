#pragma once

#include "config.h"
#include <WiFi.h>
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <map>
#include <vector>

class NetworkManager {
public:
    NetworkManager();
    void begin();

    // Broadcast messages to all connected Web / App clients
    void broadcastState(RadioState state, const String& user, bool busy);
    void broadcastSMeter(int bars, const String& label);
    void broadcastFrequency(const String& freq, const String& sub, const String& channel);
    void broadcastAudioChunk(const uint8_t* pcmData, size_t length);
    void broadcastUserList(const String& speaker = "");
    void sendUserListTo(AsyncWebSocketClient *client, const String& speaker = "");

    size_t getConnectedClientCount();

private:
    AsyncWebServer _server;
    AsyncWebSocket _ws;
    std::map<uint32_t, String> _connectedUsers;

    void initWiFi();
    void initLittleFS();
    void initWebServer();
    void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
                           AwsEventType type, void *arg, uint8_t *data, size_t len);
    void handleTextMessage(AsyncWebSocketClient *client, uint8_t *data, size_t len);
    void handleBinaryMessage(AsyncWebSocketClient *client, uint8_t *data, size_t len);
};

extern NetworkManager NETWORK;
