/**
 * @file Pins.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Pins.h>
#include <Scaler.h>
#include <stm32yyxx_ll_adc.h>
#include <Wire.h>
using namespace Pins;

static float readVref()
{
  unsigned int REFINT = analogRead(AVREF);
  float vcal = (float)VREFINT_CAL_VREF / 1000;
  float CAL = (uint32_t)*VREFINT_CAL_ADDR;
  unsigned int MAX = 4095;
  float vrefint = vcal * CAL / MAX;
  float vrefext = vrefint * MAX / REFINT;
  return vrefext;
}

static float readVoltage(uint32_t pin)
{
  unsigned int REFINT = analogRead(AVREF);
  unsigned int MEAS = analogRead(pin);
  unsigned int MAX = 4095;
  float vmeas = readVref() * MEAS / MAX;
  return vmeas;
}

/**
 * @brief reads the Temperature from the internal sensores
 *
 * @param address
 * @return int32_t
 */
static int32_t readI2CTemp(uint32_t address)
{
  bool first = true;
  int32_t result;
  Wire.requestFrom((int)address, (int)2, (int)true);
  while (Wire.available())
  {
    byte n = Wire.read();
    if (first)
    {
      bool positive = bitRead(n, 7);
      bitWrite(n, 7, 0);
      result = (n << 1);
      result = (positive) ? -result : result;
      first = false;
    }
    else
    {
      bitWrite(result, 0, bitRead(n, 7));
    }
  }
  return result;
}

/**
 * @brief Configure a Pin
 *
 * @param Pin The pin to configure
 */
static void ConfigurePin(PinId Pin)
{
  if (Pin >= NoPin)
  {
    return;
  }
  switch (PinTable[Pin].Type)
  {
  case I2CTempPin:
    Wire.beginTransmission(PinTable[Pin].PinNo); // start transmission via i2c to the devise
    Wire.write(0b00);                            // set read register to temperature register (1 config, 2 hysteresis, 3 overtemperature shutdown)
    Wire.endTransmission(true);                  // end transmission
    return;
  case DigitalInputPin:
    pinMode(PinTable[Pin].PinNo, INPUT);
    return;
  case DigitalInputPullUpPin:
    pinMode(PinTable[Pin].PinNo, INPUT_PULLUP);
    return;
  case DigitalInputPullDownPin:
    pinMode(PinTable[Pin].PinNo, INPUT_PULLDOWN);
    return;
  case DigitalOutputPin:
    pinMode(PinTable[Pin].PinNo, OUTPUT);
    return;
  case DigitalOutputOpenDrainPin:
    pinMode(PinTable[Pin].PinNo, OUTPUT_OPEN_DRAIN);
    return;
  case AnalogInputPin:
    pinMode(PinTable[Pin].PinNo, INPUT_ANALOG);
    return;
  case AnalogOutputPin:
    return;
  case VrefIntExternPin:
    switch (PinTable[Pin].PinNo)
    {
    case PB0:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
      return;
    case PB1:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
      return;
    default:
      HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
      return;
    }
  case NotAPin:
  default:
    return;
  }
}

/**
 * @brief Initialise the Pins Module
 *
 * @details During the initialisation also the Pins will be configured
 *
 */
void Pins::Init(void)
{
  Wire.begin();
  analogReadResolution(12);
  for (unsigned int n = 0; n < NoPin; n++)
  {
    ConfigurePin((PinId)n);
  }
}

/**
 * @brief Write a Digital Output
 *
 * @param Pin     Id of the Pin to write
 * @param Value   The Value to write to the Pin
 */
void Pins::WriteDigital(PinId Pin, bool Value)
{
  if (Pin >= NoPin)
  {
    return;
  }
  if (PinTable[Pin].Inverted)
  {
    Value = !Value;
  }
  switch (PinTable[Pin].Type)
  {
  case DigitalOutputPin:
  case DigitalOutputOpenDrainPin:
    digitalWrite(PinTable[Pin].PinNo, Value);
    return;
  default:
    return;
  }
}

/**
 * @brief Write an Analog Output without scaling
 *
 * @param Pin     Id of the Pin to write
 * @param Value   The Value to write to the Pin
 */
void Pins::WriteAnalogRaw(PinId Pin, long Value)
{
  if (Pin >= NoPin)
  {
    return;
  }
  switch (PinTable[Pin].Type)
  {
  case AnalogOutputPin:
    analogWrite(PinTable[Pin].PinNo, Value);
    return;
  }
}

/**
 * @brief Write an Analog Output with scaling
 *
 * @param Pin     Id of the Pin to write
 * @param Value   The Value to write to the Pin
 */
