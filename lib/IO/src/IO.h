#ifndef IO_H
#define IO_H
#include <Arduino.h>

#include "signaldef.h"

enum IOID : byte
{
#define X(SIGNAL) SIGNAL##ID,
    IOS_all
#undef X
        LastIOID
};

#include "storesettings.h"

struct IOdata
{
    const unsigned int m_pin;          // the pin the input or output is conectet to
    const char m_name[27];             // the name of the input
    const unsigned int m_physicaltype; // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const char m_unit[4];              // the unit of the input e.g. V or °C
    const bool m_invert;               // is the value invertetd?
    const char m_description[84];      // description of the signal
    const bool m_gpio;                 // if true tis is a pin that may be programed by dip switches or software
};

struct analogvalues
{
    unsigned int m_raw;
    unsigned int m_min;
    unsigned int m_mean;
    unsigned int m_max;
};

struct digitalvalues
{
    bool m_raw;
    bool m_last;
};

class IO
{
private:
    IOID m_id; // ID of the Signal
    union data
    {
        analogvalues analog;
        digitalvalues digital;
    };

public:
    IO(IOID id);
    ~IO();
    void update(); // updates the value for the signal (read or write)
};

extern IO io[LastIOID];

#endif // IO_H