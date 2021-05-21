#ifndef COMMANDLINE_READ_H
#define COMMANDLINE_READ_H
#include "Arduino.h"

// provides command read
void cmdread(String command = "");

// prints value of pin
void readvalue(byte pin, bool raw = false);

// prints value of analog pin
void readvalueAnalog(byte pin);

// prints value of digital pin
void readvalueDigital(byte pin);

#endif // COMMANDLINE_READ_H