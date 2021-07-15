#include "IO/calibration.h"
#include "setup.h"
#include "EEPROM.h"

calibration::calibration(int offset,
                         unsigned int factor)
    : m_offset{offset},
      m_factor{factor}
{
}

calibration::calibration(unsigned int eeAddress)
    : m_eeAddress{eeAddress}
{
}

calibration::~calibration()
{
}

void calibration::loadcal()
{
    EEPROM.get(m_eeAddress, m_offset);
    EEPROM.get(m_eeAddress + sizeof(m_offset), m_factor);
}
void calibration::reset()
{
    m_offset = 0;
    m_factor = powint(10, DIGETS);
}

int calibration::calibrate(unsigned int value)
{
    value = value * m_factor;
    return value / powint(10, DIGETS) + m_offset;
}

void calibration::setcal(int offset, unsigned int factor)
{
    EEPROM.put(m_eeAddress, m_offset);
    EEPROM.put(m_eeAddress + sizeof(m_offset), m_factor);
    loadcal();
}

int calibration::setaddress(unsigned int eeAddress)
{
    m_eeAddress = eeAddress;
    setcal(m_offset, m_factor);
    return m_eeAddress + sizeof(m_offset) + sizeof(m_factor);
}