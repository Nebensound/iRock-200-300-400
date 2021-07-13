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

    //AD_Charge.create(&AD_ChargeName[0]);
}
