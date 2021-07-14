#include "IO/scale.h"
scale::scale(int lowist,
             int lowref,
             int highist,
             int highref)
    : m_lowist{lowist},
      m_lowref{lowref},
      m_highist{highist},
      m_highref{highref}
{
}

scale::scale()
    : m_lowist{0},
      m_lowref{0},
      m_highist{1},
      m_highref{1}
{
}

scale::~scale()
{
}

int scale::gradient()
{
    return (m_highist - m_lowist) / (m_highref - m_lowref);
}

int scale::offset()
{
    return m_lowist - gradient() * m_lowref;
}

int scale::calcscale(int value)
{
    return gradient() * value + offset();
}