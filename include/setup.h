#ifndef SETUP_H
#define SETUP_H
#include <Arduino.h>
#include "main.h"
#include <climits>

#if !defined DIGETS0 || !defined DIGETS1 || !defined DIGETS2 || !defined DIGETS3 || !defined DIGETS4 || !defined DIGETS5 || !defined DIGETS6 || !defined DIGETS7 || !defined DIGETS8 || !defined DIGETS9
#define DIGETS2
#endif

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

// version of the Software. set in build process.
extern const char version[];

void setuphardware();

#ifdef DIGETS0
#define DIGETS 0
#define DIGETS_F 1
#endif // DIGETS0
#ifdef DIGETS1
#define DIGETS 1
#define DIGETS_F 10
#endif // DIGETS1
#ifdef DIGETS2
#define DIGETS 2
#define DIGETS_F 100
#endif // DIGETS2
#ifdef DIGETS3
#define DIGETS 3
#define DIGETS_F 1000
#endif // DIGETS3
#ifdef DIGETS4
#define DIGETS 4
#define DIGETS_F 10000
#endif // DIGETS4
#ifdef DIGETS5
#define DIGETS 5
#define DIGETS_F 100000
#endif // DIGETS5
#ifdef DIGETS6
#define DIGETS 6
#define DIGETS_F 1000000
#endif // DIGETS6
#ifdef DIGETS7
#define DIGETS 7
#define DIGETS_F 10000000
#endif // DIGETS7
#ifdef DIGETS8
#define DIGETS 8
#define DIGETS_F 100000000
#endif // DIGETS8
#ifdef DIGETS9
#define DIGETS 9
#define DIGETS_F 1000000000
#endif // DIGETS9

#define EX0 1
#define EX1 10
#define EX2 100
#define EX3 1000
#define EX4 10000
#define EX5 100000
#define EX6 1000000
#define EX7 10000000
#define EX8 100000000
#define EX9 1000000000

#endif // SETUP_H
