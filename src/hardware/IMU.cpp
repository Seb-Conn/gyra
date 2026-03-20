#include <Wire.h>
#include <MPU6050.h>

#include "hardware/IMU.h"
#include "network/Telemetry.h"

static MPU6050 imu;

static float gyroBias[3] = {0.0f, 0.0f, 0.0f};

bool IMUInit();
void IMUCalibrate();
IMUData IMURead();
Orientation GetIMUOrientation(const IMUData& imuData);

struct IMUFilter {
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;

    unsigned long lastMs = 0;
    float alpha = 0.98f; // Complementary filter coefficient
};

static IMUFilter imuFilter;


bool IMUInit() {
    imuFilter = IMUFilter();

    Wire.begin(22, 21);
    imu.initialize();

    //Set accelerometer and gyroscope ranges
    imu.setFullScaleAccelRange(MPU6050_ACCEL_FS_2);   // ±2g
    imu.setFullScaleGyroRange(MPU6050_GYRO_FS_250);   // ±250°/s

    return imu.testConnection();
}

void IMUCalibrate() {
    const int samples = 1000;

    long gyroSum[3] = {0, 0, 0};

    int16_t ax, ay, az;
    int16_t gx, gy, gz;

    SendLog("Calibrating IMU. Keep robot stationary.");

    for (int i = 0; i < samples; i++) {
        imu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

        gyroSum[0] += gx;
        gyroSum[1] += gy;
        gyroSum[2] += gz;

        delay(2); // Small delay to allow sensor to stabilize
    }

    gyroBias[0] = gyroSum[0] / (float)samples / 131.0f; // Convert to °/s
    gyroBias[1] = gyroSum[1] / (float)samples / 131.0f;
    gyroBias[2] = gyroSum[2] / (float)samples / 131.0f;

    SendLog("IMU Calibration complete.");

    Serial.println("Gyro Bias X: " + (String) gyroBias[0]);
    Serial.println("Gyro Bias Y: " + (String) gyroBias[1]);
    Serial.println("Gyro Bias Z: " + (String) gyroBias[2]);
}

IMUData IMURead() {
    IMUData data;

    int16_t ax, ay, az;
    int16_t gx, gy, gz;

    imu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

    data.ax = ax / 16384.0f; // Convert to g
    data.ay = ay / 16384.0f;
    data.az = az / 16384.0f;

    data.gx = (gx / 131.0f - gyroBias[0]) * DEG_TO_RAD; // Convert to rad/s
    data.gy = (gy / 131.0f - gyroBias[1]) * DEG_TO_RAD;
    data.gz = (gz / 131.0f - gyroBias[2]) * DEG_TO_RAD;

    data.timestamp = millis();

    return data;
}

Orientation GetIMUOrientation(const IMUData& imuData) {
    static float roll = 0.0f;
    static float pitch = 0.0f;
    static float yaw = 0.0f;

    static unsigned long lastMs = 0;

    float dt = 0.0f;

    if (lastMs != 0) {
        dt = (imuData.timestamp - lastMs) * 0.001f; // Convert ms to seconds
    }

    lastMs = imuData.timestamp;

    if (dt <= 0.0f || dt > 0.05f) {
        dt = 0.01f; // Default to 10ms if invalid dt
    }

    roll += imuData.gx * dt;
    pitch += imuData.gy * dt;
    yaw += imuData.gz * dt;

    float rollAcc = atan2(imuData.ay, imuData.az);

    float denominator = sqrt(imuData.ay * imuData.ay + imuData.az * imuData.az);

    if (denominator < 0.01f) {
        denominator = 0.01f; // Prevent division by zero and exponential error near zero
    }

    float pitchAcc = atan2(-imuData.ax, denominator);

    if (fabs(pitchAcc) < 1.55f) // ~89 degrees
    {
        roll = imuFilter.alpha * roll + (1.0f - imuFilter.alpha) * rollAcc;
        pitch = imuFilter.alpha * pitch + (1.0f - imuFilter.alpha) * pitchAcc;
    }

    return {roll, pitch, yaw};
}