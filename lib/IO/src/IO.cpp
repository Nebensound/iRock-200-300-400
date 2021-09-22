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

IO io;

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
 * @brief setup classes
 * 
 */
void IO::setup()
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
 * @return bool - false on error
 */
bool IO::init(IOID id)
{
    if (id >= LastIOID || id < 0)
        return false;
    switch (iodataFI[id].m_physicaltype)
    {
    case INPUT:
    case INPUT_PULLUP:
    case INPUT_PULLDOWN:
    case INPUT_ANALOG:
        pinMode(iodataFI[id].m_pin, iodataFI[id].m_physicaltype);
    case OUTPUT:
    case OUTPUT_OPEN_DRAIN:
        pinMode(iodataFI[id].m_pin, iodataFI[id].m_physicaltype);
        //write(id, );
        return true;
        break;
    case VREF_INT_EXTERN:
        switch (iodataFI[id].m_pin)
        {
        case PB0:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
            return true;
            break;
        case PB1:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
            return true;
            break;
        default:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
            return false;
            break;
        }
        break;
    default:
        return false;
        break;
    }
}

/**
 * @brief prints the pin to the commandline
 * 
 * @param id IOID of the IO
 * @param linebreake true if there should follow a linebreak after the pin
 */
void IO::printpin(IOID id, bool linebreake)
{
    Serial.print(iodataFI[id].m_pin);
    if (linebreake)
        Serial.println("");
}

/**
 * @brief write value to output
 * 
 * @param id IOID of an output
 * @param value value to set
 * @return bool - false on error
 */
bool write(IOID id, int value)
{
    switch (iodataFI[id].m_physicaltype)
    {
    case OUTPUT:
    case OUTPUT_OPEN_DRAIN:
        analogWrite(iodataFI[id].m_pin, value);
        return true;
        break;

    default:
        return false;
        break;
    }
}

/**
 * @brief write value to output
 * 
 * @param id IOID of an output
 * @param value value to set
 * @return bool - false on error
 */
bool write(IOID id, bool value)
{
    switch (iodataFI[id].m_physicaltype)
    {
    case OUTPUT:
    case OUTPUT_OPEN_DRAIN:
        digitalWrite(iodataFI[id].m_pin, value);
        return true;
        break;

    default:
        return false;
        break;
    }
}