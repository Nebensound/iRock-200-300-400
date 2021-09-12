#include "IO.h"

IO::IO(const struct IOdata *data,
       analogvalue *analogvalue,
       calibration *cal)
    : m_data{data},
      m_analogvalue{analogvalue},
      m_cal{cal},
      m_digitalvalue{NULL},
      m_button{false}
{
}

IO::IO(const struct IOdata *data,
       digitalvalue *digitalvalue,
       bool button)
    : m_data{data},
      m_analogvalue{NULL},
      m_cal{NULL},
      m_digitalvalue{digitalvalue},
      m_button{button}
{
}

IO::~IO() {}

const char *IO::name()
{
  return m_data->m_name;
}

void IO::initpin()
{
  if (m_data->m_physicaltype == VREF_INT_EXTERN)
  {
    switch (m_data->m_pin)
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
    pinMode(m_data->m_pin, m_data->m_physicaltype);
    Serial.print(m_data->m_name);
    Serial.print(F(" set pin "));
    Serial.print(m_data->m_pin);
    Serial.print(F(" to IO type "));
    Serial.print(m_data->m_physicaltype);
    Serial.print(F(". Value is "));
    switch (m_data->m_iotype)
    {
    case analogoutput:
      analogWrite(m_data->m_pin, m_analogvalue->getvalue());
      Serial.print(m_analogvalue->getvalue());
      break;
    case analoginput:
      m_analogvalue->setvalue(analogRead(m_data->m_pin));
      m_analogvalue->reset();
      Serial.print(m_analogvalue->getvalue());
      break;
    case digitaloutput:
      digitalWrite(m_data->m_pin, m_digitalvalue->getvalue());
      Serial.print(m_digitalvalue->getvalue());
      break;
    case digitalinput:
      m_digitalvalue->setvalue(digitalRead(m_data->m_pin));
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
  if (m_data->m_iotype == digitaloutput)
  {
    digitalWrite(m_data->m_pin, HIGH);
    auto task = new ExecWith2Parameters<uint32_t, uint32_t>(digitalWrite, m_data->m_pin, LOW);
    taskManager.scheduleOnce(time, task, TIME_MILLIS, true);
  }
}

void IO::update()
{
  switch (m_data->m_iotype)
  {
  case analoginput:
    unsigned int raw;
    raw = analogRead(m_data->m_pin);
    unsigned int vref;
    vref = analogRead(AVREF);
    vref = __LL_ADC_CALC_VREFANALOG_VOLTAGE(vref, LL_ADC_RESOLUTION_12B);
    unsigned long avalue;
    avalue = vref * DIGETS_F * DIGETS_F;
    avalue = avalue / (powint(2, 12) - 1);
    avalue = avalue * raw;
    if (m_data->m_gain < 0)
    {
      avalue = avalue * abs(m_data->m_gain);
    }
    else
    {
      avalue = avalue / m_data->m_gain;
    }
    avalue = avalue / 1000 / DIGETS_F;
    m_analogvalue->setvalue((unsigned int)avalue);

    break;
  case digitalinput:

    bool dvalue;
    if (digitalRead(m_data->m_pin) == HIGH)
    {
      dvalue = true;
    }
    else
    {
      dvalue = false;
    }
    if (m_data->m_invert)
    {
      m_digitalvalue->setvalue(!dvalue);
    }
    else
    {
      m_digitalvalue->setvalue(dvalue);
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
    return m_data->m_physicaltype;
  }
  else
  {
    return m_data->m_iotype;
  }
}

void IO::print(bool name, bool unit)
{
  if (name)
  {
    Serial.print(m_data->m_name);
    Serial.print(F(": "));
  }
  char format[]{"%01d"};
  switch (m_data->m_iotype)
  {
  case analoginput:
  case analogoutput:

    Serial.printf(format, getanalogvalue(VAL) / powint(10, DIGETS));
    Serial.print(F("."));
    format[2] = (DIGETS + '0');
    Serial.printf(format, getanalogvalue(VAL) % powint(10, DIGETS));
    Serial.print(m_data->m_unit);
    Serial.print(" (");
    format[2] = ('1');
    Serial.printf(format, getanalogvalue(MIN) / powint(10, DIGETS));
    Serial.print(F("."));
    format[2] = (DIGETS + '0');
    Serial.printf(format, getanalogvalue(MIN) % powint(10, DIGETS));
    Serial.print(m_data->m_unit);
    Serial.print(", ");
    format[2] = ('1');
    Serial.printf(format, getanalogvalue(MEAN) / powint(10, DIGETS));
    Serial.print(F("."));
    format[2] = (DIGETS + '0');
    Serial.printf(format, getanalogvalue(MEAN) % powint(10, DIGETS));
    Serial.print(m_data->m_unit);
    Serial.print(", ");
    format[2] = ('1');
    Serial.printf(format, getanalogvalue(MAX) / powint(10, DIGETS));
    Serial.print(F("."));
    format[2] = (DIGETS + '0');
    Serial.printf(format, getanalogvalue(MAX) % powint(10, DIGETS));
    Serial.print(m_data->m_unit);
    Serial.println(")");
    break;
  case digitalinput:
  case digitaloutput:
    if (getdigitalvalue())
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

int IO::getanalogvalue(byte type)
{
  long result;
  switch (type)
  {
  case RAW:
    break;
  case CAL:
    break;
  case SCA:
    break;
  case VAL:
    result = m_cal->calibrate(m_analogvalue->getvalue());
    result = m_scale->calcscale(result);
    return result;
    break;
  case MIN:
  return m_analogvalue->getvalue(MIN);
    break;
  case MAX:
  return m_analogvalue->getvalue(MAX);
    break;
  case MEAN:
  return m_analogvalue->getvalue(MEAN);
    break;

  default:
    break;
  }
}

bool IO::getdigitalvalue()
{
  return true;
}