#ifndef CALVALUE_H
#define CALVALUE_H
struct caldata
{
    unsigned int offset; // offset of the value
    int factor;          // factor to calibrate with
};

#include "storesettings.h"
namespace cal // namespace that stores the nessesary values for the calibration via comandline
{
    caldata get(signalID id, byte digets);                                  // get calibration data
    void reset(signalID id, byte digets);                                   // reset EEPROM to offset 0 and factor 10^DIGETS
    unsigned int value(signalID id, unsigned int value, byte digets);       // method to apply calipration to given value
    void set(caldata data, signalid id, byte digets);                       // method to set the calibration to given values
};

#endif // CALVALUE_H
