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

#define SignaldataFixedDATA   \
    const char m_name[13];    \
    const char m_unit[3];     \
    const SignalType m_stype; \
    const char m_description[84];

struct SignaldataFixed
{
    SignaldataFixedDATA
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

#define SignaldataFlexDATA         \
    union Signalvalues             \
    {                              \
        Analogvalue analogvalue;   \
        Digitalvalue digitalvalue; \
    };

struct SignaldataFlex
{
    SignaldataFlexDATA
};

struct Signaldata
{
    SignaldataFixedDATA
        SignaldataFlexDATA
};

union Signalvalues
{
    Analogvalue analogvalue;   // contains analog data
    Digitalvalue digitalvalue; // contains digital data
};

extern const SignaldataFixed signaldataFI[LastSignalID]; // array containing all signal data (Signal ID)
extern SignaldataFlex signaldataFL[LastIOID];            // array containing all signalvalues (IOID)

class Allsignals
{
private:
    byte getIOID(SignalID id); // retuns appropriate IOID
    byte getSignalID(IOID id); // retuns appropriate SignalID
public:
    Allsignals();
    ~Allsignals();
    int read(SignalID id, Analogvaluetype type); // read given analog data. returns INT_MAX or INT_MIN on error
    bool read(SignalID id);                      // read digital data
    bool write(SignalID id, unsigned int value); // write analog data
    bool write(SignalID id, bool value);         // write digital data
    Signaldata info(SignalID id);                // all info to the signal in one struct
    bool button(SignalID id, bool istbutton);    // change inputtype for signal between button and switch
};
