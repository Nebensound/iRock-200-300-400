#include "limits.h"
#include "Arduino.h"
// Function used to produce the floats
int powint(int base, int exponent)
{
    int64_t val = base;

    for (byte i = 0; i <= exponent; i++)
    {
        if (i == 0)
            val = 1;
        else
            val = val * base;
    }

    return (int)val;
}