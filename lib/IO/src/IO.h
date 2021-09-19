#pragma once

#include <scalevalue.h>
#include "IOdata/data.h"

#include <Arduino.h>

#define VREF_INT_EXTERN 6

enum IOID : byte
{
#define X(SIGNAL) SIGNAL##IOID,
    ALL_IOS
#undef X
        LastIOID
};

extern byte IOIO_SignalID[LastIOID]; // stores the signal ID

struct IOdata
{
    const unsigned int m_pin;          // the pin the input or output is conectet to
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const bool m_invert;               // is the value invertetd?
    const unsigned int m_physicaltype; // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    const scaledata m_scale;           // scale used in this hardware
    const bool m_gpio;                 // if true tis is a pin that may be programed by dip switches or software
};

class IO
{
private:
    IOID m_id; // ID of the Signal

public:
    IO(IOID id);
    ~IO();
    void update(); // updates the value for the signal (read or write)
};

extern IO io[LastIOID];