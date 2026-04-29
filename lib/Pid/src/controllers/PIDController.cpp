#include "PIDController.h"
#include "config/PIDConfig.h"

PIDController::PIDController(PIDConfig config) : config(config), setpoint(0), integral(0), previousError(0) {};

float PIDController::calculate(float measurement, float dt) {
    float error = setpoint - measurement;

    float proportionalOut = config.kp * error;
    integral += error * dt;
    float derivative = (error - previousError) / dt;
    previousError = error;

    float output = proportionalOut + (config.ki * integral) + (config.kd * derivative);

    return config.bounds.get(output);
}

void PIDController::setSetpoint(float setpoint) {
    this->setpoint = setpoint;
}

void PIDController::reset() {
    integral = 0;
    previousError = 0;
}