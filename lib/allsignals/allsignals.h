#pragma once

#include "allsignaldata/data.h"
#include <IO.h>
#include <Arduino.h>

enum SignalType : byte
{
    analoginput,
    analogoutput,
    digitalinput,
    digitaloutput,
    LastIOtype
};

enum SignalID : byte
{
#define X(SIGNAL) SIGNAL,
    ALL_SIGNALS
#undef X
        LastSignalID
};

struct signal
{
    const char m_name[13];        // name of the signal
    const char m_unit[3];         // unit the signal is messured in
    const SignalType m_stype;     // IO Type of the signal
    const char m_description[84]; // dascription for the signal
};

struct analogvalues
{
    unsigned int m_raw;  // raw analog value (not callibrated or scaled but corected with gain). In case of output current value.
    unsigned int m_min;  // min of analog values since start of runtime
    unsigned int m_mean; // mean (divided integral) of analog values since start of runtime
    unsigned int m_max;  // max of analog values since start of runtime
};

struct digitalvalues
{
    bool m_raw;  // last set value. In case of output current value.
    bool m_last; // the value set befor raw value
};

class signalvalues
{
private:
    union values
    {
        analogvalues analogvalue;   // contains analog data
        digitalvalues digitalvalue; // contains digital data
    };
    bool button; // set if input is button

public:
    signalvalues(/* args */);
    ~signalvalues();
};

extern const signal signaldata[LastSignalID];
extern signalvalues signals[LastIOID];