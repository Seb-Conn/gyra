#pragma once

struct IMUData {
    float ax, ay, az; // Accelerometer data
    float gx, gy, gz; // Gyroscope data

    unsigned long timestamp; // Time of reading
};

struct Orientation {
    float x, y, z;
};

bool IMUInit();
IMUData IMURead();
void IMUCalibrate();
Orientation GetIMUOrientation(const IMUData& imuData);