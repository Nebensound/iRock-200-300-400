/**
 * @file Scale.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Value
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Scale.h"

float Scale::ScaleLong(long Value, float Gain, float Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  float Result = (((float)Value) + Offset) * Gain;
  return Result;
};

float Scale::Scale(float Value, float Gain, float Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  float Result = (Value + Offset) * Gain;
  return Result;
};

float Scale::ScaleBack(float Value, float Gain, float Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  float Result = (Value / Gain) - Offset;
  return Result;
};

long Scale::ScaleBackLong(float Value, float Gain, float Offset) {
  if ((Gain == 0.0) && (Offset == 0.0)) {
    return Value;
  }
  long Result = (long)((Value / Gain) - Offset);
  return Result;
};
