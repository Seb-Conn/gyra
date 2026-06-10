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
#include "hardware/ODrive.h"
#include "Updatable.h"

void SetTelemetryData();

ServoDriver servo1(18, 500, 2500); // Example servo on pin 18
ServoDriver servo2(19, 500, 2500); // Example servo on pin 19

ConfigVariable<float> servo18Position("servo18Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servo19Position("servo19Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servoVelocity("servoVelocity", 180.0f, 0.0f, 1000.0f); 

ConfigVariable<float> axis0Position("OdriveAxis0Position", PI, -TWO_PI, TWO_PI);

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

    initODrive();
    ODriveEnable();
}

void loop() {  
    SetTelemetryData();
    
    getODriveAxis(0).setPosition(axis0Position);
    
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

    AddTelemetry("Axis 0 Position", (String)(getODriveAxis(0).getPosition()));
    AddTelemetry("Axis 0 Velocity", (String)(getODriveAxis(0).getVelocity()));
}