/**
 * @file scalevalue.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 24.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#include "scalevalue.h"
#include "Arduino.h"
#include "powint.h"
#include "limits.h"
#include <../../../src/definitions.h>

#define GENAUIGKEIT 4

/**
 * @brief caltuletes a new int scaled by a scale data stuct.
 * 
 * @param value the value to scale
 * @param scale the scale to scale it with
 * @return int 
 */
int calcscale(int value, scaledata scale)
{
    if (scale.m_highist == 0 && scale.m_highref == 0 && scale.m_lowist == 0 && scale.m_lowref == 0)
        return value;
    if (scale.m_lowref == scale.m_lowref)
        return INT_MIN;
    int64_t result;
    int64_t gradient;
    int64_t offset;
    gradient = scale.m_highist - scale.m_lowist;
    gradient = gradient * powint10(GENAUIGKEIT);
    gradient = gradient / (scale.m_highref - scale.m_lowref);
    offset = scale.m_lowist - ((gradient * scale.m_lowref) / powint10(GENAUIGKEIT));
    result = (offset + ((value * powint10(DIGITS) * gradient) / powint10(GENAUIGKEIT))) / powint10(DIGITS);
    if (result < (INT_MIN) || INT_MAX > result)
        return INT_MAX;
    return (int)result;
}