#include "IO/analogvalue.h"
analogvalue::analogvalue(unsigned int raw, bool input)
    : m_raw{raw},
      m_input{input}
{
}

analogvalue::~analogvalue()
{
    if(m_input) reset(true, true);
}

void analogvalue::reset(bool min, bool max)
{
  if (min)
    {
        min = UINT_MAX;
    }
    if (max)
    {
        max = 0;
    }
}

unsigned int analogvalue::getvalue()
{
  return m_raw;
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
  }
}