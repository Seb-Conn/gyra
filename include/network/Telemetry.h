#pragma once
#include <ArduinoJson.h>
#include <WString.h>

void TelemetryInit();
void TelemetryUpdate();
void AddTelemetry(String key, String val);
void SendError(String msg);
void SendWarning(String msg);
void SendLog(String msg);