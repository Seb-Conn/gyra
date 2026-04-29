#pragma once
#include "bounds/ControllerBounds.h"

struct PIDConfig {
    float kp;
    float ki;
    float kd;
    
    ControllerBounds bounds;

    PIDConfig(float kp, float ki, float kd, ControllerBounds bounds) : kp(kp), ki(ki), kd(kd), bounds(bounds) {};
    PIDConfig(float kp, float ki, float kd) : PIDConfig(kp, ki, kd, ControllerBounds(0, 0)) {};
};