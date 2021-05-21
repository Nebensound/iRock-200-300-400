#ifndef COMMANDLINE_CONFIGURE_H
#define COMMANDLINE_CONFIGURE_H
#include "Arduino.h"
#include "pinout.h"

// provides command configure
void cmdconfigure(String command);
// provides tool to choose hardware
void cmdconfigurehardware(String command);
// provides tool to set calibration values
void cmdconfigurecalibration(String command);
enum calibrationvalues{factor = none + 1, offset};
// sets calibration values
void cmdconfigurecalibrationwrite(String command, byte type);

#endif // COMMANDLINE_CONFIGURE_H