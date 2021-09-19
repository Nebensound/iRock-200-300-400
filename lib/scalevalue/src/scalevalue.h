#ifndef SCALEVALUE_H
#define SCALEVALUE_H

#include <Arduino.h>

struct scaledata
{
    const int m_lowref = 0;  // (x1) x value of the lower point given
    const int m_lowist = 0;  // (y1) y value of the lower point given
    const int m_highref = 1; // (x2) x value of the upper point given
    const int m_highist = 1; // (y2) y value of the upper point given
    const byte m_digets;     // the persition the struct is delivered
};

int calcscale(int value, scaledata scale);

#endif // SCALEVALUE_H