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
    // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay, readsensors);
    //taskManager.scheduleOnce(delay * 2, processdata);
    if (LED1_EXISTS)
        LED1.blink(delay);
    if (LED2_EXISTS)
        LED2.blink(delay);
    if (LED3_EXISTS)
        LED3.blink(delay);
    if (LED4_EXISTS)
        LED4.blink(delay);
    if (LED5_EXISTS)
        LED5.blink(delay);
    Serial.println(F("All LED's blinked once!"));
}
