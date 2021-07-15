#include "IO/digitalvalue.h"
digitalvalue::digitalvalue(bool raw, bool input)
    : m_raw{raw},
      m_input{input}
{
}

digitalvalue::~digitalvalue()
{
}

bool digitalvalue::getvalue()
{
  return m_raw;
}

void digitalvalue::setvalue(bool raw)
{
  if (m_input)
  {
    m_last = m_raw;
    m_raw = raw;
  }
}