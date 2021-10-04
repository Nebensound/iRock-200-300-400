/**
 * @file IO.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines all IOs and provides the functions
 * @version 0.2
 * @date 23.09.2021
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#include "IO.h"
#include <limits.h>
#include <Arduino.h>
#include <../../../src/definitions.h>
#include <powint.h>
#include "stm32yyxx_ll_adc.h"
#include "stm32l0xx_ll_system.h"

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
 * @brief contains all flexible data
 *
 */
IOdataFL iodataFL[LastIOID];

/**
 * @brief setup classes
 *
 */
static void IOsetup()
{
}

/**
 * @brief Initialises IO.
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
    case VREF_INT_EXTERN:
        switch (iodataFI[id].m_pin)
        {
        case PB0:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
            return true;
        case PB1:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
            return true;
        default:
            HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
            return false;
        }
        break;
    default:
        return false;
    }
}

/**
 * @brief prints the pin to the commandline
 *
 * @param id IOID of the IO
 * @param linebreak true if there should follow a linebreak after the pin
 */
void IO::printpin(IOID id, bool linebreak)
{
    Serial.print(iodataFI[id].m_pin);
    if (linebreak)
        Serial.println("");
}

/**
 * @brief write value to output
 *
 * @param id IOID of an output
 * @param value value to set
 * @return bool - false on error
 */
bool IO::write(IOID id, int value)
{
    switch (iodataFI[id].m_physicaltype)
    {
    case OUTPUT:
    case OUTPUT_OPEN_DRAIN:
        analogWrite(iodataFI[id].m_pin, value);
        return true;
    default:
        return false;
    }
}

/**
 * @brief write value to output
 *
 * @param id IOID of an output
 * @param value value to set
 * @return bool - false on error
 */
bool IO::write(IOID id, bool value)
{
    switch (iodataFI[id].m_physicaltype)
    {
    case OUTPUT:
    case OUTPUT_OPEN_DRAIN:
        digitalWrite(iodataFI[id].m_pin, value);
        return true;
    default:
        return false;
    }
}

/**
 * @brief reds value from pin
 * 
 * @param id 
 * @return int - INT_MIN on error, (int)0 = (bool)false, (int)1 = (bool)true
 */
int IO::read(IOID id)
{

    int64_t avalue;
    int thisvalue;
    unsigned int raw;
    unsigned int raw2;
    unsigned int vref;

    switch (iodataFI[id].m_physicaltype)
    {
    case INPUT:
    case INPUT_PULLUP:
    case INPUT_PULLDOWN:
        if (digitalRead(iodataFI[id].m_pin) == HIGH)
            thisvalue = 1;
        else
            thisvalue = 0;
        if (iodataFI[id].m_invert)
            thisvalue = !thisvalue;
        return thisvalue;

    case INPUT_ANALOG:
        if (id == AD_ShuntIOID)
        {
            raw = analogRead(iodataFI[id].m_pin);
            raw2 = analogRead(iodataFI[AD_Virtual_GndIOID].m_pin);
            vref = analogRead(AVREF);
            vref = __LL_ADC_CALC_VREFANALOG_VOLTAGE(vref, LL_ADC_RESOLUTION_12B);
            avalue = raw;
            avalue = avalue - raw2;
            avalue = avalue * vref;
            avalue = avalue / 4095;
            avalue = avalue * powint10(DIGITS);
            avalue = avalue / 1000;
            if (iodataFI[id].m_gain > 0)
            {
                avalue = avalue / iodataFI[id].m_gain;
            }
            else
            {
                avalue = avalue * abs(iodataFI[id].m_gain);
            }
            avalue = avalue * 180;
        }
        else
        {
            raw = analogRead(iodataFI[id].m_pin);
            vref = analogRead(AVREF);
            vref = __LL_ADC_CALC_VREFANALOG_VOLTAGE(vref, LL_ADC_RESOLUTION_12B);
            avalue = raw * vref;
            avalue = avalue / 4095;
            avalue = avalue * powint10(DIGITS);
            avalue = avalue / 1000;
            if (iodataFI[id].m_gain > 0)
            {
                avalue = avalue / iodataFI[id].m_gain;
            }
            else
            {
                avalue = avalue * abs(iodataFI[id].m_gain);
            }
        }

        thisvalue = (int)avalue;
        return thisvalue;

    default:
        return INT_MIN;
    }
}
