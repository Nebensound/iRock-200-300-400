#include "powint.h"
#include "Arduino.h"

void formatint(int value, char *text, byte digets)
{
    int rest = abs(value);
    unsigned int intlength = 0;
    if (rest == 0)
    {
        intlength = 1;
    }
    else
        while (rest > 0) // how long is the int
        {
            intlength++;
            rest = rest / 10;
        }

    unsigned int charlength = intlength;
    while (!(charlength > digets))
    {
        charlength++; // add 1 to charlength if there will be a leading zero sign
    }
    if (value < 0)
        charlength++; // set charlength (ending 0) and add 1 is there will be a minus sign
    if (digets != 0)
        charlength++; // add 1 to charlength if there will be a dot sign used
    rest = value;
    {
        int j, i;
        for (j = 0; intlength - j < digets + 1; j = j - 1)
        {
        }
        for (i = 0; i < charlength; i++)
        {
            if (rest < 0) // add minus if nessesarry
            {
                text[i] = '-';
                rest = abs(rest);
            }
            else // add nubers
            {
                unsigned int newrest;
                unsigned int divider;
                divider = powint(10, intlength - j - 1);
                newrest = rest / divider;
                newrest = newrest % 10;
                if (intlength - j == digets)
                {
                    text[i] = '.';
                    i++;
                }
                text[i] = '0' + newrest;
                j++;
            }
        }
    }
    text[charlength] = '\0';
}