#include <ArduinoJson.h>
#include <WString.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"

void ControllerUpdate();

JsonDocument doc;

double leftStickX = 0.0;
double leftStickY = 0.0;

double deadzone = 0.1;

void ControllerUpdate() {
    String packetContents = GetLastInputPacket();

    deserializeJson(doc, packetContents);

    if (doc["type"] != "input") return;

    leftStickX = doc["leftStickX"] | 0.0;
    leftStickY = doc["leftStickY"] | 0.0;

    if (abs(leftStickX) < deadzone) {
        leftStickX = 0.0;
    }
    if (abs(leftStickY) < deadzone) {
        leftStickY = 0.0;
    }
}