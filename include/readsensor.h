#ifndef READSENSOR_H
#define READSENSOR_H
#include <Arduino.h>

// initialization function
void readsensors();
void readanalogsensor(byte id);
void readdigitalsensor(byte id);

#endif // READSENSOR_H