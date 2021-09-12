#ifndef READSENSOR_H
#define READSENSOR_H
#include <Arduino.h>

// initialization function
void readsensors();
void readsensor(byte alliosid);
void printsensor(byte alliosid);

#endif // READSENSOR_H