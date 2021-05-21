#ifndef IO_H
#define IO_H
#include "pinout.h"

// Array to store value of pin
struct Value {
  int raw;
  int com;
};
extern struct Value values[maxpins];

// Array to store calibrations of pin
struct Calibration {
  int offset;
  unsigned int factor;
};
extern struct Calibration cals[maxpins];

// initialization function
void readsensors();
void processsensors();
void buttonspress();

void setuphardware();

#endif // IO_H