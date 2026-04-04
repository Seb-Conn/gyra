#include <ArduinoJson.h>
#include <WString.h>
#include <Updatable.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"

void ControllerUpdate();
void ControllerInit();

float JOYSTICK_DEADZONE = 0.1;
float INTERVAL = 20;


JsonDocument doc;

float leftStickX = 0.0;
float leftStickY = 0.0;

void ControllerInit() {
    Updatable::registerFunction([](float dt) { ControllerUpdate(); }, INTERVAL);
}

void ControllerUpdate() {
    //String packetContents = GetLastInputPacket();
    String packetContents = "";

    deserializeJson(doc, packetContents);

    if (doc["type"] != "input") return;

    leftStickX = doc["leftStickX"] | 0.0;
    leftStickY = doc["leftStickY"] | 0.0;

    if (abs(leftStickX) < JOYSTICK_DEADZONE) {
        leftStickX = 0.0;
    }
    if (abs(leftStickY) < JOYSTICK_DEADZONE) {
        leftStickY = 0.0;
    }
}