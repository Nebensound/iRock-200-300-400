#ifndef SETUP_H
#define SETUP_H
#include <Arduino.h>
#include "main.h"
#include <climits>

#ifndef DIGETS
#define DIGETS 3
#endif // DIGETS

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

// version of the Software. set in build process.
extern const char version[];

void setuphardware();

#endif // SETUP_H
