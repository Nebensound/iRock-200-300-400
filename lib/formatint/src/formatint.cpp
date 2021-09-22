/**
 * @file formatint.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#include "powint.h"

/**
 * @brief formats an int into a char (floting point)
 * 
 * @param value value to format
 * @param text pointer to char array. CAUTION: Make sure the array is long enought.
 * @param digets 
 */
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

/**
 * @brief print formated int to comald line
 * 
 * @param value value to format
 * @param digets 
 * @param linebreake 
 */
void printformatint(int value, byte digets, bool linebreake)
{
    char text[13];
    formatint(value, &text[0], digets);
    if (linebreake)
    {
        Serial.println(text);
    }
    else
    {
        Serial.print(text);
    }
}