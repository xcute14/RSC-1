#include "network_manager.h"
#include "ptt_controller.h"
#include "audio_manager.h"

NetworkManager NETWORK;

NetworkManager::NetworkManager() 
    : _server(HTTP_SERVER_PORT), _ws(WS_PATH) {}

void NetworkManager::begin() {
    initLittleFS();
    initWiFi();
    initWebServer();
}

void NetworkManager::initWiFi() {
    WiFi.mode(WIFI_AP_STA);

    // 1. Start Access Point (Always available for direct connection)
    WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASS);
    IPAddress apIP = WiFi.softAPIP();
    Serial.printf("[WIFI] Access Point '%s' started. IP: %s\n", WIFI_AP_SSID, apIP.toString().c_str());

    // 2. Connect to local LAN / Station Wi-Fi
    Serial.printf("[WIFI] Connecting to Station Wi-Fi '%s'...\n", WIFI_STA_SSID);
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASS);

    // Allow non-blocking connection attempt (10 attempts)
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 10) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WIFI] Connected to Local LAN! IP: %s\n", WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WIFI] Could not connect to Station Wi-Fi. Operating in AP Mode.");
    }
}

void NetworkManager::initLittleFS() {
    if (!LittleFS.begin(true)) {
        Serial.println("[FS] ERROR: LittleFS Mount Failed!");
        return;
    }
    Serial.println("[FS] LittleFS Mounted successfully.");

    if (LittleFS.exists("/index.html")) {
        Serial.println("[FS] /index.html found and ready to serve.");
    } else {
        Serial.println("[FS] WARNING: /index.html not found! Please run 'Upload Filesystem Image'.");
    }
}

void NetworkManager::initWebServer() {
    // 1. Setup WebSocket handler
    _ws.onEvent([this](AsyncWebSocket *server, AsyncWebSocketClient *client, 
                       AwsEventType type, void *arg, uint8_t *data, size_t len) {
        this->onWebSocketEvent(server, client, type, arg, data, len);
    });
    _server.addHandler(&_ws);

    // 2. Serve Web App UI from LittleFS
    _server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        if (LittleFS.exists("/index.html")) {
            request->send(LittleFS, "/index.html", "text/html");
        } else {
            request->send(200, "text/plain", 
                "POC-LINK V2 Gateway is Running!\nPlease upload index.html to LittleFS.");
        }
    });

    // 3. API endpoint for status
    _server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {
        JsonDocument doc;
        doc["status"] = "OK";
        doc["model"] = "ICOM IC-2300 Edition";
        doc["ip"] = WiFi.localIP().toString();
        doc["ap_ip"] = WiFi.softAPIP().toString();
        doc["state"] = PTT.getState();
        doc["active_user"] = PTT.getActiveUser();
        doc["vox_level"] = AUDIO.getCurrentAudioLevel();
        doc["vox_thresh"] = AUDIO.getVoxThreshold();

        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });

    // 3.1 API endpoint for active connected users
    _server.on("/api/users", HTTP_GET, [this](AsyncWebServerRequest *request) {
        JsonDocument doc;
        JsonArray arr = doc["users"].to<JsonArray>();
        std::vector<String> seen;
        for (const auto& pair : _connectedUsers) {
            String u = pair.second;
            u.trim();
            if (u.length() > 0) {
                bool dup = false;
                for (const auto& s : seen) {
                    if (s.equalsIgnoreCase(u)) { dup = true; break; }
                }
                if (!dup) {
                    seen.push_back(u);
                    arr.add(u);
                }
            }
        }
        String res;
        serializeJson(doc, res);
        request->send(200, "application/json", res);
    });

    // 4. Start HTTP Server
    _server.begin();
    Serial.println("[HTTP] Web Server started on port " + String(HTTP_SERVER_PORT));
}

