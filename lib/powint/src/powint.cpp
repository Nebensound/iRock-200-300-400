#include "limits.h"
#ifdef ARDUINO
#include "Arduino.h"
#else
#include "stdint.h"
#endif // ARDUINO

// Function used to produce the floats
int powint2(uint8_t exponent)
{
    int result = 1;
    if (exponent < 31)
    {
        result = result << exponent;
        return result;
    }
    else
        return -1;
}
int powint10(uint8_t exponent)
{
    switch (exponent)
    {
    case 0:
        return 1;
        break;
    case 1:
        return 10;
        break;
    case 2:
        return 100;
        break;
    case 3:
        return 1000;
        break;
    case 4:
        return 10000;
        break;
    case 5:
        return 100000;
        break;
    case 6:
        return 1000000;
        break;
    case 7:
        return 10000000;
        break;
    case 8:
        return 100000000;
        break;
    case 9:
        return 1000000000;
        break;
    default:
        return -1;
        break;
    }
}
int powint(uint8_t base, unsigned int exponent)
{
    int result;
    if (base == 2)
    {
        result = powint2(exponent);
        return result;
    }
    else if (base == 10)
    {
        result = powint10(exponent);
        return result;
    }
    else
        return -1;
}