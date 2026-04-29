#pragma once
#include "config/PIDConfig.h"

class PIDController {
    public:
        PIDController(PIDConfig config);

        float calculate(float measurement, float dt);
        void setSetpoint(float setpoint);
        void reset();

    protected:
        PIDConfig config;
        float setpoint;
        float integral;
        float previousError;
};