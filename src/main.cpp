 #include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>

#include "network/NetworkManager.h"
#include "network/Telemetry.h"
#include "network/Controller.h"
#include "hardware/IMU.h"
#include "network/Config.h"
#include "config/ConfigVariable.h"
#include "Updatable.h"
#include "constants\Constants.h"

void SetTelemetryData();

ConfigVariable<float> servo18Position("servo18Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servo19Position("servo19Position", 90.0f, 0.0f, 180.0f);
ConfigVariable<float> servoVelocity("servoVelocity", 180.0f, 0.0f, 1000.0f); 

ConfigVariable<float> axis0Position("OdriveAxis0Position", PI, -TWO_PI, TWO_PI);

float dt = 0;
float lastUpdateTime = 0;

void setup() {
    Serial.begin(ESP_BAUD_RATE);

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

    TelemetryInit();
    ControllerInit();
    ConfigInit();

    lastUpdateTime = millis();
}

void loop() {  
    SetTelemetryData();

    dt = (millis() - lastUpdateTime);
    lastUpdateTime = millis();

    Updatable::updateAll(dt);
}

void SetTelemetryData() {
    Orientation imuOrientation = GetIMUOrientation(IMURead());
    AddTelemetry("IMU X", (String)(imuOrientation.x * RAD_TO_DEG)); 
    AddTelemetry("IMU Y", (String)(imuOrientation.y * RAD_TO_DEG)); 
    AddTelemetry("IMU Z", (String)(imuOrientation.z * RAD_TO_DEG));
}