#pragma once



struct sensorData {
  float ax;   // accel in g
  float ay;
  float az;
  float gx;   // gyro in degrees per second
  float gy;
  float gz;
};

extern struct sensorData data; // current sensor readings

