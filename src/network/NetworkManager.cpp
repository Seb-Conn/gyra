#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Updatable.h>
#include "LittleFS.h"

#include "constants/NetworkConstants.h"
#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include <map>

AsyncWebServer server(80);
AsyncWebSocket webSocket("/ws");

IPAddress appIP;
static bool appConnected = false;

std::map<String, std::function<void(String)>> functionCallRegistry;

void NetworkInit() {
    initWifi();
    initLittleFS();
    initWebSocket();
    initWebPage();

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
            break;
        case WS_EVT_DISCONNECT:
            Serial.printf("WebSocket client #%u disconnected\n", client->id());
            appConnected = false;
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

void registerFunction(String listeningType, std::function<void(String)> function) {
    functionCallRegistry[listeningType] = function;
}

// ----------------------------Receive Functions----------------------------

void handleWebSocketMessage(void *arg, uint8_t *data, size_t len) {
    StaticJsonDocument<256> doc;
    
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
    
    if (strcmp(type, "ping") == 0) {
        sendPong();
    }
    else {
        auto it = functionCallRegistry.find(type);
        if (it != functionCallRegistry.end()) {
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
    StaticJsonDocument<128> doc;
    doc["type"] = "pong";

    String output;
    serializeJson(doc, output);

    webSocket.textAll(output);
}

//----------------------------Other Functions----------------------------

bool GetAppConnection() {
    return appConnected;
}