#include <WiFi.h>
#include <WiFiUdp.h>
#include <Updatable.h>

#include "constants/NetworkConstants.h"

void NetworkInit();
void NetworkUpdate();
void UpdateAppEndpoint(WiFiUDP &udp);
void pollInputSocket();
void pollConfigSocket();
String GetLastInputPacket();
String GetLastConfigPacket();
void SendTelemetryPacket(const String &json);
void SendLogsPacket(const String &json);
void SendConfigRequestPacket(const String &json);
void SendHeartbeatPacket(const byte data[]);
bool GetAppConnection();

static const int NETWORK_UPDATE_INTERVAL = 10; 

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
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
    Serial.println("WiFi AP Active. Device IP: " + WiFi.softAPIP().toString());

    udpConfig.begin(PORT_CONFIG);
    udpInput.begin(PORT_INPUT);
    udpTelemetry.begin(PORT_TELEMETRY);
    udpConfig.begin(PORT_CONFIG);
    udpConfigRequest.begin(PORT_CONFIG_REQUEST);
    udpHeartbeatSend.begin(PORT_HEARTBEAT_SEND);

    Serial.println("Network initialized and UDP listeners started.");

    Serial.print("Config port listening on ");
    Serial.println(PORT_CONFIG);

    Serial.print("Input port listening on ");
    Serial.println(PORT_INPUT);

    Updatable::registerFunction([](float dt) { NetworkUpdate(); }, NETWORK_UPDATE_INTERVAL);
}

void NetworkUpdate() {
    pollInputSocket();
    pollConfigSocket();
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

void SendHeartbeatPacket(const byte data[]) {
    if (!appConnected) return;

    udpHeartbeatSend.beginPacket(appIP, PORT_HEARTBEAT_SEND);
    udpHeartbeatSend.write(data, 6); // Assuming heartbeat data is 6 bytes
    udpHeartbeatSend.endPacket();
}

//----------------------------Other Functions----------------------------

bool GetAppConnection() {
    return appConnected;
}