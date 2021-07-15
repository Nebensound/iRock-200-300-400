#include "IO/calibration.h"
#include "setup.h"
#include "EEPROM.h"

calibration::calibration(unsigned int eeAddress)
    : m_eeAddress{eeAddress}
{
}

calibration::~calibration()
{
}

void calibration::reset()
{
    int m_offset = 0;
    unsigned int m_factor = powint(10, DIGETS);
    EEPROM.put(m_eeAddress, m_offset);
    EEPROM.put(m_eeAddress + sizeof(m_offset), m_factor);
}

unsigned int calibration::calibrate(unsigned int value)
{
    int m_offset;
    unsigned int m_factor;
    EEPROM.get(m_eeAddress, m_offset);
    EEPROM.get(m_eeAddress + sizeof(m_offset), m_factor);
    value = value * m_factor;
    return value / powint(10, DIGETS) + m_offset;
}

void calibration::setcal(int offset, unsigned int factor)
{
    EEPROM.put(m_eeAddress, offset);
    EEPROM.put(m_eeAddress + sizeof(offset), factor);
}