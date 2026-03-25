#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "network/Controller.h"
#include "network/Heartbeat.h"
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

    Serial.print("Connecting...");
    while (!GetAppConnection()) {
        NetworkUpdate();
    }

    Serial.println();

    Serial.println("Connected to app");

    SendLog("Robot Conencted Successfully");

    ConfigInit();

    servo1.build();
    servo2.build();

    servo1.setPositionConstraints(0, 180);
    servo2.setPositionConstraints(0, 180);
    servo1.setMotionConstraints(180);
    servo2.setMotionConstraints(180);

    lastUpdateTime = millis();
}

void loop() {
    HeartbeatUpdate();
    TelemetryUpdate();
    NetworkUpdate();
    ControllerUpdate();
    ConfigUpdate();
  
    SetTelemetryData();
    
    servo1.setAngle(servo18Position);
    servo2.setAngle(servo19Position);

    servo1.setAngleWithVelocity(servo18Position, servoVelocity);
    servo2.setAngleWithVelocity(servo19Position, servoVelocity);

    delay(100);

    dt = (millis() - lastUpdateTime);
    lastUpdateTime = millis();

    Updatable::updateAll(dt);
}

void SetTelemetryData() {
    IMUData imuData = IMURead();
    AddTelemetry("accel_x", String(imuData.ax));
    AddTelemetry("accel_y", String(imuData.ay));
    AddTelemetry("accel_z", String(imuData.az));
    AddTelemetry("gyro_x", String(imuData.gx * RAD_TO_DEG));
    AddTelemetry("gyro_y", String(imuData.gy * RAD_TO_DEG));
    AddTelemetry("gyro_z", String(imuData.gz * RAD_TO_DEG));

    AddTelemetry("Servo 18 Target", String(servo1.getTargetAngle()));
    AddTelemetry("Servo 18 Position", String(servo1.getCurrentAngle()));
}