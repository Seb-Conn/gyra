#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Updatable.h>
#include "LittleFS.h"

#include "constants/NetworkConstants.h"
#include "network/NetworkManager.h"
#include "network/Telemetry.h"

// void NetworkInit(); //TODO
// void NetworkUpdate(); //TODO
// void UpdateAppEndpoint(WiFiUDP &udp); //TODO
// void pollInputSocket(); //TODO
// void pollConfigSocket(); //TODO
// String GetLastInputPacket(); //TODO
// String GetLastConfigPacket(); //TODO
// void SendTelemetryPacket(const String &json); //TODO
// void SendLogsPacket(const String &json); //TODO
// void SendConfigRequestPacket(const String &json); //TODO
// void SendHeartbeatPacket(const byte data[]); //TODO
// bool GetAppConnection(); //TODO

// void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);

AsyncWebServer server(80);
AsyncWebSocket webSocket("/ws");

WiFiUDP udpConfig;
WiFiUDP udpInput;
WiFiUDP udpTelemetry;
WiFiUDP udpLogs;
WiFiUDP udpConfigRequest;
WiFiUDP udpHeartbeatSend;

String lastInputPacket = "";
String lastConfigPacket = "";

IPAddress appIP;
static bool appConnected = false;

bool inputRead;
bool configRead;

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
            break;
        case WS_EVT_DISCONNECT:
            Serial.printf("WebSocket client #%u disconnected\n", client->id());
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
}

void UpdateAppEndpoint(WiFiUDP &udp) {
    appIP = udp.remoteIP();
    appConnected = true;
}

// ----------------------------Receive Functions----------------------------

void pollInputSocket() {
    int packetSize = udpInput.parsePacket();
    if (!packetSize) return;

    char buffer[512];
    int len = udpInput.read(buffer, sizeof(buffer) - 1);
    buffer[len] = 0;

    UpdateAppEndpoint(udpInput);

    inputRead = false;
    lastInputPacket = String(buffer);
}

void pollConfigSocket() {
    int packetSize = udpConfig.parsePacket();
    if (!packetSize) return;

    char buffer[256];
    int len = udpConfig.read(buffer, sizeof(buffer) - 1);
    buffer[len] = 0;

    UpdateAppEndpoint(udpConfig);

    configRead = false;
    lastConfigPacket = String(buffer);
}

String GetLastInputPacket() {
    if (inputRead) return "";
    inputRead = true;
    return lastInputPacket;
}

String GetLastConfigPacket() {
    if (configRead) return "";
    configRead = true;
    return lastConfigPacket;
}

// ----------------------------Send Functions----------------------------

void SendTelemetryPacket(const String &json) {
    if (!appConnected) return;

    udpTelemetry.beginPacket(appIP, PORT_TELEMETRY);
    udpTelemetry.print(json);
    udpTelemetry.endPacket();
}

void SendLogsPacket(const String &json) {
    if (!appConnected) return;

    udpLogs.beginPacket(appIP, PORT_LOGS);
    udpLogs.print(json);
    udpLogs.endPacket();
}

void SendConfigRequestPacket(const String &json) {
    if (!appConnected) return;

    udpConfigRequest.beginPacket(appIP, PORT_CONFIG_REQUEST);
    udpConfigRequest.print(json);
    udpConfigRequest.endPacket();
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