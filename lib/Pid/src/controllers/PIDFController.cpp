#include "PIDFController.h"

PIDFController::PIDFController(PIDConfig config, float kf) : PIDController(config), kf(kf) {};

float PIDFController::calculate(float measurement, float dt){
    float pidOut = PIDController::calculate(measurement, dt);
    float feedforwardOut = kf * PIDController::setpoint;
    return pidOut + feedforwardOut;
}