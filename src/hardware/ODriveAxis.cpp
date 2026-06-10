#include "hardware/ODriveAxis.h"
#include "ODriveUARTTools.h"

#include "Arduino.h"

void ODriveAxis::setPosition(float position) {
    setPosition(position, 0, 0);
}

void ODriveAxis::setPosition(float position, float velocityFeedForward) {
    setPosition(position, velocityFeedForward, 0);
}

void ODriveAxis::setPosition(float position, float velocityFeedForward, float torqueFeedForward) {
    serial << F("p ") << axis << F(" ") << position << F(" ") << velocityFeedForward << F(" ")
        << torqueFeedForward << F("\n");
}

void ODriveAxis::setPositionWithTrapezoidalTrajectory(float position) {
    serial << F("t ") << axis << F(" ") << position << F("\n");
}

void ODriveAxis::setVelocity(float velocity) {
    setVelocity(velocity, 0);
};

void ODriveAxis::setVelocity(float velocity, float torqueFeedForward) {
    serial << F("v ") << axis << F(" ") << velocity << F(" ") << torqueFeedForward << F("\n");
};

void ODriveAxis::setTorque(float torque) {
    serial << F("c ") << axis << F(" ") << torque << F("\n");
};

EncoderFeedback ODriveAxis::getEncoderFeedback() {
    // Flush RX
    while (serial.available()) {
        serial.read();
    }

    serial << F("f ") << axis << F("\n");

    String response = readLine(serial);

    int spacePos = response.indexOf(' ');
    if (spacePos >= 0) {
        return {
            response.substring(0, spacePos).toFloat(),
            response.substring(spacePos + 1).toFloat(),
        };
    } else {
        return {0.0f, 0.0f};
    }
}

void ODriveAxis::setState(ODriveAxisState requestedState) {
    setParameter(F("axis0.requested_state"), String((long)requestedState), serial);
}

ODriveAxisState ODriveAxis::getState() {
    return (ODriveAxisState)getParameterAsInt(F("axis0.current_state"), serial);
}
