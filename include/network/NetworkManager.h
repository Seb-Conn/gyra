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

void SendPacket(const String &json);
void sendPong();

bool GetAppConnection();

void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
void handleWebSocketMessage(void *arg, uint8_t *data, size_t len);

void registerJsonReceiveFunction(String listeningType, std::function<void(String)> function);
void registerBinaryReceiveFunction(char header, std::function<void(uint8_t*, size_t)> function);