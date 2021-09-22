/**
 * @file calvalue.h
 * @author Svenja Wagner (svenja@arvernus.info)
 * @brief 
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include <Arduino.h>

struct Caldata
{
    unsigned int offset; // offset of the value
    int factor;          // factor to calibrate with
};

class Cal
{
private:
    static byte digets;

public:
    Cal();
    ~Cal();
    int value(Caldata data, unsigned int value);
};

extern Cal cal;