void NetworkManager::onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
                                      AwsEventType type, void *arg, uint8_t *data, size_t len) {
    switch (type) {
        case WS_EVT_CONNECT: {
            Serial.printf("[WS] Client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
            // Send current state to newly connected client
            JsonDocument doc;
            doc["type"] = "STATE";
            doc["state"] = (PTT.getState() == STATE_APP_TX) ? "APP_TX" : 
                           (PTT.getState() == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
            doc["user"] = PTT.getActiveUser();
            doc["busy"] = PTT.isBusy();

            String response;
            serializeJson(doc, response);
            client->text(response);

            // Send current active stations list immediately to newly connected client
            sendUserListTo(client);
            break;
        }
        case WS_EVT_DISCONNECT: {
            Serial.printf("[WS] Client #%u disconnected\n", client->id());
            String disconnectedUser = _connectedUsers.count(client->id()) ? _connectedUsers[client->id()] : ("Client_" + String(client->id()));
            if (PTT.getActiveUser() == disconnectedUser) {
                PTT.releaseTransmit(disconnectedUser);
            }
            _connectedUsers.erase(client->id());
            broadcastUserList();
            break;
        }
        case WS_EVT_DATA: {
            AwsFrameInfo *info = (AwsFrameInfo*)arg;
            if (info->final && info->index == 0 && info->len == len) {
                if (info->opcode == WS_TEXT) {
                    handleTextMessage(client, data, len);
                } else if (info->opcode == WS_BINARY) {
                    handleBinaryMessage(client, data, len);
                }
            }
            break;
        }
        default:
            break;
    }
}

void NetworkManager::handleTextMessage(AsyncWebSocketClient *client, uint8_t *data, size_t len) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, data, len);
    if (error) {
        return;
    }

    String type = doc["type"] | "";
    String defaultUser = _connectedUsers.count(client->id()) ? _connectedUsers[client->id()] : ("Client_" + String(client->id()));

    if (type == "USER_LOGIN") {
        String user = doc["user"] | "";
        if (user.isEmpty()) user = defaultUser;

        // Check if username is already taken by another active client
        bool duplicate = false;
        for (const auto& pair : _connectedUsers) {
            if (pair.first != client->id() && pair.second.equalsIgnoreCase(user)) {
                AsyncWebSocketClient *other = _ws.client(pair.first);
                if (other && other->status() == WS_CONNECTED) {
                    duplicate = true;
                    break;
                }
            }
        }

        if (duplicate) {
            Serial.printf("[AUTH] Login REJECTED: User '%s' already exists in system!\n", user.c_str());
            JsonDocument rej;
            rej["type"] = "LOGIN_REJECTED";
            rej["reason"] = "DUPLICATE_USER";
            rej["user"] = user;
            rej["message"] = "ชื่อ User '" + user + "' มีผู้ใช้งานในระบบอยู่แล้ว กรุณาเปลี่ยนชื่อใหม่ในหน้าตั้งค่า";
            String res;
            serializeJson(rej, res);
            client->text(res);
            return;
        }

        _connectedUsers[client->id()] = user;
        Serial.printf("[AUTH] User Login: %s (Client #%u)\n", user.c_str(), client->id());
        broadcastUserList();

    } else if (type == "USER_LOGOUT") {
        String user = _connectedUsers.count(client->id()) ? _connectedUsers[client->id()] : defaultUser;
        Serial.printf("[AUTH] User Logout: %s (Client #%u)\n", user.c_str(), client->id());
        _connectedUsers.erase(client->id());
        broadcastUserList();

    } else if (type == "GET_USERS") {
        sendUserListTo(client);

    } else if (type == "PTT_DOWN") {
        String user = doc["user"] | defaultUser;
        bool ok = PTT.requestTransmit(user);
        
        JsonDocument ack;
        ack["type"] = "PTT_ACK";
        ack["granted"] = ok;
        String res;
        serializeJson(ack, res);
        client->text(res);
        broadcastUserList(user);

    } else if (type == "PTT_UP") {
        String user = doc["user"] | defaultUser;
        PTT.releaseTransmit(user);
        broadcastUserList();

    } else if (type == "SET_VOX") {
        uint16_t thresh = doc["threshold"] | VOX_DEFAULT_THRESHOLD;
        AUDIO.setVoxThreshold(thresh);

    } else if (type == "PING") {
        // Keepalive heartbeat: if client sends user, ensure registry is up-to-date
        String user = doc["user"] | "";
        if (!user.isEmpty() && (!_connectedUsers.count(client->id()) || _connectedUsers[client->id()] != user)) {
            _connectedUsers[client->id()] = user;
            broadcastUserList();
        }
        client->text("{\"type\":\"PONG\"}");
    }
}

