/**
 * @file IO.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines all the structs, enums and classes connectet to the IOs
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#include <Arduino.h>
#include "IOID.h"
#include <scalevalue.h>
#include <storesettings.h>

/**
 * Defines all flexibel data for the signal
 */
#define IOdataFlexibelDATA bool isbutton;

/**
 * Defines all fixed data for the signal
 */
#define IOdataFixedDATA                \
    const unsigned int m_pin;          \
    const int m_gain;                  \
    const bool m_invert;               \
    const unsigned int m_physicaltype; \
    const scaledata m_scale;           \
    const bool m_gpio;

/**
 * @brief contains all data for an IO for transfer
 *
 */
struct IOdata
{
    IOdataFixedDATA
        IOdataFlexibelDATA
};

class IO
{
private:
    static byte digets;
    static Settings settings;
    static Cal cal;
    void setup();

public:
    IO();
    ~IO();
    bool init(IOID id);
    void printpin(IOID id, bool linebreake = false); // third e is too much
    bool write(IOID id, int value);
    bool write(IOID id, bool value);
};

extern IO io;
