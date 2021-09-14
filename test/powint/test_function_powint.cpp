#include "powint.h"
#include "unity.h"

// void setUp(void) {
// // set stuff up here
// }

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_powint_base_not_2_or_10(void)
{
    unsigned int base = 3;
    unsigned int exponent = 8;
    TEST_ASSERT_EQUAL(-1, powint(base, exponent));
}
void test_function_powint_base_2_exponent_bigger_30(void)
{
    unsigned int base = 2;
    unsigned int exponent = 32;
    TEST_ASSERT_EQUAL(-1, powint(base, exponent));
}
void test_function_powint2_base_2_exponent_bigger_30(void)
{
    unsigned int base = 2;
    unsigned int exponent = 32;
    TEST_ASSERT_EQUAL(-1, powint2(exponent));
}
void test_function_powint_base_2_ok(void)
{
    unsigned int base = 2;
    unsigned int exponent = 12;
    TEST_ASSERT_EQUAL(4096, powint(base, exponent));
}
void test_function_powint2_base_2_ok(void)
{
    unsigned int base = 2;
    unsigned int exponent = 12;
    TEST_ASSERT_EQUAL(4096, powint2(exponent));
}
void test_function_powint_base_10_ok(void)
{
    unsigned int base = 10;
    unsigned int exponent = 8;
    TEST_ASSERT_EQUAL(100000000, powint(base, exponent));
}
void test_function_powint10_base_10_ok(void)
{
    unsigned int base = 10;
    unsigned int exponent = 8;
    TEST_ASSERT_EQUAL(100000000, powint10(exponent));
}
void test_function_powint_base_10_exponent_bigger_9(void)
{
    unsigned int base = 10;
    unsigned int exponent = 12;
    TEST_ASSERT_EQUAL(-1, powint(base, exponent));
}
void test_function_powint10_base_10_exponent_bigger_9(void)
{
    unsigned int base = 10;
    unsigned int exponent = 12;
    TEST_ASSERT_EQUAL(-1, powint10(exponent));
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_powint_base_not_2_or_10);
    RUN_TEST(test_function_powint_base_2_exponent_bigger_30);
    RUN_TEST(test_function_powint2_base_2_exponent_bigger_30);
    RUN_TEST(test_function_powint_base_2_ok);
    RUN_TEST(test_function_powint2_base_2_ok);
    RUN_TEST(test_function_powint_base_10_ok);
    RUN_TEST(test_function_powint10_base_10_ok);
    RUN_TEST(test_function_powint_base_10_exponent_bigger_9);
    RUN_TEST(test_function_powint10_base_10_exponent_bigger_9);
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

#endif // ARDUINO