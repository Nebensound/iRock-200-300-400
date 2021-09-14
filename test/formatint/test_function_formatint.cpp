#include "formatint.h"
#include "unity.h"
#include "Arduino.h"

/* void setUp(void)
{
    
} */

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_formatint_negativ_bigger_negativ1_0digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_1digets(void)
{
    char number[13];
    int input = -6;
    char result[13] = "-0.6";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_2digets(void)
{
    char number[13];
    int input = -63;
    char result[13] = "-0.63";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_3digets(void)
{
    char number[13];
    int input = -637;
    char result[13] = "-0.637";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_4digets(void)
{
    char number[13];
    int input = -6379;
    char result[13] = "-0.6379";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_5digets(void)
{
    char number[13];
    int input = -63792;
    char result[13] = "-0.63792";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_bigger_negativ1_6digets(void)
{
    char number[13];
    int input = -637925;
    char result[13] = "-0.637925";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_0digets(void)
{
    char number[13];
    int input = -345;
    char result[13] = "-345";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_1digets(void)
{
    char number[13];
    int input = -3456;
    char result[13] = "-345.6";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_2digets(void)
{
    char number[13];
    int input = -34563;
    char result[13] = "-345.63";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_3digets(void)
{
    char number[13];
    int input = -345637;
    char result[13] = "-345.637";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_4digets(void)
{
    char number[13];
    int input = -3456379;
    char result[13] = "-345.6379";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_5digets(void)
{
    char number[13];
    int input = -34563792;
    char result[13] = "-345.63792";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_negativ_smaller_negativ1_6digets(void)
{
    char number[13];
    int input = -345637925;
    char result[13] = "-345.637925";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_0digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_1digets(void)
{
    char number[13];
    int input = 6;
    char result[13] = "0.6";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_2digets(void)
{
    char number[13];
    int input = 63;
    char result[13] = "0.63";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_3digets(void)
{
    char number[13];
    int input = 637;
    char result[13] = "0.637";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_4digets(void)
{
    char number[13];
    int input = 6379;
    char result[13] = "0.6379";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_5digets(void)
{
    char number[13];
    int input = 63792;
    char result[13] = "0.63792";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_smaller_1_6digets(void)
{
    char number[13];
    int input = 637925;
    char result[13] = "0.637925";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_0digets(void)
{
    char number[13];
    int input = 5;
    char result[13] = "5";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_1digets(void)
{
    char number[13];
    int input = 56;
    char result[13] = "5.6";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_2digets(void)
{
    char number[13];
    int input = 563;
    char result[13] = "5.63";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_3digets(void)
{
    char number[13];
    int input = 5637;
    char result[13] = "5.637";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_4digets(void)
{
    char number[13];
    int input = 56379;
    char result[13] = "5.6379";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_5digets(void)
{
    char number[13];
    int input = 563792;
    char result[13] = "5.63792";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_1_6digets(void)
{
    char number[13];
    int input = 5637925;
    char result[13] = "5.637925";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_0digets(void)
{
    char number[13];
    int input = 345;
    char result[13] = "345";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_1digets(void)
{
    char number[13];
    int input = 3456;
    char result[13] = "345.6";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_2digets(void)
{
    char number[13];
    int input = 34563;
    char result[13] = "345.63";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_3digets(void)
{
    char number[13];
    int input = 345637;
    char result[13] = "345.637";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_4digets(void)
{
    char number[13];
    int input = 3456379;
    char result[13] = "345.6379";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_5digets(void)
{
    char number[13];
    int input = 34563792;
    char result[13] = "345.63792";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_positiv_bigger_100_6digets(void)
{
    char number[13];
    int input = 345637925;
    char result[13] = "345.637925";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_0digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0";
    byte digets = 0;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_1digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.0";
    byte digets = 1;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_2digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.00";
    byte digets = 2;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_3digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.000";
    byte digets = 3;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_4digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.0000";
    byte digets = 4;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_5digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.00000";
    byte digets = 5;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}
void test_function_formatint_0_6digets(void)
{
    char number[13];
    int input = 0;
    char result[13] = "0.000000";
    byte digets = 6;
    formatint(input, number, digets);
    TEST_ASSERT_EQUAL_STRING(result, number);
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_0digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_0digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_0digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_0digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_0digets);
    RUN_TEST(test_function_formatint_0_0digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_1digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_1digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_1digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_1digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_1digets);
    RUN_TEST(test_function_formatint_0_1digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_2digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_2digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_2digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_2digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_2digets);
    RUN_TEST(test_function_formatint_0_2digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_3digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_3digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_3digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_3digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_3digets);
    RUN_TEST(test_function_formatint_0_3digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_4digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_4digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_4digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_4digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_4digets);
    RUN_TEST(test_function_formatint_0_4digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_5digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_5digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_5digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_5digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_5digets);
    RUN_TEST(test_function_formatint_0_5digets);

    RUN_TEST(test_function_formatint_negativ_bigger_negativ1_6digets);
    RUN_TEST(test_function_formatint_negativ_smaller_negativ1_6digets);
    RUN_TEST(test_function_formatint_positiv_smaller_1_6digets);
    RUN_TEST(test_function_formatint_positiv_bigger_1_6digets);
    RUN_TEST(test_function_formatint_positiv_bigger_100_6digets);
    RUN_TEST(test_function_formatint_0_6digets);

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