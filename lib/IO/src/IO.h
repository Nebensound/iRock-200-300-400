/**
 * @file IO.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines all the structs, enums functions related to the IOs
 * @version 0.2
 * @date 23.09.2021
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
 * Defines all flexible data for the signal
 */
#define IOdataFlexibleDATA bool isbutton;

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
 * @brief contains all permanent data datafor an IO
 *
 */
struct IOdataFI
{
    IOdataFixedDATA
};

/**
 * @brief contains all flexible data for an IO
 *
 */
struct IOdataFL
{
    IOdataFlexibleDATA
};

/**
 * @brief contains all data for an IO for transfer
 *
 */
struct IOdata
{
    IOdataFixedDATA
        IOdataFlexibleDATA
};

namespace IO
{
    static byte digets;
    static Settings settings;
    static Cal cal;
    void setup();

    bool init(IOID id);
    void printpin(IOID id, bool linebreak = false);
    bool write(IOID id, int value);
    bool write(IOID id, bool value);
    int read(IOID id);
};

extern const IOdataFI iodataFI[LastIOID];