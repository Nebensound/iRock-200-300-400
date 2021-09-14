#ifndef POWINT_H
#define POWINT_H
#ifdef ARDUINO
#include "Arduino.h"
#else
#include "stdint.h"
#endif // ARDUINO

int powint(uint8_t base, unsigned int exponent); // Function to calculate the power of an integer. At the moment only bases 2 and 10 are alowed. If an error acures result will be -1.
int powint2(uint8_t exponent);                   // Function to calculate the nth power of an 2.
int powint10(uint8_t exponent);                  // Function to calculate the nth power of an 10.

#endif // POWINT_H