#pragma once
#include "bounds/ControllerBounds.h"
#include "PIDConfig.h"

struct PIDFConfig {
    float kp;
    float ki;
    float kd;
    float kf;

    ControllerBounds bounds;

    PIDFConfig(float kp, float ki, float kd, float kf) : kp(kp), ki(ki), kd(kd), kf(kf), bounds(ControllerBounds(0, 0)) {};
    PIDFConfig(float kp, float ki, float kd, float kf, ControllerBounds bounds) : kp(kp), ki(ki), kd(kd), kf(kf), bounds(bounds) {};
    PIDFConfig(PIDConfig pidConfig, float kf) : kp(pidConfig.kp), ki(pidConfig.ki), kd(pidConfig.kd), kf(kf), bounds(pidConfig.bounds) {};
    
    PIDConfig getPIDConfig() {
        return PIDConfig(
            kp,
            ki,
            kd,
            bounds
        );
    }
};