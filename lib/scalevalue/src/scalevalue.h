/**
 * @file scalevalue.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 24.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#include <Arduino.h>

/**
 * @brief strut that holds the data for a given scale
 * 
 */
struct scaledata
{
    const int m_lowref = 0;    // (x1) x value of the lower point given
    const int m_lowist = 0;    // (y1) y value of the lower point given
    const int m_highref = 1;   // (x2) x value of the upper point given
    const int m_highist = 1;   // (y2) y value of the upper point given
    const byte m_expander = 0; // 0 meas value stay as is, 1, values need to be dividet by 10 ...
};

int calcscale(int value, scaledata scale);
