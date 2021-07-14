#include "IO/calibration.h"
#include "setup.h"

calibration::calibration(int offset,
                         unsigned int factor)
    : m_offset{offset},
      m_factor{factor}
{
}

calibration::calibration(int eeAddress)
    : m_eeAddress{eeAddress}
{
}

calibration::~calibration()
{
}

int calibration::calibrate(int value)
{
    return value * m_factor / powint(10, DIGETS) + m_offset;
}