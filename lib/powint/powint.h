#ifndef POWINT_H
#define POWINT_H
#include "Arduino.h"
int powint(byte base, byte exponent); // Function to calculate the power of an integer. At the moment only bases 2 and 10 are alowed. If an error acures result will be -1.
int powint2(byte exponent);           // Function to calculate the nth power of an 2.
int powint10(byte exponent);          // Function to calculate the nth power of an 10.

#endif // POWINT_H