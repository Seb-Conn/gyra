#pragma once

#include "Arduino.h"

// ODrive.Axis.AxisState
enum ODriveAxisState {
    AXIS_STATE_UNDEFINED                     = 0,
    AXIS_STATE_IDLE                          = 1,
    AXIS_STATE_STARTUP_SEQUENCE              = 2,
    AXIS_STATE_FULL_CALIBRATION_SEQUENCE     = 3,
    AXIS_STATE_MOTOR_CALIBRATION             = 4,
    AXIS_STATE_ENCODER_INDEX_SEARCH          = 6,
    AXIS_STATE_ENCODER_OFFSET_CALIBRATION    = 7,
    AXIS_STATE_CLOSED_LOOP_CONTROL           = 8,
    AXIS_STATE_LOCKIN_SPIN                   = 9,
    AXIS_STATE_ENCODER_DIR_FIND              = 10,
    AXIS_STATE_HOMING                        = 11,
    AXIS_STATE_ENCODER_HALL_POLARITY_CALIBRATION = 12,
    AXIS_STATE_ENCODER_HALL_PHASE_CALIBRATION = 13,
    AXIS_STATE_ANTICOGGING_CALIBRATION       = 14,
    AXIS_STATE_HARMONIC_CALIBRATION          = 15,
    AXIS_STATE_HARMONIC_CALIBRATION_COMMUTATION = 16,
};

struct EncoderFeedback {
    float position;
    float velocity;  
};

class ODriveAxis {
public:
    ODriveAxis(Stream& serial, bool axisNumber) : serial(serial), axis(axisNumber) {};

    void setPosition(float position);
    void setPosition(float position, float velocityFeedForward);
    void setPosition(float position, float velocityFeedDorward, float torqueFeedForward);

    void setPositionWithTrapezoidalTrajectory(float position);
    
    void setVelocity(float velocity);
    void setVelocity(float velocity, float torqueFeedForward);
    
    void setTorque(float torque);

    EncoderFeedback getEncoderFeedback();

    inline float getPosition() { return getEncoderFeedback().position; }
    inline float getVelocity() { return getEncoderFeedback().velocity; }

    void setState(ODriveAxisState requestedState);
    ODriveAxisState getState();

private:
    Stream& serial;
    const int axis = 0;
};