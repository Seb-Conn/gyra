#include "PIDController.h"
#include "config/PIDConfig.h"

#include <algorithm>

PIDController::PIDController(PIDConfig config) : config(config), setpoint(0), integral(0), previousMeasurement(0), filteredDerivative(0) {};

void PIDController::setConfig(const PIDConfig& config) {
    this->config = config;
}

float PIDController::calculate(float measurement, float dt) {
    if (dt <= 0) dt = 1e-6; // Prevent division by zero

    float error = setpoint - measurement;

    float proportionalOut = config.kp * error;

    float rawDerivative = -(measurement - previousMeasurement) / dt; // Measure off of measurement to prevent derivative kick
    filteredDerivative = filteredDerivative + 0.05 * (rawDerivative - filteredDerivative); // Low-pass filter for derivative term
    float derivative = config.kd * filteredDerivative;

    previousMeasurement = measurement;

    integral += error * dt;
    if (integralMax != integralMin && integralMin != 0) {
        integral = std::max(integralMin, std::min(integralMax, integral));
    }

    float output = proportionalOut + (config.ki * integral) + (config.kd * derivative);

    return config.bounds.get(output);
}

void PIDController::setSetpoint(float setpoint) {
    this->setpoint = setpoint;
}

void PIDController::reset() {
    integral = 0;
    previousMeasurement = 0;
    filteredDerivative = 0;
}

float PIDController::getSetpoint() const {
    return setpoint;
}

const PIDConfig& PIDController::getConfig() const {
    return config;
}

void PIDController::setIntegralBounds(float min, float max) {
    integralMin = min;
    integralMax = max;
}

float PIDController::getIntegralMax() const {
    return integralMax;
}

float PIDController::getIntegralMin() const {
    return integralMin;
}