void Pins::WriteAnalog(PinId Pin, float Value)
{
  if (Pin >= NoPin)
  {
    return;
  }
  switch (PinTable[Pin].Type)
  {
  case AnalogOutputPin:
    uint32_t RawValue = Scale::ScaleBack<uint32_t>(Value, PinTable[Pin].Gain, PinTable[Pin].Offset);
    analogWrite(PinTable[Pin].PinNo, RawValue);
    return;
  }
}

/**
 * @brief Read a Digital Output
 *
 * @param Pin     Id of the Pin to write
 * @param Value   The Value to write to the Pin
 */
bool Pins::ReadDigital(PinId Pin)
{
  if (Pin >= NoPin)
  {
    return false;
  }
  switch (PinTable[Pin].Type)
  {
  case DigitalInputPin:
  case DigitalInputPullUpPin:
  case DigitalInputPullDownPin:
    if (digitalRead(PinTable[Pin].PinNo) == HIGH)
    {
      if (PinTable[Pin].Inverted)
      {
        return false;
      }
      else
      {
        return true;
      }
    }
    else
    {
      if (PinTable[Pin].Inverted)
      {
        return true;
      }
      else
      {
        return false;
      }
    }
  default:
    return false;
  }
}

/**
 * @brief Read an Analog Input with scaling
 *
 * @param Pin     Id of the Pin to read
 * @param Value   The Value to read from the Pin or
 *                NAN in case of a problem
 */
float Pins::ReadAnalog(PinId Pin)
{
  if (Pin >= NoPin)
  {
    return NAN;
  }
  switch (PinTable[Pin].Type)
  {
  case AnalogInputPin:
  {
    float RawValue = readVoltage(PinTable[Pin].PinNo);
    return Scale::Scale(RawValue, PinTable[Pin].Gain, PinTable[Pin].Offset);
  }
  case I2CTempPin:
  {
    int RawValue = readI2CTemp(PinTable[Pin].PinNo);
    return Scale::Scale(RawValue, PinTable[Pin].Gain, PinTable[Pin].Offset);
  }
  }
  return NAN;
}

/**
 * @brief Read an Analog Output without scaling
 *
 * @param Pin     Id of the Pin to read
 * @param Value   The Value to read from the Pin or
 *                the value 0 in case of a problem
 */
long Pins::ReadAnalogRaw(PinId Pin)
{
  if (Pin >= NoPin)
  {
    return 0;
  }
  switch (PinTable[Pin].Type)
  {
  case AnalogInputPin:
    return readVoltage(PinTable[Pin].PinNo);
  case I2CTempPin:
    return readI2CTemp(PinTable[Pin].PinNo);
  default:
    return false;
  }
  return 0;
}

/**
 * @brief Get the name of a Pin
 *
 * @param Id            The Pin to get the name
 * @return const char*  A pointer to the name of the Pin, or the text "NoPin"
 *                      in Case of a problem.
 */
const char *Pins::Name(PinId Id)
{
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Name;
  else
    return "NoPin";
}

/**
 * @brief Get a description of the Pin
 *
 * @param Id            The Pin to get the description
 * @return const char*  A pointer to the description of the Pin, or the text "Not a Pin"
 *                      in Case of a problem.
 */
const char *Pins::Description(PinId Id)
{
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Description;
  else
    return "Not a Pin";
}

/**
 * @brief Get the PinNumber of a Pin
 *
 * @param Id    The Pin to get the PinNumber for
 * @return int  The PinNumber of the Pin
 */
const byte Pins::Number(PinId Id)
{
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].PinNo;
  else
    return 255;
}

/**
 * @brief Get the PinType of a Pin
 *
 * @param Id        The Pin to get the PinType for
 * @return PinType  The PinType of the Pin
 */
PinType Pins::Type(PinId Id)
{
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Type;
  else
    return NotAPin;
}

/**
 * @brief Get the PinType of a Pin as text
 *
 * @param Id            The Pin to get the PinType as text for
 * @return const char*  The PinType of the Pin as a text
 */
const char *Pins::TypeName(PinId Id)
{
  if ((Id >= 0) && (Id < NoPin))
    switch (PinTable[Id].Type)
    {
    case AnalogInputPin:
      return "AnalogInputPin";
    case AnalogOutputPin:
      return "AnalogOutputPin";
    case DigitalInputPin:
      return "DigitalInputPin";
    case DigitalInputPullUpPin:
      return "DigitalInputPullUpPin";
    case DigitalInputPullDownPin:
      return "DigitalInputPullDownPin";
    case DigitalOutputPin:
      return "DigitalOutputPin";
    case VrefIntExternPin:
      return "VrefIntExternPin";
    case I2CTempPin:
      return "I2CTempPin";
    default:
      return "NotAPin";
    }
  else
    return "NotAPin";
}
