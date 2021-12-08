/**
 * @file Utility.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Utility Functions
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <FixedPointsCommon.h>

namespace Utility {
  SQ15x16 ToSQ15x16(String Value);
  String FormatSQ15x16(SQ15x16 Value, unsigned int Digits);
}