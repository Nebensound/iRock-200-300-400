/**
 * @file Scale.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Values
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <FixedPointsCommon.h>

namespace Scale {
  SQ15x16 ScaleLong(int Value, SQ15x16 Gain, SQ15x16 Offset);
  SQ15x16 Scale(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset);
  SQ15x16 ScaleBack(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset);
  int ScaleBackLong(SQ15x16 Value, SQ15x16 Gain, SQ15x16 Offset);
}