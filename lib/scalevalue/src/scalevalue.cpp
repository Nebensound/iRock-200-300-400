#include "scalevalue.h"
#include "Arduino.h"
#include "powint.h"
#include "limits.h"
#include <../../../src/definitions.h>

#define GENAUIGKEIT 4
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