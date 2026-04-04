#include <ArduinoJson.h>
#include <WString.h>
#include <Updatable.h>

#include "network/NetworkManager.h"
#include "hardware/IMU.h"
#include "constants/NetworkConstants.h"

void TelemetryInit();
JsonDocument BuildTelemetry();
void AddTelemetry(String key, String val);
void TelemetryUpdate();
void SendError(String msg);
void SendWarning(String msg);

class TelemetryEntry {
    public:
        String key;
        String val;

    TelemetryEntry() {
        key = "";
        val = "";
    }

    TelemetryEntry(String _key, String _val) {
        key = _key;
        val = _val;
    } 
};

static int millisLastTelemetrySent = 0;

TelemetryEntry telemetryData[32]; //Max 32 telemetry entries
uint8_t telemetryCount = 0;    // number of entries currently in use

char jsonBuffer[256];

void TelemetryInit() {
    Updatable::registerFunction([](float dt) {TelemetryUpdate(); }, TELEMETRY_INTERVAL);
}

void TelemetryUpdate() {    
    millisLastTelemetrySent = millis();

    String packetContents;
    serializeJson(BuildTelemetry(), packetContents);
    SendPacket(packetContents);
}

void AddTelemetry(String key, String val) { 
    for (int i = 0; i < telemetryCount; i++) {
        if (telemetryData[i].key == key) {
            telemetryData[i].val = val;
            return;
        }
    }

    // 2. Add new key if there is space
    if (telemetryCount < sizeof(telemetryData)) {
        telemetryData[telemetryCount].key = key;
        telemetryData[telemetryCount].val = val;
        telemetryCount++;       // increment the count
    } else {
        SendWarning("Telementry logs exeeds max amount. Unanble to send remaining logs.");
    }
}

JsonDocument BuildTelemetry() {
    JsonDocument doc;

    doc.clear();

    doc["type"] = "telemetry";
    doc["timestamp"] = (String) millis();

    JsonObject data = doc.createNestedObject("data");

    data["battery"] = (String) 35.5; // TODO: Replace with actual battery voltage reading

    for (int i = 0; i < telemetryCount; i++) {
        data[telemetryData[i].key] = telemetryData[i].val;
    }

    return doc;
}

void SendLog(String msg) {
    JsonDocument doc;

    doc.clear();

    doc["type"] = "log";
    doc["timestamp"] = (String) millis();
    doc["msg"] = msg;

    String packetContents;
    serializeJson(doc, packetContents);
    SendPacket(packetContents);
}

void SendWarning(String msg) {
    JsonDocument doc;

    doc.clear();

    doc["type"] = "warning";
    doc["timestamp"] = (String) millis();
    doc["msg"] = msg;

    String packetContents;
    serializeJson(doc, packetContents);
    SendPacket(packetContents);
}

void SendError(String msg) {
    JsonDocument doc;

    doc.clear();

    doc["type"] = "error";
    doc["timestamp"] = (String) millis();
    doc["msg"] = msg;

    String packetContents;
    serializeJson(doc, packetContents);
    SendPacket(packetContents);
}