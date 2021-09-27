/**
 * @file test_functions_Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "calvalue.h"
#include "unity.h"

void process()
{
    UNITY_BEGIN();
    UNITY_END();
}
#ifdef ARDUINO
#include <Arduino.h>
void setup()
{
#ifdef LED1_EXISTS
    pinMode(LED1_PIN, LED1_TYPE);
#endif // LED1_EXISTS
    delay(2000);
    process();
}
void loop()
{
#ifdef LED1_EXISTS
    digitalWrite(LED1_PIN, HIGH);
    delay(100);
    digitalWrite(LED1_PIN, LOW);
    delay(500);
#endif // LED1_EXISTS
}
#else
int main(int argc, char **argv)
{
    process();
    return 0;
}
#endif
