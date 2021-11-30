/**
 * @file Scale.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Value
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Scale.h"

SQ15x16 Scale::ScaleLong(int Value, SQ15x16 Gain, SQ15x16 Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  SQ15x16 Result = (((SQ15x16)Value) + Offset) * Gain;
  return Result;
};

SQ15x16 Scale::Scale(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  SQ15x16 Result = (Value + Offset) * Gain;
  return Result;
};

SQ15x16 Scale::ScaleBack(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  SQ15x16 Result = (Value / Gain) - Offset;
  return Result;
};

int Scale::ScaleBackLong(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value.getInteger();
  }
  int Result = (int)((Value / Gain) - Offset);
  return Result;
};
