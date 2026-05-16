#include <ArduinoJson.h>
#include <WString.h>
#include <Updatable.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "network/Controller.h"

// Packet Structure (23 bytes, little-endian):
//   [0:1]   uint8   type           - Packet type (0x01 = input)
//   [1:3]   uint16  sequence       - Packet counter (0-65535)
//   [3:7]   uint32  timestamp      - milliseconds since epoch
//   [7:9]   int16   leftStickX     - Left joystick X axis (-32768 to 32767)
//   [9:11]  int16   leftStickY     - Left joystick Y axis (-32768 to 32767)
//   [11:13] int16   rightStickX    - Right joystick X axis (-32768 to 32767)
//   [13:15] int16   rightStickY    - Right joystick Y axis (-32768 to 32767)
//   [15:17] uint16  leftTrigger    - Left trigger (0-65535)
//   [17:19] uint16  rightTrigger   - Right trigger (0-65535)
//   [19:23] uint32  buttonMask     - Button bitmask (bit 0=A, 1=B, 2=X, 3=Y, etc.)

ControllerState lastControllerState;

void ControllerUpdate();
void ControllerInit();
void ParseBinaryPacket(uint8_t *data, size_t len);
float axisMap(int16_t value, int16_t inMin, int16_t inMax, float outMin, float outMax, float deadzone);
float axisMap(uint16_t value, uint16_t inMin, uint16_t inMax, float outMin, float outMax, float deadzone);

const float AXIS_DEADZONE = 0.1;

void ControllerInit() {
    registerBinaryReceiveFunction(0x01, [](uint8_t *data, size_t len) {ParseBinaryPacket(data, len);});
}

void ParseBinaryPacket(uint8_t *data, size_t len) {
    ControllerState state;

    if (len < 23) {
        SendWarning("Input packet too short, expected 23 bytes but got " + String(len));
        return;
    }

    // Skip header byte [0], data starts at [1]
    state.sequence = data[1] | (data[2] << 8);
    state.timestamp = data[3] | (data[4] << 8) | (data[5] << 16) | (data[6] << 24);
    

    // Handle signed int16_t with proper sign extension
    state.leftStickX = axisMap((int16_t)(data[7] | (data[8] << 8)), -32768, 32767, -1.0f, 1.0f, AXIS_DEADZONE);    
    state.leftStickY = axisMap((int16_t)(data[9] | (data[10] << 8)), -32768, 32767, 1.0f, -1.0f, AXIS_DEADZONE);
    state.rightStickX = axisMap((int16_t)(data[11] | (data[12] << 8)), -32768, 32767, -1.0f, 1.0f, AXIS_DEADZONE);
    state.rightStickY = axisMap((int16_t)(data[13] | (data[14] << 8)), -32768, 32767, 1.0f, -1.0f, AXIS_DEADZONE);

    state.leftTrigger = axisMap((uint16_t)(data[15] | (data[16] << 8)), 0, 65535, 0.0f, 1.0f, 0.0f);
    state.rightTrigger = axisMap((uint16_t)(data[17] | (data[18] << 8)), 0, 65535, 0.0f, 1.0f, 0.0f);
    
    uint32_t buttonMask = data[19] | (data[20] << 8) | (data[21] << 16) | (data[22] << 24);
    
    state.buttonA = buttonMask & 0x01;
    state.buttonB = buttonMask & 0x02;
    state.buttonX = buttonMask & 0x04;
    state.buttonY = buttonMask & 0x08;
    state.buttonLB = buttonMask & 0x10;
    state.buttonRB = buttonMask & 0x20;
    state.buttonSelect = buttonMask & 0x100;
    state.buttonStart = buttonMask & 0x200;
    state.buttonLStick = buttonMask & 0x400;
    state.buttonRStick = buttonMask & 0x800;
    state.buttonUp = buttonMask & 0x1000;
    state.buttonDown = buttonMask & 0x2000;
    state.buttonLeft = buttonMask & 0x4000;
    state.buttonRight = buttonMask & 0x8000;

    lastControllerState = state;
}

ControllerState getControllerState() {
    return lastControllerState;
}

float axisMap(int16_t value, int16_t inMin, int16_t inMax, float outMin, float outMax, float deadzone = 0) {
    float out = (float)(value - inMin) * ((outMax - outMin) / (inMax - inMin)) + outMin;
    
    if (abs(out) < deadzone) {
        return 0.0f;
    }
    return out;
}

float axisMap(uint16_t value, uint16_t inMin, uint16_t inMax, float outMin, float outMax, float deadzone = 0) {
    float out = (float)(value - inMin) * ((outMax - outMin) / (float)(inMax - inMin)) + outMin;
    
    if (abs(out) < deadzone) {
        return 0.0f;
    }
    return out;
}