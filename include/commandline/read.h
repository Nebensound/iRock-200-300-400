#ifndef COMMANDLINE_READ_H
#define COMMANDLINE_READ_H
#include "Arduino.h"

// provides command read
void cmdread(String command = "");

// prints value of pin
void readvalue(int pin, bool raw = false);

// prints value of analog pin
void readvalueAnalog(int pin);

// prints value of digital pin
void readvalueDigital(int pin);

#endif // COMMANDLINE_READ_H