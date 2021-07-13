#include <Arduino.h>
#include "main.h"
#include "setup.h"
#include <EEPROM.h>
#include "TaskManagerIO.h"
#include <ExecWithParameter.h>
#include "readsensor.h"
#include "processdata.h"
#include "stm32l0xx_ll_system.h"
#include "commandline.h"
#include "stm32yyxx_ll_adc.h"
#include "IO.h"

const char version[] = "###DEVELOPERVERSION###";

void setuphardware()
{
    // Initialize Serial port
    Serial.begin(9600);
    Serial.setTimeout(5000);
    while (!Serial)
        ;
    Serial.print(F("Welcome to iRock version "));
    Serial.println(version);
    //taskManager.scheduleFixedRate(1000, setupcommandline);

    /* // Initialise IO
    LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
    for (byte i = 0; i < DigitalOutputNumbersEnd; i++)
    {

        pinMode(digitaloutputs[i].pin, digitaloutputs[i].type);
        digitaloutputs[i].setvalue(digitaloutputs[i].reset);
    }
    digitaloutputs[LED1].blink(1000);
    analogReadResolution(ANALOGRESULUTION);
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        pinMode(analoginputs[i].pin, INPUT_ANALOG);
    }
    digitaloutputs[LED2].blink(1000);
    for (byte i = 0; i < DigitalInputNumbersEnd; i++)
    {
        pinMode(digitalinputs[i].pin, digitalinputs[i].type);
    }
    digitaloutputs[LED3].blink(1000); */
    /* for (byte i = 0; i < AnalogOutputNumbersEnd; i++)
    {
        switch (i)
        {
        case Vrev3V:
            switch (digitaloutputs[Vrev3V].pin)
            {
            case PB0:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
                break;
            case PB1:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
                break;
            default:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
                break;
            }
            break;
        default:
            break;
        }
    } */

}
