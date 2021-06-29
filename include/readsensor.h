#ifndef READSENSOR_H
#define READSENSOR_H
#include <Arduino.h>

// Time to repeat analog reads
extern unsigned int timeanalog;

// Time to repeat digital reads
extern unsigned int timedigital;

// initialization function
void readsensors();
void readanalogsensor(byte id, bool print = false);
void readdigitalsensor(byte id, bool print = false);

#endif // READSENSOR_H