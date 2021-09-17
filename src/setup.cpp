#include <Arduino.h>
#include "general.h"
#include "setup.h"
#include <EEPROM.h>
#include "TaskManagerIO.h"
#include <ExecWithParameter.h>
#include "readsensor.h"
#include "processdata.h"
#include "commandline.h"
#include "IO.h"
#include "data.h"
#include "lists.h"

#define A_EXISTS
#define B_EXISTS
//#define C_EXISTS

#ifdef A_EXISTS
#define A_TEXT = A
#else
#define A_TEXT
#endif // A_EXISTS
#ifdef B_EXISTS
#define B_TEXT = B
#else
#define B_TEXT
#endif // B_EXISTS
#ifdef C_EXISTS
#define C_TEXT = C
#else
#define C_TEXT
#endif // C_EXISTS

#define A(...) B(__VA_OPT__(, ) __VA_ARGS__)
#define B(...) C(__VA_OPT__(, ) __VA_ARGS__)
#define C(...) __VA_OPT__(, ) __VA_ARGS__

void setuphardware(bool print)
{
    // Initialize Serial port
    Serial.begin(9600);
    //Serial.setTimeout(5000);
    while (!Serial)
        ;
    PRINT("Welcome to iRock version ");
    PRINT("###DEVELOPERVERSION###");
#if defined(IROCK_V1)
    PRINT(" (HW:1.0.0)");
#endif /* IROCK_V2 */
#if defined(IROCK_V1_1)
    PRINT(" (HW:1.1.0)");
#endif /* IROCK_V2 */
#if defined(IROCK_V2)
    PRINT(" (HW:2.0.0)");
#endif /* IROCK_V2 */
    PRINTLN("");

    //taskManager.scheduleFixedRate(1000, setupcommandline);

    // Initialise IO
    LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
    analogReadResolution(ANALOGRESULUTION);
    // ADC_SAMPLETIME_160CYCLES_5;
    ADC_OVERSAMPLING_RATIO_16;
    for (byte i = 0; allios[i] != NULL; i++)
    {
        allios[i]->initpin();
        switch (allios[i]->gettype())
        {
        case analoginput:

            allios[i]->m_cal->reset();
            break;

        default:
            break;
        }
    }

    // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay + 1, readsensors);
//taskManager.scheduleOnce(delay * 2, processdata);
#if LED1_EXISTS == true
    LED1.blink(delay);
#endif
#if LED2_EXISTS == true
    LED2.blink(delay);
#endif
#if LED3_EXISTS == true
    LED3.blink(delay);
#endif
#if LED4_EXISTS == true
    LED4.blink(delay);
#endif
#if LED5_EXISTS == true
    LED5.blink(delay);
#endif
    PRINTLN("All LED's blinked once!", print);
    Serial.println("C(C_TEXT)");
}