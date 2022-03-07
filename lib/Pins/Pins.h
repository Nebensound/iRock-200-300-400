/**
 * @file Pins.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Pins Library defining all Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include "PinTable.h"

namespace Pins
{
  typedef PinTable_Id PinId;
  typedef PinTable_Type PinType;
  const PinId FirstPin = (PinId)0;
  const PinId LastPin = NoPin;

  void Init();
  void WriteDigital(PinId Pin, bool Value);
  void WriteAnalog(PinId Pin, float Value);
  void WriteAnalogRaw(PinId Pin, long Value);
  bool ReadDigital(PinId Pin);
  float ReadAnalog(PinId Pin);
  long ReadAnalogRaw(PinId Pin);
  const char *Name(PinId Id);
  const char *Description(PinId Id);
  const byte Number(PinId Id);
  PinType Type(PinId Id);
  const char *TypeName(PinId Id);
  inline PinId NextPin(PinId Pin)
  {
    if (Pin < NoPin)
    {
      return (PinId)(((int)Pin) + 1);
    }
    return NoPin;
  }
}