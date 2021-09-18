#ifndef SIGNALS_H
#define SIGNALS_H
#include "Arduino.h"
#include "data/data.h"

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

class signalvalues
{
private:
    /* data */
public:
    signalvalues(/* args */);
    ~signalvalues();
};

signalvalues::signalvalues(/* args */)
{
}

signalvalues::~signalvalues()
{
}

extern const signal signals[LastSignalID];

#endif // SIGNALS_H