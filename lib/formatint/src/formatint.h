/**
 * @file formatint.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

#pragma once

#include <Arduino.h>
void formatint(int value, char *text);
void printformatint(int value, bool linebreak = true);