#pragma once

struct ControllerState {
    uint16_t sequence;
    uint32_t timestamp;
    float leftStickX;
    float leftStickY;
    float rightStickX;
    float rightStickY;
    float leftTrigger;
    float rightTrigger;
    
    bool buttonA, buttonB, buttonX, buttonY, buttonUp, buttonDown, buttonLeft, buttonRight, buttonLB, buttonRB, buttonSelect, buttonStart, buttonLStick, buttonRStick;
};

void ControllerInit();
void ControllerUpdate();

ControllerState getControllerState();