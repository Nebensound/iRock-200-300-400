#include "general.h"
#include <limits.h>
void Value::reset(bool min, bool max)
{
    if (min)
    {
        min = UINT_MAX;
    }
    if (max)
    {
        max = 0;
    }
};