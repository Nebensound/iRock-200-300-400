/**
 * @file formatint.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include <Arduino.h>
void formatint(int value, char *text, byte digets);
void printformatint(int value, byte digets, bool linebreake);