#pragma once

#include <allsignals.h>
#include <scalevalue.h>
#include "IOdata/data.h"

#include <Arduino.h>

enum IOID : byte
{
#define X(SIGNAL) SIGNAL##ID,
    ALL_IOS
#undef X
        LastIOID
};

struct IOdata
{
    const unsigned int m_pin;          // the pin the input or output is conectet to
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const bool m_invert;               // is the value invertetd?
    const unsigned int m_physicaltype; // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    const scaledata m_scale;           // scale used in this hardware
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