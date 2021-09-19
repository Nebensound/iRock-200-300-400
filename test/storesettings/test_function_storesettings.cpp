#include "storesettings.h"
#include "unity.h"
#include "Arduino.h"
#include "EEPROM.h"
#include "powint.h"

struct settingdata1
{
    const unsigned int version = CAL_VERSION; // version of the stored Data
    struct caldata calsettings[13];           // stores the calibrition data
};

/* void setUp(void)
{
    
} */

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_storesettings_reset(void)
{
    SETTINGSDATA(CAL_VERSION)
    expected = {1, // Version
                {
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
                }};
    setting::reset();
    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);
    TEST_ASSERT_EQUAL_MEMORY(&expected, &result, sizeof(expected));
}

void test_function_storesettings_get_caldata_ok(void)
{
    byte digets = CAL_DIGETS + 1;
    caldata given;
    given.factor = -39746;
    given.offset = 120;
    SETTINGSDATA(CAL_VERSION)
    input = {1, // Version
             {
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
             }};
    input.calsettings[Setting_CAL_MP_C1] = given;
    EEPROM.put(0, input);

    int digetdifference = digets - CAL_DIGETS;
    caldata expected;
    if (digetdifference < 0)
    {
        expected.factor = given.factor / powint10(abs(digetdifference));
        expected.offset = given.offset / powint10(abs(digetdifference));
    }
    else
    {
        expected.factor = given.factor * powint10(digetdifference);
        expected.offset = given.offset * powint10(digetdifference);
    }

    caldata result = setting::get(Setting_CAL_MP_C1, digets);

    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_get_caldata_factor_to_big(void)
{
    byte digets = CAL_DIGETS + 1;
    caldata given;
    given.factor = INT_MAX - 12;
    given.offset = 120;
    SETTINGSDATA(CAL_VERSION)
    input = {1, // Version
             {
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
             }};
    input.calsettings[Setting_CAL_MP_C2] = given;
    EEPROM.put(0, input);

    int digetdifference = digets - CAL_DIGETS;
    caldata expected;
    if (digetdifference < 0)
    {
        expected.factor = given.factor / powint10(abs(digetdifference));
        expected.offset = given.offset / powint10(abs(digetdifference));
    }
    else
    {
        expected.factor = given.factor * powint10(digetdifference);
        expected.offset = given.offset * powint10(digetdifference);
    }
    expected.factor = INT_MAX;

    caldata result = setting::get(Setting_CAL_MP_C2, digets);

    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_get_caldata_factor_to_small(void)
{
    byte digets = CAL_DIGETS + 1;
    caldata given;
    given.factor = INT_MIN + 12;
    given.offset = 120;
    SETTINGSDATA(CAL_VERSION)
    input = {1, // Version
             {
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
             }};
    input.calsettings[Setting_CAL_MP_C3] = given;
    EEPROM.put(0, input);

    int digetdifference = digets - CAL_DIGETS;
    caldata expected;
    if (digetdifference < 0)
    {
        expected.factor = given.factor / powint10(abs(digetdifference));
        expected.offset = given.offset / powint10(abs(digetdifference));
    }
    else
    {
        expected.factor = given.factor * powint10(digetdifference);
        expected.offset = given.offset * powint10(digetdifference);
    }
    expected.factor = INT_MIN;

    caldata result = setting::get(Setting_CAL_MP_C3, digets);

    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_get_caldata_offset_to_big(void)
{
    byte digets = CAL_DIGETS + 1;
    caldata given;
    given.factor = 120;
    given.offset = UINT_MAX - 2;
    SETTINGSDATA(CAL_VERSION)
    input = {1, // Version
             {
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                 {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
             }};
    input.calsettings[Setting_CAL_MP_C4] = given;
    EEPROM.put(0, input);

    int digetdifference = digets - CAL_DIGETS;
    caldata expected;
    if (digetdifference < 0)
    {
        expected.factor = given.factor / powint10(abs(digetdifference));
        expected.offset = given.offset / powint10(abs(digetdifference));
    }
    else
    {
        expected.factor = given.factor * powint10(digetdifference);
        expected.offset = given.offset * powint10(digetdifference);
    }
    expected.offset = UINT_MAX;

    caldata result = setting::get(Setting_CAL_MP_C4, digets);

    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_get_caldata_digets_to_big(void)
{
    byte digets = 7;
    caldata expected;
    expected.factor = INT_MAX;
    expected.offset = UINT_MAX;
    setting::reset();
    caldata result = setting::get(Setting_CAL_MP_Charge, digets);
    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_get_caldata_id_not_valid(void)
{
    byte digets = 2;
    caldata expected;
    expected.factor = INT_MAX;
    expected.offset = UINT_MAX;
    setting::reset();
    caldata result = setting::get(LastSetting, digets);
    TEST_ASSERT_EQUAL_INT(expected.factor, result.factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.offset);
}

void test_function_storesettings_EEPROM_version_unvalid(void)
{
    struct settingsdata9000000
    {
        const unsigned int version = 0; // version of the stored Data
    };
    settingsdata9000000 input = {9000000};
    EEPROM.put(0, input);
    SETTINGSDATA(CAL_VERSION)
    result = setting::get();
    SETTINGSDATA(CAL_VERSION)
    expected = {UINT_MAX};

    TEST_ASSERT_EQUAL_UINT(expected.version, result.version);
}

void test_function_storesettings_set_caldata_ok(void)
{
    byte digets = CAL_DIGETS - 1;
    caldata input;
    settingID id = Setting_CAL_MP_Charge;
    input.factor = -39746;
    input.offset = 120;
    bool expectedbool = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = CAL_DIGETS - digets;
    caldata expected;
    if (digetdifference < 0)
    {
        expected.factor = input.factor / powint10(abs(digetdifference));
        expected.offset = input.offset / powint10(abs(digetdifference));
    }
    else
    {
        expected.factor = input.factor * powint10(digetdifference);
        expected.offset = input.offset * powint10(digetdifference);
    }

    TEST_ASSERT_TRUE(expectedbool);
    TEST_ASSERT_EQUAL_INT(expected.factor, result.calsettings[id].factor);
    TEST_ASSERT_EQUAL_UINT(expected.offset, result.calsettings[id].offset);
}

void test_function_storesettings_set_caldata_factor_to_big(void)
{
    SETTINGSDATA(CAL_VERSION)
    history;
    EEPROM.get(0, history);

    byte digets = CAL_DIGETS - 1;
    caldata input;
    input.factor = INT_MAX - 7;
    input.offset = 120;
    settingID id = Setting_CAL_MP_Load_sw_U;
    bool expected = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = digets - CAL_DIGETS;

    TEST_ASSERT_FALSE(expected);
    TEST_ASSERT_EQUAL_MEMORY(&history, &result, sizeof(history));
}

void test_function_storesettings_set_caldata_factor_to_small(void)
{
    SETTINGSDATA(CAL_VERSION)
    history;
    EEPROM.get(0, history);

    byte digets = CAL_DIGETS - 1;
    caldata input;
    input.factor = INT_MIN + 7;
    input.offset = 120;
    settingID id = Setting_CAL_MP_Load_U;
    bool expected = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = digets - CAL_DIGETS;

    TEST_ASSERT_FALSE(expected);
    TEST_ASSERT_EQUAL_MEMORY(&history, &result, sizeof(history));
}

void test_function_storesettings_set_caldata_offset_to_big(void)
{
    SETTINGSDATA(CAL_VERSION)
    history;
    EEPROM.get(0, history);

    byte digets = CAL_DIGETS - 1;
    caldata input;
    input.factor = 120;
    input.offset = UINT_MAX - 3;
    settingID id = Setting_CAL_AD_Charge;
    bool expected = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = digets - CAL_DIGETS;

    TEST_ASSERT_FALSE(expected);
    TEST_ASSERT_EQUAL_MEMORY(&history, &result, sizeof(history));
}

void test_function_storesettings_set_caldata_digets_to_big(void)
{
    SETTINGSDATA(CAL_VERSION)
    history;
    EEPROM.get(0, history);

    byte digets = 7;
    caldata input;
    input.factor = -39746;
    input.offset = 120;
    settingID id = Setting_CAL_AD_Load;
    bool expected = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = digets - CAL_DIGETS;

    TEST_ASSERT_FALSE(expected);
    TEST_ASSERT_EQUAL_MEMORY(&history, &result, sizeof(history));
}

void test_function_storesettings_set_caldata_id_not_valid(void)
{
    SETTINGSDATA(CAL_VERSION)
    history;
    EEPROM.get(0, history);

    byte digets = 2;
    caldata input;
    input.factor = -39746;
    input.offset = 120;
    settingID id = LastSetting;
    bool expected = setting::set(input, id, digets);

    SETTINGSDATA(CAL_VERSION)
    result;
    EEPROM.get(0, result);

    int digetdifference = digets - CAL_DIGETS;

    TEST_ASSERT_FALSE(expected);
    TEST_ASSERT_EQUAL_MEMORY(&history, &result, sizeof(history));
}

void test_function_storesettings_migrate_0_to_current(void)
{
    settingsdata0 input = {
        0, // Version
    };
    EEPROM.put(0, input);

    SETTINGSDATA(CAL_VERSION)
    expected = {1, // Version
                {
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
                }};

    SETTINGSDATA(CAL_VERSION)
    result = setting::get();

    TEST_ASSERT_EQUAL_MEMORY(&expected, &result, sizeof(expected));
}

void test_function_storesettings_migrate_1_to_current(void)
{
    settingsdata1 input = {1, // Version
                           {
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                               {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
                           }};
    EEPROM.put(0, input);

    SETTINGSDATA(CAL_VERSION)
    expected = {1, // Version
                {
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Load_sw
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Shunt
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_AD_Virtual_Gnd
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Batt_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C1
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C2
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C3
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_C4
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Charge
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_sw_U
                    {0, powint10(CAL_DIGETS)}, // Setting_CAL_MP_Load_U
                }};

    SETTINGSDATA(CAL_VERSION)
    result = setting::get();

    TEST_ASSERT_EQUAL_MEMORY(&expected, &result, sizeof(expected));
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_storesettings_reset);
    RUN_TEST(test_function_storesettings_get_caldata_ok);
    RUN_TEST(test_function_storesettings_get_caldata_factor_to_big);
    RUN_TEST(test_function_storesettings_get_caldata_factor_to_small);
    RUN_TEST(test_function_storesettings_get_caldata_offset_to_big);
    RUN_TEST(test_function_storesettings_get_caldata_digets_to_big);
    RUN_TEST(test_function_storesettings_get_caldata_id_not_valid);
    RUN_TEST(test_function_storesettings_EEPROM_version_unvalid);
    RUN_TEST(test_function_storesettings_set_caldata_ok);
    RUN_TEST(test_function_storesettings_set_caldata_factor_to_big);
    RUN_TEST(test_function_storesettings_set_caldata_factor_to_small);
    RUN_TEST(test_function_storesettings_set_caldata_offset_to_big);
    RUN_TEST(test_function_storesettings_set_caldata_digets_to_big);
    RUN_TEST(test_function_storesettings_set_caldata_id_not_valid);
    RUN_TEST(test_function_storesettings_migrate_0_to_current);
    RUN_TEST(test_function_storesettings_migrate_1_to_current);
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