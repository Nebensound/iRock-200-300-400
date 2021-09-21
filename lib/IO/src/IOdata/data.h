/**
 * @file data.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief contains all includes to construct the ALL_IOS Macro
 * @version 0.1
 * @date 20.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#ifdef ARDUINO_IROCK_V1
#include <variant_IROCK_V1.h>
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V1_1
#include <variant_IROCK_V1_1.h>
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V2
#include <variant_IROCK_V2.h>
#endif // ARDUINO_IROCK_V1

#include "listofIO.h"
#include "pin.h"
#include "gain.h"
#include "inverted.h"
#include "scale.h"
#include "gpio.h"

#define ALL_IOS AD_Charge_X_ALL_IO AD_Load_X_ALL_IO AD_Load_sw_X_ALL_IO AD_Shunt_X_ALL_IO AD_Virtual_Gnd_X_ALL_IO BU_C1_X_ALL_IO BU_C2_X_ALL_IO BU_C3_X_ALL_IO BU_C4_X_ALL_IO Charge_disconnect_X_ALL_IO Charge_Disconnect_Alarm_X_ALL_IO CPU_TEMP_X_ALL_IO DB01_X_ALL_IO DB02_X_ALL_IO DB03_X_ALL_IO DB04_X_ALL_IO DB05_X_ALL_IO DB06_X_ALL_IO DB07_X_ALL_IO DB08_X_ALL_IO DIP1_X_ALL_IO DIP2_X_ALL_IO DIP3_X_ALL_IO GPI_3_X_ALL_IO GPI_4_X_ALL_IO GPO_1_X_ALL_IO GPO_2_X_ALL_IO GPO_3_X_ALL_IO GPO_4_X_ALL_IO GPO_Charge_X_ALL_IO GPO_Load_X_ALL_IO GPO_Load_sw_X_ALL_IO LED1_X_ALL_IO LED2_X_ALL_IO LED3_X_ALL_IO LED4_X_ALL_IO LED5_X_ALL_IO Load_disconnect_X_ALL_IO Load_Disconnect_Alarm_X_ALL_IO Load_switched_Switch_X_ALL_IO Main_On_X_ALL_IO Main_Switch_X_ALL_IO MP_Batt_U_X_ALL_IO MP_C1_X_ALL_IO MP_C2_X_ALL_IO MP_C3_X_ALL_IO MP_C4_X_ALL_IO MP_Charge_X_ALL_IO MP_Load_sw_U_X_ALL_IO MP_Load_U_X_ALL_IO MR_Off_X_ALL_IO MR_On_X_ALL_IO Sub_ON_X_ALL_IO Temp_X_ALL_IO VE_Bus_BMSChargeDisconnect_X_ALL_IO VE_Bus_BMSLoadDisconnect_X_ALL_IO VREF_INT_X_ALL_IO Vrev3V_X_ALL_IO

#define X_REVEAL(...) __VA_ARGS__
#define REVEAL(...) X_REVEAL(__VA_ARGS__)