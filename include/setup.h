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

#ifndef DIGESTS_OF_NAME
#define DIGESTS_OF_NAME 27
#endif // DIGESTS_OF_NAME

#ifndef DIGESTS_OF_UNIT
#define DIGESTS_OF_UNIT 4
#endif // DIGESTS_OF_UNIT

// version of the Software. set while build process.
extern const char version[];

void setuphardware();

#endif // SETUPHARDWARE_H
