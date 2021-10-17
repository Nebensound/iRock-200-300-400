/**
 * @file Scale.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Values
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once

namespace Scale {
  float ScaleLong(long Value, float Gain, float Offset);
  float Scale(float Value, float Gain, float Offset);
  float ScaleBack(float Value, float Gain, float Offset);
  long ScaleBackLong(float Value, float Gain, float Offset);
}