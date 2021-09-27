#include "IO.h"
#include "unity.h"
#include "Arduino.h"
#include "EEPROM.h"
#include "powint.h"
//#include "signaldef.h"

/* void setUp(void)
{
    
} */

// void tearDown(void) {
// // clean stuff up here
// }

void test_function_IO_length_of_IOID(void)
{
    IOID last = LastIOID;
    byte expected;
#ifdef ARDUINO_IROCK_V1
    expected = 16;
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V1_1
    expected = 47;
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V2
    expected = 43;
#endif // ARDUINO_IROCK_V1

    TEST_ASSERT_EQUAL_UINT8(expected, last);
}

void process()
{
    UNITY_BEGIN();
    RUN_TEST(test_function_IO_length_of_IOID);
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