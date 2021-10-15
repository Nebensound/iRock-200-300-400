/**
 * @file Scale.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Values
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once

namespace Scale {
  float Scale(long Value, float Gain, float Offset);
  long ScaleBack(float Value, float Gain, float Offset);
}