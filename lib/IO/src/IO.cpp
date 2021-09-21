/**
 * @file IO.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines all IO opjects and provides the functions
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#include "IO.h"

/**
 * @brief contains all permanent data datafor an IO
 *
 */
struct IOdataFI
{
    IOdataFixedDATA
};

/**
 * @brief contains all flexibel data datafor an IO
 *
 */
struct IOdataFL
{
    IOdataFlexibelDATA
};

/**
 * @brief contains all fixed IO data
 * 
 */
const IOdataFI iodataFI[LastIOID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_PIN, VAR##_GAIN, VAR##_INVERT, VAR##_TYPE, VAR##_SCALE, VAR##_GPIO},
        REVEAL(ALL_IOS)
#undef X
#undef STR
};

/**
 * @brief contains all flexibel data
 * 
 */
IOdataFL iodataFL[LastIOID];

/**
 * @brief Construct a new IO::IO object
 * 
 */
IO::IO()
{
}

/**
 * @brief Destroy the IO::IO object
 * 
 */
IO::~IO()
{
}

/**
 * @brief Initilises IO.
 * 
 * @param id IOID of the IO
 * @return bool 
 */
bool IO::init(IOID id)
{
    if (id >= LastIOID || id <= 0)
        return false;
    pinMode(iodataFI[id].m_pin, iodataFI[id].m_physicaltype);
    return true;
}