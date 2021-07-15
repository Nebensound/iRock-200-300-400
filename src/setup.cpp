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
    for (byte i = 0; allios[i] != NULL; i++)
    {
        allios[i]->initpin();
    }

    // Calculate EEPROM addresses
    unsigned int eeAddress = 0;
    for (byte i = 0; analoginputs[i] != NULL; i++)
    {
        if (analoginputs[i]->m_cal != NULL)
        {
            Serial.print(F("set EEPROM adress "));
            Serial.print(eeAddress);
            eeAddress = analoginputs[i]->m_cal->setaddress(eeAddress);
            Serial.print(F(" for IO "));
            Serial.println(analoginputs[i]->name());
        }
    }
    for (byte i = 0; analogoutputs[i] != NULL; i++)
    {
        if (analoginputs[i]->m_cal != NULL)
        {
            Serial.print(F("set EEPROM adress "));
            Serial.print(eeAddress);
            eeAddress = analoginputs[i]->m_cal->setaddress(eeAddress);
            Serial.print(F(" for IO "));
            Serial.println(analoginputs[i]->name());
        }
    }
    // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay, readsensors);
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
