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

void test_function_storesettings(void)
{
    settingdata1 expected = {1, // Version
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
    settingdata1 result;
    EEPROM.get(0, result);
    TEST_ASSERT_EQUAL_MEMORY (&expected, &result, sizeof(expected));
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_storesettings);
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