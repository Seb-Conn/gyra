// #include <Arduino.h>
// #include <ESP32Servo.h>
// #include "hardware/ServoDriver.h"
// #include "Updatable.h"

// class ServoDriver : public Updatable {
// public:
//     ServoDriver(int pin, int minUs = 1000, int maxUs = 2000)
//         : servoPin(pin), minPulseUs(minUs), maxPulseUs(maxUs) {}

//         void build() {
//             servo.attach(servoPin, minPulseUs, maxPulseUs);
//             currentPulseUs = (minPulseUs + maxPulseUs) / 2;
//             servo.writeMicroseconds(currentPulseUs);
//         }

//         void setPositionConstraints(int minAngle, int maxAngle) {
//             this->minAngle = minAngle;
//             this->maxAngle = maxAngle;
//         }   

//         void setMotionConstraints(float maxVelocity) {
//             this->maxVelocity = maxVelocity;
//         }

//         void write(float angle) {
//             int pulseUs = map(angle, minAngle, maxAngle, minPulseUs, maxPulseUs);
//             setPulseUs(pulseUs);
//         }

//         void setAngle(float angle) {
//             targetAngle = constrain(angle, minAngle, maxAngle);
//             targetVelocity = maxVelocity; 
//         }

//         void setAngleWithVelocity(float angle, float velocity) {
//             int pulseUs = map(angle, minAngle, maxAngle, minPulseUs, maxPulseUs);
            
//             targetAngle = constrain(angle, minAngle, maxAngle);
//             targetVelocity = constrain(velocity, 0, maxVelocity);
//         }

//         void disable() {
//             servo.detach();
//         }

//         int getTargetAngle() const {
//             return targetAngle;
//         }

//         int getCurrentAngle() const {
//             return currentAngle;
//         }

//         void update(float dt) override {
//             float error = targetAngle - currentAngle;
//             float maxStep = targetVelocity * dt;
//             float step = constrain(error, -maxStep, maxStep);

//             currentAngle += step;
//             write(currentAngle);
//         }

// private:
//     int servoPin;
//     int minPulseUs;
//     int maxPulseUs;
//     float minAngle = 0;
//     float maxAngle = 180;
//     float maxVelocity = 180; // degrees per second
//     int frequency;

//     int currentPulseUs;

//     Servo servo;

//     float targetAngle = 0;
//     float currentAngle = 0;
//     float targetVelocity = 0;

        
//     void setPulseUs(int pulseUs) {
//         pulseUs = constrain(pulseUs, minPulseUs, maxPulseUs);
//         servo.writeMicroseconds(pulseUs);
//         currentPulseUs = pulseUs;
//     }
// };