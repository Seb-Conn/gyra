#include <ArduinoJson.h>
#include <WString.h>

#include "network/NetworkManager.h"
#include "config/Configurables.h"

Configurables configurables;

struct ConfigEntry {
    String key;
    float defaultValue;
    void* ptr;
    float minimumValue;
    float maximumValue;
};

void ConfigInit();
void BuildConfigurables();
void BuildConfigEntries();
void ConfigUpdate();
void SendConfigRequest(String key, float defaultValue, float min, float max);

JsonDocument docRecv; 
JsonDocument docSend;

ConfigEntry configEntries[2];

void ConfigInit() {
    BuildConfigurables();
    BuildConfigEntries();

    for (ConfigEntry &entry : configEntries) {
        SendConfigRequest(entry.key, entry.defaultValue, entry.minimumValue, entry.maximumValue);
    }
}

void BuildConfigurables() {
    configurables.servo18Position = 0.0f;
    configurables.servo19Position = 0.0f;
}

void BuildConfigEntries() {
        configEntries[0] = {
        "servo18Position",
        configurables.servo18Position,
        &configurables.servo18Position,
        0.0f,
        180.0f
    };

    configEntries[1] = {
        "servo19Position",
        configurables.servo18Position,
        &configurables.servo19Position,
        0.0f,
        180.0f
    };
}

void ConfigUpdate() {
    String packet = GetLastConfigPacket();
    if (packet == "") return;

    Serial.println("Config update processing");

    deserializeJson(docRecv, packet);

    if (docRecv["type"] != "config") return;

    Serial.println("type == config");

    for (ConfigEntry &entry : configEntries) {
        if (docRecv["key"] == entry.key) {
            Serial.println("Matching key found");

            float value = docRecv["value"] | entry.defaultValue;
            if (entry.ptr != nullptr) {
                Serial.println("Value assigned to config var");
                Serial.printf("ptr=%p before=%f\n", entry.ptr, *((float*)entry.ptr));
                *((float*)entry.ptr) = value;
                Serial.printf("after=%f\n", *((float*)entry.ptr));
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
    SendConfigRequestPacket(packetContents);
}