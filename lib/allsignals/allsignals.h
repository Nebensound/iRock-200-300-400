#pragma once

#include "allsignaldata/data.h"
#include <Arduino.h>

enum SignalID : byte
{
#define X(SIGNAL) SIGNAL##SignalID,
    ALL_SIGNALS
#undef X
        LastSignalID
};

#include <IO.h>

enum SignalType : byte
{
    analoginput,
    analogoutput,
    digitalinput,
    digitaloutput,
    LastIOtype
};

struct Signal
{
    const char m_name[13];        // name of the signal
    const char m_unit[3];         // unit the signal is messured in
    const SignalType m_stype;     // IO Type of the signal
    const char m_description[84]; // dascription for the signal
};

enum Analogvaluetype : byte
{
    RAW,
    MIN,
    MAX,
    MEAN,
};

struct Analogvalue
{
    unsigned int m_raw;  // raw analog value (not callibrated or scaled but corected with gain). In case of output current value.
    unsigned int m_min;  // min of analog values since start of runtime
    unsigned int m_mean; // mean (divided integral) of analog values since start of runtime
    unsigned int m_max;  // max of analog values since start of runtime
};

struct Digitalvalue
{
    bool m_raw;  // last set value. In case of output current value.
    bool m_last; // the value set befor raw value
};

union Signalvalues
{
    Analogvalue analogvalue;   // contains analog data
    Digitalvalue digitalvalue; // contains digital data
};

extern const Signal signaldata[LastSignalID]; // array containing all signal data (Signal ID)
extern Signalvalues signalvalues[LastIOID];   // array containing all signalvalues (IOID)

class Allsignals
{
private:
    /* data */
public:
    Allsignals();
    ~Allsignals();
    unsigned int read(SignalID id, Analogvaluetype type); // read given analog data
    bool read(SignalID id);                               // read digital data
    bool write(SignalID id, unsigned int value);          // write analog data
    bool write(SignalID id, bool value);                  // write digital data
};
