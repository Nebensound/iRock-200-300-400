#include "Arduino.h"
#include "IO/analogvalue.h"
analogvalue::analogvalue(unsigned int raw, bool input)
    : m_raw{raw},
      m_input{input}
{
}

analogvalue::~analogvalue()
{
  if (m_input)
    reset(true, true);
}

void analogvalue::reset(bool min, bool max, bool mean)
{
  if (min)
  {
    m_min = UINT_MAX;
  }

  if (max)
  {
    m_max = 0;
  }

  if (mean)
  {
    m_mean = m_raw;
  }
}

unsigned int analogvalue::getvalue(Datatype type)
{
  switch (type)
  {
  case VAL:
    return m_raw;
    break;
  case MIN:
    return m_min;
    break;
  case MAX:
    return m_max;
    break;
  case MEAN:
    return m_mean;
    break;

  default:
    break;
  }
}

void analogvalue::setvalue(unsigned int raw)
{
  if (m_input)
  {
    m_raw = raw;
    if (raw < m_min)
    {
      m_min = raw;
    }
    if (raw > m_max)
    {
      m_max = raw;
    }
    int factor = 10;
    uint64_t mean;
    mean = m_mean * factor;
    mean = mean + raw;
    factor++;
    mean = mean / factor;
    m_mean = (unsigned int) mean;
  }
}