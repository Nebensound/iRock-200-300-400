/**
 * @file test_functions_Mapping.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Test for the Mapping library
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <PersistentStorage.h>
#include <unity.h>

char name[] = "test";
float data = 7.3;

void test_function_write(void)
{
    Store::setup();
    Store::reset();
    Store::write(name, sizeof(data), (byte *)&data);
}

void test_function_read(void)
{
    Store::setup();
    Store::reset();
    data = 0;
    Store::read(name, sizeof(data), (byte *)&data);
}

void test_function_delete(void)
{
    Store::setup();
    Store::reset();
    Store::delete_file(name);
}

void test_function_overflow(void)
{
    Store::setup();
    Store::reset();
    unsigned int count = EEPROM.length() / (sizeof(PersistentStorage) + sizeof(data)) + 1;
    for (size_t i = 0; i < count; i++)
    {
        Store::write(name, sizeof(data), (byte *)&data);
    }
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_read);
    RUN_TEST(test_function_write);
    RUN_TEST(test_function_delete);
    RUN_TEST(test_function_overflow);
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
