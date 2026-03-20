#pragma once

#include <WiFiUdp.h>
#include <WString.h>

void NetworkInit();
void NetworkUpdate();
String GetLastInputPacket();
String GetLastConfigPacket();
void SendTelemetryPacket(const String &json);
void SendLogsPacket(const String &json);
void SendConfigRequestPacket(const String &json);
void SendHeartbeatPacket(const byte data[]);
bool GetAppConnection();