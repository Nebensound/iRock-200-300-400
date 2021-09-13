#include "powint.h"
#include "unity.h"

// void setUp(void) {
// // set stuff up here
// }

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_pow_int_max(void)
{
    TEST_ASSERT_EQUAL(2147483647, powint(2147483647, 1));
}

void test_function_pow_int_standart(void)
{
    TEST_ASSERT_EQUAL(4096, powint(2, 12));
}

void test_function_pow_int_standart_negativ(void)
{
    TEST_ASSERT_EQUAL(0, powint(-2, -12));
}

void test_function_pow_int_overmax(void)
{
    TEST_IGNORE_MESSAGE ("Error handeling not yet implemented!");
    TEST_ASSERT_EQUAL(4611686014132420000, powint(2147483647, 2));
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_pow_int_overmax);
    RUN_TEST(test_function_pow_int_standart);
    RUN_TEST(test_function_pow_int_standart_negativ);
    RUN_TEST(test_function_pow_int_max);
    UNITY_END();
}

#ifdef ARDUINO

#include <Arduino.h>
void setup()
{
#if LED1_EXISTS == true
    pinMode(LED1_PIN, LED1_TYPE);
#endif // LED1_EXISTS
    // NOTE!!! Wait for >2 secs
    // if board doesn't support software reset via Serial.DTR/RTS
    delay(2000);

    process();
}

void loop()
{
#if LED1_EXISTS == true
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