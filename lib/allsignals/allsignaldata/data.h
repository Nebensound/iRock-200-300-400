/**
 * @file data.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines the macro ALL_SIGNALS to be abel tu use the X() macro
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#include <IO.h>
#include "listofsignals.h"
#include "name.h"
#include "unit.h"
#include "stype.h"
#include "description.h"

#define ALL_SIGNALS AD_Charge_X_ALL_SIG AD_Load_X_ALL_SIG AD_Load_sw_X_ALL_SIG AD_Shunt_X_ALL_SIG AD_Virtual_Gnd_X_ALL_SIG BU_C1_X_ALL_SIG BU_C2_X_ALL_SIG BU_C3_X_ALL_SIG BU_C4_X_ALL_SIG Charge_disconnect_X_ALL_SIG Charge_Disconnect_Alarm_X_ALL_SIG CPU_TEMP_X_ALL_SIG DB01_X_ALL_SIG DB02_X_ALL_SIG DB03_X_ALL_SIG DB04_X_ALL_SIG DB05_X_ALL_SIG DB06_X_ALL_SIG DB07_X_ALL_SIG DB08_X_ALL_SIG DIP1_X_ALL_SIG DIP2_X_ALL_SIG DIP3_X_ALL_SIG GPI_3_X_ALL_SIG GPI_4_X_ALL_SIG GPO_1_X_ALL_SIG GPO_2_X_ALL_SIG GPO_3_X_ALL_SIG GPO_4_X_ALL_SIG GPO_Charge_X_ALL_SIG GPO_Load_X_ALL_SIG GPO_Load_sw_X_ALL_SIG LED1_X_ALL_SIG LED2_X_ALL_SIG LED3_X_ALL_SIG LED4_X_ALL_SIG LED5_X_ALL_SIG Load_disconnect_X_ALL_SIG Load_Disconnect_Alarm_X_ALL_SIG Load_switched_Switch_X_ALL_SIG Main_On_X_ALL_SIG Main_Switch_X_ALL_SIG MP_Batt_U_X_ALL_SIG MP_C1_X_ALL_SIG MP_C2_X_ALL_SIG MP_C3_X_ALL_SIG MP_C4_X_ALL_SIG MP_Charge_X_ALL_SIG MP_Load_sw_U_X_ALL_SIG MP_Load_U_X_ALL_SIG MR_Off_X_ALL_SIG MR_On_X_ALL_SIG Sub_ON_X_ALL_SIG Temp_X_ALL_SIG VE_Bus_BMSChargeDisconnect_X_ALL_SIG VE_Bus_BMSLoadDisconnect_X_ALL_SIG VREF_INT_X_ALL_SIG Vrev3V_X_ALL_SIG

#define X_REVEAL(...) __VA_ARGS__
#define REVEAL(...) X_REVEAL(__VA_ARGS__)