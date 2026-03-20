#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>

class ServoDriver {
public:
    ServoDriver(int pin, int minUs = 1000, int maxUs = 2000)
        : servoPin(pin), minPulseUs(minUs), maxPulseUs(maxUs) {}

        void build() {
            servo.attach(servoPin, minPulseUs, maxPulseUs);
            currentPulseUs = (minPulseUs + maxPulseUs) / 2;
            servo.writeMicroseconds(currentPulseUs);
        }

        void setAngle(float angle) {
            int pulseWidth = map(angle, 0, 180, minPulseUs, maxPulseUs);
            setPulseUs(pulseWidth);
        }

        void disable() {
            servo.detach();
        }

        int getCurrentAngle() const {
            return map(currentPulseUs, minPulseUs, maxPulseUs, 0, 180);
        }
    
private:
    int servoPin;
    int minPulseUs;
    int maxPulseUs;
    int frequency;

    int currentPulseUs;

    Servo servo;

        
    void setPulseUs(int pulseUs) {
        pulseUs = constrain(pulseUs, minPulseUs, maxPulseUs);
        servo.writeMicroseconds(pulseUs);
        currentPulseUs = pulseUs;
    }
};