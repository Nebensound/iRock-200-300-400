#include "calvalue.h"
#include <powint.h>
#ifdef ARDUINO
#include <Arduino.h>
#endif // ARDUINO
#include <../../../src/definitions.h>

Cal cal;

/**
 * @brief Construct a new Cal object
 *
 */
Cal::Cal()
{
}

/**
 * @brief Destroy the Cal object
 *
 */
Cal::~Cal()
{
}

/**
 * @brief method to apply calibration to given value
 *
 * @param data
 * @param value
 * @return int
 */
int Cal::value(Caldata data, unsigned int value)
{
    int64_t result;
    result = value * data.factor;
    result = result / DIGITS;
    result = result + data.offset;

    return (unsigned int)result;
}