#ifndef SETUP_H
#define SETUP_H
#include <Arduino.h>
#include "general.h"
#include <climits>

// version of the Software. set in build process.
extern const char version[];

void setuphardware(bool print = true);

#endif // SETUP_H