void NetworkManager::handleBinaryMessage(AsyncWebSocketClient *client, uint8_t *data, size_t len) {
    // If client is currently the active speaker, stream audio to PCM5102A (Radio MIC)
    if (PTT.getState() == STATE_APP_TX) {
        AUDIO.writeAudioToRadio(data, len);

        // Echo/Party line: forward audio to all OTHER connected clients so they can hear too
        for (auto& c : _ws.getClients()) {
            if (c.status() == WS_CONNECTED && c.id() != client->id()) {
                c.binary(data, len);
            }
        }
    }
}

void NetworkManager::broadcastUserList(const String& speaker) {
    JsonDocument doc;
    doc["type"] = "USER_LIST";
    JsonArray users = doc["users"].to<JsonArray>();

    std::vector<String> uniqueUsers;
    for (auto const& pair : _connectedUsers) {
        if (pair.second.length() > 0) {
            bool exists = false;
            for (const auto& u : uniqueUsers) {
                if (u == pair.second) { exists = true; break; }
            }
            if (!exists) uniqueUsers.push_back(pair.second);
        }
    }
    for (const auto& u : uniqueUsers) {
        users.add(u);
    }
    doc["count"] = users.size();
    if (speaker.length() > 0) {
        doc["speaker"] = speaker;
    }

    String jsonString;
    serializeJson(doc, jsonString);
    _ws.textAll(jsonString);
}

void NetworkManager::sendUserListTo(AsyncWebSocketClient *client, const String& speaker) {
    if (!client || client->status() != WS_CONNECTED) return;

    JsonDocument doc;
    doc["type"] = "USER_LIST";
    JsonArray users = doc["users"].to<JsonArray>();

    std::vector<String> uniqueUsers;
    for (auto const& pair : _connectedUsers) {
        if (pair.second.length() > 0) {
            bool exists = false;
            for (const auto& u : uniqueUsers) {
                if (u == pair.second) { exists = true; break; }
            }
            if (!exists) uniqueUsers.push_back(pair.second);
        }
    }
    for (const auto& u : uniqueUsers) {
        users.add(u);
    }
    doc["count"] = users.size();
    if (speaker.length() > 0) {
        doc["speaker"] = speaker;
    }

    String jsonString;
    serializeJson(doc, jsonString);
    client->text(jsonString);
}

void NetworkManager::broadcastState(RadioState state, const String& user, bool busy) {
    JsonDocument doc;
    doc["type"] = "STATE";
    doc["state"] = (state == STATE_APP_TX) ? "APP_TX" : 
                   (state == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
    doc["user"] = user;
    doc["busy"] = busy;

    String jsonString;
    serializeJson(doc, jsonString);
    _ws.textAll(jsonString);
}

void NetworkManager::broadcastSMeter(int bars, const String& label) {
    JsonDocument doc;
    doc["type"] = "SMETER";
    doc["bars"] = bars;
    doc["label"] = label;

    String jsonString;
    serializeJson(doc, jsonString);
    _ws.textAll(jsonString);
}

void NetworkManager::broadcastFrequency(const String& freq, const String& sub, const String& channel) {
    JsonDocument doc;
    doc["type"] = "FREQ";
    doc["val"] = freq;
    doc["sub"] = sub;
    doc["channel"] = channel;

    String jsonString;
    serializeJson(doc, jsonString);
    _ws.textAll(jsonString);
}

void NetworkManager::broadcastAudioChunk(const uint8_t* pcmData, size_t length) {
    _ws.binaryAll((uint8_t*)pcmData, length);
}

size_t NetworkManager::getConnectedClientCount() {
    return _ws.count();
}
