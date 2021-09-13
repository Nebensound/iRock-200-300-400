#include "scalevalue.h"
#include "Arduino.h"
#include "powint.h"
#define GENAUIGKEIT 4
int calcscale(int value, scaledata scale)
{
    int64_t result;
    int64_t gradient;
    int64_t offset;
    gradient = scale.m_highist - scale.m_lowist;
    gradient = gradient * powint(10, GENAUIGKEIT);
    gradient = gradient / (scale.m_highref - scale.m_lowref);
    offset = scale.m_highist * gradient;
    offset = scale.m_highref - offset;

    result = offset + value * gradient;
    result = result / powint(10, GENAUIGKEIT);
    return (int)result;
}