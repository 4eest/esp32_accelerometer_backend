#include "sensorinterface.h"
#include "data.h"
#include <Wire.h>
#include <Arduino.h>

//measuered calibration of sensor
//will take the calibration data over 10 samples 

struct sensorData {
  float cax;   
  float cay;
  float caz;
  float cgx;   
  float cgy;
  float cgz;
};

// checks the sensor is there, returns true if found
bool checkSensor() {
  // call chip and ask for the ID register
  Wire.beginTransmission(0x68);
  Wire.write(0x75);
  Wire.endTransmission(false);

  // get the byte back
  Wire.requestFrom(0x68, 1);
  uint8_t check = Wire.read();

  if (check == 0xFF || check == 0x00) {
    // 0xFF or 0x00 means nobody answered
    Serial.println("sensor not found, check wiring");
    return false;
  } else {
    // real answer, print it (should be 68)
    Serial.print("check: 0x");
    Serial.println(check, HEX);
    return true;
  }
}

void readSensor() {
  // read 14 bytes starting at 0x3B: accel (6), temp (2), gyro (6)
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 14);

  // accel 
  uint8_t xFirst  = Wire.read();
  uint8_t xSecond = Wire.read();
  int16_t xWhole  = (xFirst << 8) | xSecond;

  uint8_t yFirst  = Wire.read();
  uint8_t ySecond = Wire.read();
  int16_t yWhole  = (yFirst << 8) | ySecond;

  uint8_t zFirst  = Wire.read();
  uint8_t zSecond = Wire.read();
  int16_t zWhole  = (zFirst << 8) | zSecond;

  // temperature, skip it 
  Wire.read();
  Wire.read();

  //  gyro 
  uint8_t gxFirst  = Wire.read();
  uint8_t gxSecond = Wire.read();
  int16_t gxWhole  = (gxFirst << 8) | gxSecond;

  uint8_t gyFirst  = Wire.read();
  uint8_t gySecond = Wire.read();
  int16_t gyWhole  = (gyFirst << 8) | gySecond;

  uint8_t gzFirst  = Wire.read();
  uint8_t gzSecond = Wire.read();
  int16_t gzWhole  = (gzFirst << 8) | gzSecond;

  //convert 
  // todo: add the calibration to this section 
  data.ax = xWhole / 16384.0;   // 16384 counts per g at +/-2g
  data.ay = yWhole / 16384.0;
  data.az = zWhole / 16384.0;

  data.gx = gxWhole / 131.0;    // 131 counts per deg/s at +/-250 deg/s
  data.gy = gyWhole / 131.0;
  data.gz = gzWhole / 131.0;
}


// returns true if the sensor works
bool startSensor() {
  Wire.begin(21, 22);
  if (checkSensor()) {
    wakeSensor();
    return true;
  }
  return false;
}

// wakes the chip up (it starts asleep)
void wakeSensor() {
  // write 0x00 to register 0x6B
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();
}

void takeAverage(){ 
    // take average over ten sample periods thats it
}

void calibrateSensor() { 
    //start sensor 
    //get data 
    //calibrate
    //constatly subtract the calibration from the curretn data to give the true value 
struct sensorData calibrateBuffer[10];
}