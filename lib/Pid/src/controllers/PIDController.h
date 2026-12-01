#pragma once
#include "config/PIDConfig.h"

class PIDController {
    public:
        PIDController(PIDConfig config);

        float calculate(float measurement, float dt);
        void setSetpoint(float setpoint);
        float getSetpoint() const;
        void setIntegralBounds(float min, float max);
        float getIntegralMax() const;
        float getIntegralMin() const;

        const PIDConfig& getConfig() const;
        void setConfig(const PIDConfig& config);

        void reset();

    protected:
        PIDConfig config;
        float setpoint;
        float integral;
        float filteredDerivative;

        float previousMeasurement;

        float integralMin = 0;
        float integralMax = 0;
};