
#pragma once

#include "data.h"

bool checkSensor();
bool readSensor();
bool startSensor();
void wakeSensor();
void calibrateSensor();
sensorData takeAverage(int samples);
