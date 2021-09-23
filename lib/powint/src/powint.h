/**
 * @file powint.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include <limits.h>

#ifdef ARDUINO
#include <Arduino.h>
#else
#include <stdint.h>
#endif // ARDUINO

int powint(uint8_t base, unsigned int exponent);
int powint2(uint8_t exponent);
int powint10(uint8_t exponent);