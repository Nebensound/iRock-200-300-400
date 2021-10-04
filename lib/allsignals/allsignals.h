/**
 * @file allsignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Main include file for the allsignals library
 * @version 0.2
 * @date 23.09.2021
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
#define UPDATE_INTERVAL 100
#define MEAN_ARRAY_LENGTH 20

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
    int m_raw;  // raw analog value (not callibrated or scaled but corrected with gain). In case of output current value.
    int m_min;  // min of analog values since start of runtime
    int m_mean; // mean (divided integral) of analog values since start of runtime
    int m_max;  // max of analog values since start of runtime
    int m_mean_array[MEAN_ARRAY_LENGTH];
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
 * @brief Defines the struct with the all (flexible and fixed) signal data for transfer.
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
 * Defines all flexible values for the signal
 */
#define SignaldataFlexDATA \
    Signalvalues signalvalues;

struct Signaldata
{
    SignaldataFixedDATA;
    SignaldataFlexDATA
};

/**
 * @brief Defines the struct with the fixed (stored only in flash) signal data.
 *
 */
struct SignaldataFixed
{
    SignaldataFixedDATA
};

/**
 * @brief Defines the struct with the flexible (stored in ram) signal data.
 *
 */
struct SignaldataFlex
{
    SignaldataFlexDATA
};

/**
 * @brief Array containing all fixed signal data indexed by SingnalID.
 *
 */
extern const SignaldataFixed signaldataFI[LastSignalID];

/**
 * @brief Array containing all flexibel signal data indexed by IOID.
 *
 */
extern SignaldataFlex signaldataFL[LastIOID];

/**
 * @brief Class providing all functions for signalhandeling.
 *
 */
namespace Allsignals
{
    static byte digets;
    IOID getIOID(SignalID id, byte index = 0);
    SignalID getSignalID(IOID id);
    bool init(SignalID id);

    void setup(bool print = false);
    void update();
    int read(SignalID id, Analogvaluetype type, bool print);
    bool read(SignalID id, bool print);
    bool write(SignalID id, unsigned int value);
    bool write(SignalID id, bool value);
    void digitalwrite(SignalID id, bool value);
    //    Signaldata info(SignalID id);
    const char *name(SignalID id);
    const char *description(SignalID id);
    const char *unit(SignalID id);
    SignalType type(SignalID id);
    bool readDigital(SignalID id, bool last=false);
    bool button(SignalID id, bool istbutton);
    bool button(SignalID id);
    void blink(SignalID id, unsigned int time, bool continues = false);
    void print(SignalID id, Analogvaluetype type);
    void print();
};
