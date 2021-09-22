/**
 * @file allsignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Main include fill for the allsignals library.
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#include <Arduino.h>
#include "SignalID.h"
#include <TaskManagerIO.h>

// sets the possible IO's per signal.
#define POSSIBLE_IOS_PER_SIGNAL 1
#define UPDATE_INTERVAL 1000

#ifndef POSSIBLE_IOS_PER_SIGNAL
#define POSSIBLE_IOS_PER_SIGNAL 1
#endif

#include <IO.h>

/**
 * @brief Contains all Signal Types.
 * 
 */
enum SignalType : byte
{
    analoginput,
    analogoutput,
    digitalinput,
    digitaloutput,
    LastIOtype
};

/**
 * @brief Contains the various analog value types
 * 
 */
enum Analogvaluetype : byte
{
    RAW,
    MIN,
    MAX,
    MEAN,
};

/**
 * @brief Holds all analog values
 * 
 */
struct Analogvalue
{
    unsigned int m_raw;  // raw analog value (not callibrated or scaled but corected with gain). In case of output current value.
    unsigned int m_min;  // min of analog values since start of runtime
    unsigned int m_mean; // mean (divided integral) of analog values since start of runtime
    unsigned int m_max;  // max of analog values since start of runtime
};

/**
 * @brief Holds all digital values
 * 
 */
struct Digitalvalue
{
    bool m_raw;  // last set value. In case of output current value.
    bool m_last; // the value set befor raw value
};

/**
 * @brief Defines the struct with the all (flexibel and fixed) signal data for transfer.
 * 
 */
union Signalvalues
{
    Analogvalue analogvalue;   // contains analog data
    Digitalvalue digitalvalue; // contains digital data
};

/**
 * Defines all Fixed values for 
 */
#define SignaldataFixedDATA   \
    const char m_name[13];    \
    const char m_unit[3];     \
    const SignalType m_stype; \
    const char m_description[84];

/**
 * Defines all flexibel values for the signal
 */
#define SignaldataFlexDATA         \
    union Signalvalues             \
    {                              \
        Analogvalue analogvalue;   \
        Digitalvalue digitalvalue; \
    };

struct Signaldata
{
    SignaldataFixedDATA
        SignaldataFlexDATA
};

/**
 * @brief Class providing all functions for signalhandeling.
 * 
 */
class Allsignals : public Executable
{
private:
    static byte digets;
    static IO io;
    static IOID getIOID(SignalID id, byte index = 0);
    SignalID getSignalID(IOID id);
    bool init(SignalID id);

public:
    Allsignals();
    ~Allsignals();
    void setup(bool print = false);
    void update();
    int read(SignalID id, Analogvaluetype type, bool print);
    bool read(SignalID id, bool print);
    static bool write(SignalID id, unsigned int value);
    static bool write(SignalID id, bool value);
    static void digitalwrite(SignalID id, bool value);
    Signaldata info(SignalID id);
    bool button(SignalID id, bool istbutton);
    bool button(SignalID id);
    bool blink(SignalID id, unsigned int time, bool continues = false);
    void exec() override
    {
        update();
    }
};

extern Allsignals signals;