#include "IO/scale.h"
#include "setup.h"
scale::scale(const struct scaledata *data)
    : m_data{data}
{
}

scale::~scale()
{
}

int scale::calcscale(int value)
{
    int64_t result;
    int64_t gradient;

    //Serial.println(m_data->m_lowref);
    /* Serial.println(m_data->m_lowist);
    Serial.println(m_data->m_highref);
    Serial.println(m_data->m_highref); */
    /*
    gradient = m_data->m_highist - m_data->m_lowist;
    gradient = gradient * powint(10, DIGETS);
    gradient = gradient / (m_data->m_highref - m_data->m_lowref);
    result = m_data->m_highist * gradient;
    result = m_data->m_highref - result;

    result = result + value * gradient;
    result = result / powint(10, DIGETS);*/
    //return (int)result;
    return value;
}

const struct scaledata defaultscaledata;