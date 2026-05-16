#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Updatable.h>
#include "LittleFS.h"

#include "constants/NetworkConstants.h"
#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "network/Config.h"
#include <map>

AsyncWebServer server(80);
AsyncWebSocket webSocket("/ws");

IPAddress appIP;
static bool appConnected = false;

std::map<String, std::function<void(String)>> jsonFunctionCallRegistry;
std::map<char, std::function<void(uint8_t*, size_t)>> binaryFunctionCallRegistry;

void NetworkInit() {
    initWifi();
    initLittleFS();
    initWebSocket();
    initWebPage();

    registerBinaryReceiveFunction(0x02, [](uint8_t *data, size_t len) {sendPong();});

    server.begin();
}

void initWifi() {
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
    Serial.println("WiFi AP Active. Device IP: " + WiFi.softAPIP().toString());

    //TODO: Check for connection and wait
}

void initLittleFS() {
    if (!LittleFS.begin(true)) {
        Serial.println("An error has occured while mounting LittleFS");
        return;
    }

    Serial.println("LittleFS Mounted Succesfully");
}

void initWebSocket() {
    webSocket.onEvent(onWebSocketEvent);
    server.addHandler(&webSocket);
}

void initWebPage() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/index.html", "text/html");
    });

    server.serveStatic("/", LittleFS, "/");
}

void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
    switch (type) {
        case WS_EVT_CONNECT:
            Serial.printf("WebSocket client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
            appConnected = true;
            ConfigReRequest();
            break;
        case WS_EVT_DISCONNECT:
            Serial.printf("WebSocket client #%u disconnected\n", client->id());
            appConnected = false;
            webSocket.closeAll();
            break;
        case WS_EVT_DATA:
            handleWebSocketMessage(arg, data, len);
            break;
        case WS_EVT_PONG:
            break;
        case WS_EVT_ERROR:
            break;
    };
}



// ----------------------------Registry-------------------------------------

void registerJsonReceiveFunction(String listeningType, std::function<void(String)> function) {
    jsonFunctionCallRegistry[listeningType] = function;
}

void registerBinaryReceiveFunction(char listeningType, std::function<void(uint8_t*, size_t len)> function) {
    binaryFunctionCallRegistry[listeningType] = function;
}

// ----------------------------Receive Functions----------------------------

void handleWebSocketMessage(void *arg, uint8_t *data, size_t len) {
    if (len < 1 || data == nullptr) {
        SendError("Empty or null packet received");
        return;
    }

    if (data[0] != '{') {
        auto it = binaryFunctionCallRegistry.find(data[0]);

        if (it != binaryFunctionCallRegistry.end()) {
            it->second(data, len);
        } else {
            Serial.printf("Unknown packet header: 0x%02x\n", data[0]);
            SendLog("Unknown packet header: 0x%02x\n " + (String)data[0]);
        }
        return;
    }

    JsonDocument doc;
    
    DeserializationError error = deserializeJson(doc, data, len);
    if (error) {
        SendError("Error deserializing JSON: " + doc.as<String>());
        return;
    }

    const char* type = doc["type"];

    if (!type) {
        SendWarning("No type found in JSON packet, packet ignored: " + doc.as<String>());
        return;
    }
    else {
        auto it = jsonFunctionCallRegistry.find(type);
        if (it != jsonFunctionCallRegistry.end()) {
            it->second(doc.as<String>()); // actually call the function
        } else {
            Serial.printf("Unknown packet type: %s\n", type);
        }
    }
}

// ----------------------------Send Functions----------------------------

void SendPacket(const String &json) {
    webSocket.textAll(json);
}

void sendPong() {
    char msg[2] = {0x02, 0x00};

    webSocket.textAll(msg);
}

//----------------------------Other Functions----------------------------

bool GetAppConnection() {
    return appConnected;
}