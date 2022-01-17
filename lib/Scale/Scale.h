/**
 * @file Scale.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Scaling of Analog Values
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once

namespace Scale
{
  /**
   * @brief method to scale values
   *
   * @tparam T
   * @param Value The Value to scale
   * @param Gain The Gain (Value + Offset) * Gain
   * @param Offset The Offset (Value + Offset) * Gain
   * @return float
   */
  template <typename T = float>
  float Scale(T Value, float Gain, float Offset)
  {
    float Result = ((float)Value + Offset) * Gain;
    return Result;
  };

  /**
   * @brief method to scale values back
   *
   * @tparam T
   * @param Value The Value to scale back
   * @param Gain The Gain (Value / Gain) - Offset
   * @param Offset The Offset (Value / Gain) - Offset
   * @return T
   */
  template <typename T = float>
  T ScaleBack(float Value, float Gain, float Offset)
  {
    if (Gain == 0.0)
      return (T)0;
    float Result = (Value / Gain) - Offset;
    return (T)Result;
  };
}