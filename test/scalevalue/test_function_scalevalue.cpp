#include "scalevalue.h"
#include "unity.h"

// void setUp(void) {
// // set stuff up here
// }

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_scalevalue_0(void)
{
    scaledata scale = {0, 0, 0, 0};
    int value = -75;
    TEST_ASSERT_EQUAL(value, calcscale(value, scale));
}
void test_function_scalevalue_x_equal_value_smaller_0(void)
{
    scaledata scale = {4, -200, 4, 200};
    int value = -75;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_x_equal_value_0(void)
{
    scaledata scale = {4, -200, 4, 200};
    int value = 0;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_x_equal_value_bigger_0(void)
{
    scaledata scale = {4, -200, 4, 200};
    int value = 75;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_ok_value_smaller_0(void)
{
    scaledata scale = {5, -2000, 25, 2000};
    int value = -75;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_ok_value_0(void)
{
    scaledata scale = {5, -2000, 25, 2000};
    int value = 0;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_ok_value_bigger_0(void)
{
    scaledata scale = {5, -2000, 25, 2000};
    int value = 75;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_outoflimit_value_smaller_0(void)
{
    scaledata scale = {5, -2000, 25, 2000};
    int value = -20000000;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}
void test_function_scalevalue_outoflimit_value_bigger_0(void)
{
    scaledata scale = {5, -2000, 25, 2000};
    int value = 20000000;
    TEST_ASSERT_EQUAL(INT_MIN, calcscale(value, scale));
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_scalevalue_0);
    RUN_TEST(test_function_scalevalue_x_equal_value_smaller_0);
    RUN_TEST(test_function_scalevalue_x_equal_value_0);
    RUN_TEST(test_function_scalevalue_x_equal_value_bigger_0);
    RUN_TEST(test_function_scalevalue_ok_value_smaller_0);
    RUN_TEST(test_function_scalevalue_ok_value_0);
    RUN_TEST(test_function_scalevalue_ok_value_bigger_0);
    RUN_TEST(test_function_scalevalue_outoflimit_value_smaller_0);
    RUN_TEST(test_function_scalevalue_outoflimit_value_bigger_0);
    UNITY_END();
}

#ifdef ARDUINO

#include <Arduino.h>
void setup()
{
#ifdef LED1_EXISTS
    pinMode(LED1_PIN, LED1_TYPE);
#endif // LED1_EXISTS
    // NOTE!!! Wait for >2 secs
    // if board doesn't support software reset via Serial.DTR/RTS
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