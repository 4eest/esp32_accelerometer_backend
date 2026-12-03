#include <Wire.h>
#include <Arduino.h>

#include "data.h"
#include "sensorinterface.h"



void setup() {
  Serial.begin(115200);
  delay(1000);

  // keep trying until the sensor shows up
  while (!startSensor()) {
    delay(1000);
  }

  // board needs to be still for this
  calibrateSensor();
}

void loop() {
  if (!readSensor()) {
    Serial.println("read failed");
    delay(500);
    return;
  }

  // accelleration
  Serial.print("accel: ");
  Serial.print(data.ax);
  Serial.print(", ");
  Serial.print(data.ay);
  Serial.print(", ");
  Serial.print(data.az);

  //degrees per second
  Serial.print("   gyro: ");
  Serial.print(data.gx);
  Serial.print(", ");
  Serial.print(data.gy);
  Serial.print(", ");
  Serial.println(data.gz);

  delay(500);
}
