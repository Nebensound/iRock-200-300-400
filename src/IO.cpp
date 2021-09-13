#include "IO.h"
#include "formatint.h"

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

void IO::initpin(bool print)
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
    PRINTLN("External reference voltage set.", print)
  }
  else
  {
    pinMode(m_data->m_pin, m_data->m_physicaltype);
    PRINT(m_data->m_name, print, false);
    PRINT(" set pin ", print);
    PRINT(m_data->m_pin, print, false);
    PRINT(" to IO type ", print);
    PRINT(m_data->m_physicaltype, print, false);
    PRINT(". Value is ", print);
    switch (m_data->m_iotype)
    {
    case analogoutput:
      analogWrite(m_data->m_pin, m_analogvalue->getvalue());
      PRINT(m_analogvalue->getvalue(), print, false);
      break;
    case analoginput:
      m_analogvalue->setvalue(analogRead(m_data->m_pin));
      m_analogvalue->reset();
      PRINT(m_analogvalue->getvalue(), print, false);
      break;
    case digitaloutput:
      digitalWrite(m_data->m_pin, m_digitalvalue->getvalue());
      PRINT(m_digitalvalue->getvalue(), print, false);
      break;
    case digitalinput:
      m_digitalvalue->setvalue(digitalRead(m_data->m_pin));
      PRINT(m_digitalvalue->getvalue(),print,false);
      break;

    default:
      break;
    }
    PRINTLN(".", print);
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
    uint64_t avalue;
    avalue = raw * vref * DIGETS_F;
    avalue = avalue / 4095;
    if (m_data->m_gain < 0)
    {
      avalue = avalue * abs(m_data->m_gain);
    }
    else
    {
      avalue = avalue / m_data->m_gain;
    }
    avalue = avalue / 1000;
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
  switch (m_data->m_iotype)
  {
  case analoginput:
  case analogoutput:
    char number[13];
    formatint(getanalogvalue(VAL), number, DIGETS);
    Serial.print(number);
    PRINT(" (");
    formatint(getanalogvalue(MIN), number, DIGETS);
    Serial.print(number);
    PRINT(", ");
    formatint(getanalogvalue(MEAN), number, DIGETS);
    Serial.print(number);
    PRINT(", ");
    formatint(getanalogvalue(MAX), number, DIGETS);
    Serial.print(number);
    PRINT(")");
    break;
  case digitalinput:
  case digitaloutput:
    if (getdigitalvalue())
    {
      PRINT("true");
    }
    else
    {
      PRINT("false");
    }
    break;
  default:
    break;
  }
  PRINTLN("");
}

int IO::getanalogvalue(byte type)
{
  int64_t result;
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