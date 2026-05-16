#include <ArduinoJson.h>
#include <WString.h>
#include <Updatable.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "config/ConfigRegistry.h"
#include "config/ConfigVariable.h"

void ConfigInit();
void ConfigUpdate(String packet);
void SendConfigRequest(String key, float defaultValue, float min, float max);

static const int CONFIG_UPDATE_INTERVAL = 50; // Check for config updates every 100 ms

JsonDocument docRecv; 
JsonDocument docSend;

void ConfigInit() {
    for (auto& entry : GetConfigEntries()) {
        SendConfigRequest(entry.name, entry.defaultValue, entry.minValue, entry.maxValue);
    }

    registerJsonReceiveFunction("config", [](String packet) {ConfigUpdate(packet);});
}

void ConfigReRequest() {
    for (auto& entry : GetConfigEntries()) {
        SendConfigRequest(entry.name, entry.defaultValue, entry.minValue, entry.maxValue);
    }
}

void ConfigUpdate(String packet) {
    if (packet == "") return;
    Serial.println("Config update processing");

    try {
        deserializeJson(docRecv, packet);
    } catch (const std::exception& e) {
        Serial.println("Failed to parse config update JSON: " + String(e.what()));
        SendError("Failed to parse config update JSON: " + String(e.what()));
        return;
    }

    for (auto& entry : GetConfigEntries()) {
        if (docRecv["key"] == entry.name) {
            Serial.println("Matching key found");

            float value = docRecv["value"] | (entry.ptr != nullptr ? *((float*)entry.ptr) : 0.0f); // Use existing value as default if not provided correctly
            if (entry.ptr != nullptr) {
                Serial.println("Value assigned to config var");
                *((float*)entry.ptr) = value;
            }
        }
    }
}

void SendConfigRequest(String key, float defaultValue, float min, float max) {
    JsonDocument docSend;

    docSend.clear();

    docSend["type"] = "configRequest";
    docSend["key"] = key;
    docSend["value"] = defaultValue;
    docSend["min"] = min;
    docSend["max"] = max;

    String packetContents;
    serializeJson(docSend, packetContents);
    SendPacket(packetContents);
}