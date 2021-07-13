#ifndef SETUPHARDWARE_H
#define SETUPHARDWARE_H
#include <Arduino.h>
#include "main.h"
#include <climits>

#ifndef DIGETS
#define DIGETS 4
#endif // DIGETS

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

// version of the Software. set in build process.
extern const char version[];

void setuphardware();

#endif // SETUPHARDWARE_H
