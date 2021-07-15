#include "IO.h"

IO::IO(const IOType iotype,
       const char *name,
       byte physicaltype,
       byte pin,
       const char unit[4],
       const int gain,
       scale *scale,
       analogvalue *analogvalue,
       calibration *cal)
    : m_gain{gain},
      m_name{name},
      m_pin{pin},
      m_unit{*unit},
      m_iotype{iotype},
      m_invert{NULL},
      m_scale{scale},
      m_physicaltype{physicaltype},
      m_analogvalue{analogvalue},
      m_cal{cal}
{
  m_digitalvalue = NULL;
  bool m_button = false;
}

IO::IO(const IOType iotype,
       const char *name,
       byte physicaltype,
       byte pin,
       bool button,
       bool invert,
       digitalvalue *digitalvalue)
    : m_gain{NULL},
      m_name{name},
      m_pin{pin},
      m_unit{NULL},
      m_iotype{iotype},
      m_invert{invert},
      m_physicaltype{physicaltype},
      m_button{button},
      m_digitalvalue{digitalvalue}
{
  m_scale = NULL;
  m_analogvalue = NULL;
  m_cal = NULL;
}

IO::~IO() {}

const char *IO::name()
{
  return m_name;
}

void IO::initpin()
{
  if (m_physicaltype == VREF_INT_EXTERN)
  {
    switch (m_pin)
    {
    case PB0:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
      break;
    case PB1:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
      break;
    default:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
      break;
    }
    Serial.println(F("External reference voltage set."));
  }
  else
  {
    pinMode(m_pin, m_physicaltype);
    Serial.print(m_name);
    Serial.print(F(" set pin "));
    Serial.print(m_pin);
    Serial.print(F(" to IO type "));
    Serial.print(m_physicaltype);
    Serial.print(F(". Value is "));
    switch (m_iotype)
    {
    case analogoutput:
      analogWrite(m_pin, m_analogvalue->getvalue());
      Serial.print(m_analogvalue->getvalue());
      break;
    case analoginput:
      m_analogvalue->setvalue(analogRead(m_pin));
      Serial.print(m_analogvalue->getvalue());
      break;
    case digitaloutput:
      digitalWrite(m_pin, m_digitalvalue->getvalue());
      Serial.print(m_digitalvalue->getvalue());
      break;
    case digitalinput:
      m_digitalvalue->setvalue(digitalRead(m_pin));
      Serial.print(m_digitalvalue->getvalue());
      break;

    default:
      break;
    }
    Serial.println(F("."));
  }
}

void IO::blink(unsigned int time)
{
  if (m_iotype == digitaloutput)
  {
    digitalWrite(m_pin, HIGH);
    auto task = new ExecWith2Parameters<uint32_t, uint32_t>(digitalWrite, m_pin, LOW);
    taskManager.scheduleOnce(time, task, TIME_MILLIS, true);
  }
}

void IO::update()
{
  unsigned int value;
  switch (m_iotype)
  {
  case analoginput:
    value = analogRead(m_pin) * powint(10, DIGETS);
    value = value * __LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION_12B);
    value = value / 1000;
    value = value / (powint(2, 12) - 1);
    m_analogvalue->setvalue(value);
    print();

    break;
  case digitalinput:
    if (digitalRead(m_pin) == HIGH)
    {
      m_digitalvalue->setvalue(true);
    }
    else
    {
      m_digitalvalue->setvalue(false);
    }

    break;

  default:
    break;
  }
}

byte IO::gettype(bool physical)
{
  if (physical)
  {
    return m_physicaltype;
  }
  else
  {
    return m_iotype;
  }
}

void IO::print(bool name, bool unit)
{
  if (name)
  {
    Serial.print(m_name);
    Serial.print(F(": "));
  }
  char format[] = "%01d.%04d";
  format[7] = (DIGETS + '0');
  switch (m_iotype)
  {
  case analoginput:
  case analogoutput:

    Serial.printf(format, readanalogvalue() / powint(10, DIGETS), readanalogvalue() % powint(10, DIGETS));
    Serial.println(m_unit);
    break;
  case digitalinput:
  case digitaloutput:
    if (m_digitalvalue->getvalue())
    {
      Serial.println(F("true"));
    }
    else
    {
      Serial.println(F("false"));
    }
    break;
  default:
    break;
  }
}

int IO::readanalogvalue(){
  m_cal->calibrate(m_analogvalue->getvalue());
}