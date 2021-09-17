#include "calvalue.h"
#include "unity.h"

void test_function_calget_digets_0_id_0(void)
{
    caldata result;
    result.offset = 0;
    result.factor = 0;
    signalID id = 0;
    byte digets = 0;
    TEST_ASSERT(result == cal::get(id, digets));
}
void test_function_calget_digets_1_id_0(void)
{
    caldata result;
    result.offset = 0;
    result.factor = 0;
    signalID id = 0;
    byte digets = 1;
    TEST_ASSERT(result == cal::get(id, digets));
}
void test_function_calget_digets_27_id_0(void)
{
    caldata result;
    result.offset = 0;
    result.factor = 0;
    signalID id = 0;
    byte digets = 27;
    TEST_ASSERT(result == cal::get(id, digets));
}
void test_function_calget_digets_255_id_0(void)
{
    caldata result;
    result.offset = 0;
    result.factor = 0;
    signalID id = 0;
    byte digets = 255;
    TEST_ASSERT(result == cal::get(id, digets));
}

//cal::value
void test_function_calvalue_digets_0_value_0_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 0;
    byte digets = 0;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_1_value_0_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 0;
    byte digets = 1;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_27_value_0_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 0;
    byte digets = 27;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_255_value_0_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 0;
    byte digets = 255;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_0_value_1_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 1;
    byte digets = 0;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_1_value_1_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 1;
    byte digets = 1;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_27_value_1_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 1;
    byte digets = 27;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_255_value_1_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 1;
    byte digets = 255;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_0_value_27_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 27;
    byte digets = 0;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_1_value_27_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 27;
    byte digets = 1;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_27_value_27_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 27;
    byte digets = 27;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_255_value_27_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 27;
    byte digets = 255;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_0_value_4294967295_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 4294967295;
    byte digets = 0;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_1_value_4294967295_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 4294967295;
    byte digets = 1;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_27_value_4294967295_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 4294967295;
    byte digets = 27;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}
void test_function_calvalue_digets_255_value_4294967295_id_NULL(void)
{
    unsigned int result = 0;
    signalID id = NULL;
    unsigned int value = 4294967295;
    byte digets = 255;
    TEST_ASSERT_EQUAL_UINT(result, value(id, value, digets););
}


void process()
{
    UNITY_BEGIN();
    //RUN_TEST(test_function_calget...);
    //RUN_TEST(test_function_calvalue...);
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