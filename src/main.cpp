#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "network/Controller.h"
#include "hardware/IMU.h"
#include "network/Config.h"
#include "hardware/ServoDriver.h"
#include "config/ConfigVariable.h"
#include "Updatable.h"

void SetTelemetryData();
void sendLog(float dt);

ServoDriver servo1(18, 500, 2500); // Example servo on pin 18
ServoDriver servo2(19, 500, 2500); // Example servo on pin 19

ConfigVariable<float> servo18Position("servo18Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servo19Position("servo19Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servoVelocity("servoVelocity", 180.0f, 0.0f, 1000.0f); 

float dt = 0;
float lastUpdateTime = 0;

void setup() {
    Serial.begin(115200);

    NetworkInit();

    if (!IMUInit()) {
        SendError("IMU initialization failed");
        while (true) delay(1000); 
    } else {
        Serial.println("IMU initialized successfully.");
    }

    delay(1000);
    IMUCalibrate();

    Serial.println();

    while (!GetAppConnection()) {
        delay(10);
    }

    Serial.println("Connected to app");

    SendLog("Robot Conencted Successfully");

    servo1.build();
    servo2.build();

    servo1.setPositionConstraints(0, 180);
    servo2.setPositionConstraints(0, 180);
    servo1.setMotionConstraints(180);
    servo2.setMotionConstraints(180);

    TelemetryInit();
    ControllerInit();
    ConfigInit();

    lastUpdateTime = millis();
}

void loop() {  
    SetTelemetryData();
    
    servo1.setAngle(servo18Position);
    servo2.setAngle(servo19Position);

    servo1.setAngleWithVelocity(servo18Position, servoVelocity);
    servo2.setAngleWithVelocity(servo19Position, servoVelocity);

    dt = (millis() - lastUpdateTime);
    lastUpdateTime = millis();

    Updatable::updateAll(dt);
}

void SetTelemetryData() {
    Orientation imuOrientation = GetIMUOrientation(IMURead());
    AddTelemetry("IMU X", (String)(imuOrientation.x * RAD_TO_DEG)); 
    AddTelemetry("IMU Y", (String)(imuOrientation.y * RAD_TO_DEG)); 
    AddTelemetry("IMU Z", (String)(imuOrientation.z * RAD_TO_DEG));

    AddTelemetry("Controller Left Stick X", String(getControllerState().leftStickX));
    AddTelemetry("Controller Left Stick Y", String(getControllerState().leftStickY));
    AddTelemetry("Controller Right Stick X", String(getControllerState().rightStickX));
    AddTelemetry("Controller Right Stick Y", String(getControllerState().rightStickY));

    AddTelemetry("Controller Left Trigger", String(getControllerState().leftTrigger));
    AddTelemetry("Controller Right Trigger", String(getControllerState().rightTrigger));

    AddTelemetry("Controller Button A", String(getControllerState().buttonA));
    AddTelemetry("Controller Button B", String(getControllerState().buttonB));
    AddTelemetry("Controller Button X", String(getControllerState().buttonX));
    AddTelemetry("Controller Button Y", String(getControllerState().buttonY));

    AddTelemetry("Controller Button Up", String(getControllerState().buttonUp));
    AddTelemetry("Controller Button Down", String(getControllerState().buttonDown));
    AddTelemetry("Controller Button Left", String(getControllerState().buttonLeft));
    AddTelemetry("Controller Button Right", String(getControllerState().buttonRight));

    AddTelemetry("Controller Button LB", String(getControllerState().buttonLB));
    AddTelemetry("Controller Button RB", String(getControllerState().buttonRB));

    AddTelemetry("Controller Button Select", String(getControllerState().buttonSelect));
    AddTelemetry("Controller Button Start", String(getControllerState().buttonStart));

    AddTelemetry("Controller Button LStick", String(getControllerState().buttonLStick));
    AddTelemetry("Controller Button RStick", String(getControllerState().buttonRStick));
}