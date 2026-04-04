#pragma once

#include <ESPAsyncWebServer.h>
#include <WiFiUdp.h>
#include <WString.h>

void NetworkInit();
void initWifi();
void initLittleFS();
void initWebSocket();
void initWebPage();
void NetworkUpdate();
void pollInputSocket();
void pollConfigSocket();
String GetLastInputPacket();
String GetLastConfigPacket();
void SendTelemetryPacket(const String &json);
void SendLogsPacket(const String &json);
void SendConfigRequestPacket(const String &json);
void sendPong();
bool GetAppConnection();
void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
void handleWebSocketMessage(void *arg, uint8_t *data, size_t len);