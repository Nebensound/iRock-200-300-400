#include <Arduino.h>
#include "main.h"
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

const char version[] = "###DEVELOPERVERSION###";

void setuphardware()
{
    // Initialize Serial port
    Serial.begin(9600);
    //Serial.setTimeout(5000);
    while (!Serial)
        ;
    Serial.print(F("Welcome to iRock version "));
    Serial.println(version);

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
    taskManager.scheduleOnce(delay+1, readsensors);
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
    Serial.println(F("All LED's blinked once!"));
}
