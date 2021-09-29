/**
 * @file listofsignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Defines _X_ALL_SIG macros based on the "siginuse.h" file, that will be part of the ALL_SIG macro. It is output of "Signals.numbers".
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#include "calinuse.h"

#ifdef AD_Charge_CAL_IN_USE
#define AD_Charge_X_ALL_CAL_SETTINGS X(AD_Charge)
#else
#define AD_Charge_X_ALL_CAL_SETTINGS
#endif // AD_Charge_CAL_IN_USE
#ifdef AD_Load_CAL_IN_USE
#define AD_Load_X_ALL_CAL_SETTINGS X(AD_Load)
#else
#define AD_Load_X_ALL_CAL_SETTINGS
#endif // AD_Load_CAL_IN_USE
#ifdef AD_Load_sw_CAL_IN_USE
#define AD_Load_sw_X_ALL_CAL_SETTINGS X(AD_Load_sw)
#else
#define AD_Load_sw_X_ALL_CAL_SETTINGS
#endif // AD_Load_sw_CAL_IN_USE
#ifdef AD_Shunt_CAL_IN_USE
#define AD_Shunt_X_ALL_CAL_SETTINGS X(AD_Shunt)
#else
#define AD_Shunt_X_ALL_CAL_SETTINGS
#endif // AD_Shunt_CAL_IN_USE
#ifdef AD_Virtual_Gnd_CAL_IN_USE
#define AD_Virtual_Gnd_X_ALL_CAL_SETTINGS X(AD_Virtual_Gnd)
#else
#define AD_Virtual_Gnd_X_ALL_CAL_SETTINGS
#endif // AD_Virtual_Gnd_CAL_IN_USE
#ifdef BU_C1_CAL_IN_USE
#define BU_C1_X_ALL_CAL_SETTINGS X(BU_C1)
#else
#define BU_C1_X_ALL_CAL_SETTINGS
#endif // BU_C1_CAL_IN_USE
#ifdef BU_C2_CAL_IN_USE
#define BU_C2_X_ALL_CAL_SETTINGS X(BU_C2)
#else
#define BU_C2_X_ALL_CAL_SETTINGS
#endif // BU_C2_CAL_IN_USE
#ifdef BU_C3_CAL_IN_USE
#define BU_C3_X_ALL_CAL_SETTINGS X(BU_C3)
#else
#define BU_C3_X_ALL_CAL_SETTINGS
#endif // BU_C3_CAL_IN_USE
#ifdef BU_C4_CAL_IN_USE
#define BU_C4_X_ALL_CAL_SETTINGS X(BU_C4)
#else
#define BU_C4_X_ALL_CAL_SETTINGS
#endif // BU_C4_CAL_IN_USE
#ifdef Charge_disconnect_CAL_IN_USE
#define Charge_disconnect_X_ALL_CAL_SETTINGS X(Charge_disconnect)
#else
#define Charge_disconnect_X_ALL_CAL_SETTINGS
#endif // Charge_disconnect_CAL_IN_USE
#ifdef Charge_Disconnect_Alarm_CAL_IN_USE
#define Charge_Disconnect_Alarm_X_ALL_CAL_SETTINGS X(Charge_Disconnect_Alarm)
#else
#define Charge_Disconnect_Alarm_X_ALL_CAL_SETTINGS
#endif // Charge_Disconnect_Alarm_CAL_IN_USE
#ifdef CPU_TEMP_CAL_IN_USE
#define CPU_TEMP_X_ALL_CAL_SETTINGS X(CPU_TEMP)
#else
#define CPU_TEMP_X_ALL_CAL_SETTINGS
#endif // CPU_TEMP_CAL_IN_USE
#ifdef DB01_CAL_IN_USE
#define DB01_X_ALL_CAL_SETTINGS X(DB01)
#else
#define DB01_X_ALL_CAL_SETTINGS
#endif // DB01_CAL_IN_USE
#ifdef DB02_CAL_IN_USE
#define DB02_X_ALL_CAL_SETTINGS X(DB02)
#else
#define DB02_X_ALL_CAL_SETTINGS
#endif // DB02_CAL_IN_USE
#ifdef DB03_CAL_IN_USE
#define DB03_X_ALL_CAL_SETTINGS X(DB03)
#else
#define DB03_X_ALL_CAL_SETTINGS
#endif // DB03_CAL_IN_USE
#ifdef DB04_CAL_IN_USE
#define DB04_X_ALL_CAL_SETTINGS X(DB04)
#else
#define DB04_X_ALL_CAL_SETTINGS
#endif // DB04_CAL_IN_USE
#ifdef DB05_CAL_IN_USE
#define DB05_X_ALL_CAL_SETTINGS X(DB05)
#else
#define DB05_X_ALL_CAL_SETTINGS
#endif // DB05_CAL_IN_USE
#ifdef DB06_CAL_IN_USE
#define DB06_X_ALL_CAL_SETTINGS X(DB06)
#else
#define DB06_X_ALL_CAL_SETTINGS
#endif // DB06_CAL_IN_USE
#ifdef DB07_CAL_IN_USE
#define DB07_X_ALL_CAL_SETTINGS X(DB07)
#else
#define DB07_X_ALL_CAL_SETTINGS
#endif // DB07_CAL_IN_USE
#ifdef DB08_CAL_IN_USE
#define DB08_X_ALL_CAL_SETTINGS X(DB08)
#else
#define DB08_X_ALL_CAL_SETTINGS
#endif // DB08_CAL_IN_USE
#ifdef DIP1_CAL_IN_USE
#define DIP1_X_ALL_CAL_SETTINGS X(DIP1)
#else
#define DIP1_X_ALL_CAL_SETTINGS
#endif // DIP1_CAL_IN_USE
#ifdef DIP2_CAL_IN_USE
#define DIP2_X_ALL_CAL_SETTINGS X(DIP2)
#else
#define DIP2_X_ALL_CAL_SETTINGS
#endif // DIP2_CAL_IN_USE
#ifdef DIP3_CAL_IN_USE
#define DIP3_X_ALL_CAL_SETTINGS X(DIP3)
#else
#define DIP3_X_ALL_CAL_SETTINGS
#endif // DIP3_CAL_IN_USE
#ifdef GPI_3_CAL_IN_USE
#define GPI_3_X_ALL_CAL_SETTINGS X(GPI_3)
#else
#define GPI_3_X_ALL_CAL_SETTINGS
#endif // GPI_3_CAL_IN_USE
#ifdef GPI_4_CAL_IN_USE
#define GPI_4_X_ALL_CAL_SETTINGS X(GPI_4)
#else
#define GPI_4_X_ALL_CAL_SETTINGS
#endif // GPI_4_CAL_IN_USE
#ifdef GPO_1_CAL_IN_USE
#define GPO_1_X_ALL_CAL_SETTINGS X(GPO_1)
#else
#define GPO_1_X_ALL_CAL_SETTINGS
#endif // GPO_1_CAL_IN_USE
#ifdef GPO_2_CAL_IN_USE
#define GPO_2_X_ALL_CAL_SETTINGS X(GPO_2)
#else
#define GPO_2_X_ALL_CAL_SETTINGS
#endif // GPO_2_CAL_IN_USE
#ifdef GPO_3_CAL_IN_USE
#define GPO_3_X_ALL_CAL_SETTINGS X(GPO_3)
#else
#define GPO_3_X_ALL_CAL_SETTINGS
#endif // GPO_3_CAL_IN_USE
#ifdef GPO_4_CAL_IN_USE
#define GPO_4_X_ALL_CAL_SETTINGS X(GPO_4)
#else
#define GPO_4_X_ALL_CAL_SETTINGS
#endif // GPO_4_CAL_IN_USE
#ifdef GPO_Charge_CAL_IN_USE
#define GPO_Charge_X_ALL_CAL_SETTINGS X(GPO_Charge)
#else
#define GPO_Charge_X_ALL_CAL_SETTINGS
#endif // GPO_Charge_CAL_IN_USE
#ifdef GPO_Load_CAL_IN_USE
#define GPO_Load_X_ALL_CAL_SETTINGS X(GPO_Load)
#else
#define GPO_Load_X_ALL_CAL_SETTINGS
#endif // GPO_Load_CAL_IN_USE
#ifdef GPO_Load_sw_CAL_IN_USE
#define GPO_Load_sw_X_ALL_CAL_SETTINGS X(GPO_Load_sw)
#else
#define GPO_Load_sw_X_ALL_CAL_SETTINGS
#endif // GPO_Load_sw_CAL_IN_USE
#ifdef LED1_CAL_IN_USE
#define LED1_X_ALL_CAL_SETTINGS X(LED1)
#else
#define LED1_X_ALL_CAL_SETTINGS
#endif // LED1_CAL_IN_USE
#ifdef LED2_CAL_IN_USE
#define LED2_X_ALL_CAL_SETTINGS X(LED2)
#else
#define LED2_X_ALL_CAL_SETTINGS
#endif // LED2_CAL_IN_USE
#ifdef LED3_CAL_IN_USE
#define LED3_X_ALL_CAL_SETTINGS X(LED3)
#else
#define LED3_X_ALL_CAL_SETTINGS
#endif // LED3_CAL_IN_USE
#ifdef LED4_CAL_IN_USE
#define LED4_X_ALL_CAL_SETTINGS X(LED4)
#else
#define LED4_X_ALL_CAL_SETTINGS
#endif // LED4_CAL_IN_USE
#ifdef LED5_CAL_IN_USE
#define LED5_X_ALL_CAL_SETTINGS X(LED5)
#else
#define LED5_X_ALL_CAL_SETTINGS
#endif // LED5_CAL_IN_USE
#ifdef Load_disconnect_CAL_IN_USE
#define Load_disconnect_X_ALL_CAL_SETTINGS X(Load_disconnect)
#else
#define Load_disconnect_X_ALL_CAL_SETTINGS
#endif // Load_disconnect_CAL_IN_USE
#ifdef Load_Disconnect_Alarm_CAL_IN_USE
#define Load_Disconnect_Alarm_X_ALL_CAL_SETTINGS X(Load_Disconnect_Alarm)
#else
#define Load_Disconnect_Alarm_X_ALL_CAL_SETTINGS
#endif // Load_Disconnect_Alarm_CAL_IN_USE
#ifdef Load_switched_Switch_CAL_IN_USE
#define Load_switched_Switch_X_ALL_CAL_SETTINGS X(Load_switched_Switch)
#else
#define Load_switched_Switch_X_ALL_CAL_SETTINGS
#endif // Load_switched_Switch_CAL_IN_USE
#ifdef Main_On_CAL_IN_USE
#define Main_On_X_ALL_CAL_SETTINGS X(Main_On)
#else
#define Main_On_X_ALL_CAL_SETTINGS
#endif // Main_On_CAL_IN_USE
#ifdef Main_Switch_CAL_IN_USE
#define Main_Switch_X_ALL_CAL_SETTINGS X(Main_Switch)
#else
#define Main_Switch_X_ALL_CAL_SETTINGS
#endif // Main_Switch_CAL_IN_USE
#ifdef MP_Batt_U_CAL_IN_USE
#define MP_Batt_U_X_ALL_CAL_SETTINGS X(MP_Batt_U)
#else
#define MP_Batt_U_X_ALL_CAL_SETTINGS
#endif // MP_Batt_U_CAL_IN_USE
#ifdef MP_C1_CAL_IN_USE
#define MP_C1_X_ALL_CAL_SETTINGS X(MP_C1)
#else
#define MP_C1_X_ALL_CAL_SETTINGS
#endif // MP_C1_CAL_IN_USE
#ifdef MP_C2_CAL_IN_USE
#define MP_C2_X_ALL_CAL_SETTINGS X(MP_C2)
#else
#define MP_C2_X_ALL_CAL_SETTINGS
#endif // MP_C2_CAL_IN_USE
#ifdef MP_C3_CAL_IN_USE
#define MP_C3_X_ALL_CAL_SETTINGS X(MP_C3)
#else
#define MP_C3_X_ALL_CAL_SETTINGS
#endif // MP_C3_CAL_IN_USE
#ifdef MP_C4_CAL_IN_USE
#define MP_C4_X_ALL_CAL_SETTINGS X(MP_C4)
#else
#define MP_C4_X_ALL_CAL_SETTINGS
#endif // MP_C4_CAL_IN_USE
#ifdef MP_Charge_CAL_IN_USE
#define MP_Charge_X_ALL_CAL_SETTINGS X(MP_Charge)
#else
#define MP_Charge_X_ALL_CAL_SETTINGS
#endif // MP_Charge_CAL_IN_USE
#ifdef MP_Load_sw_U_CAL_IN_USE
#define MP_Load_sw_U_X_ALL_CAL_SETTINGS X(MP_Load_sw_U)
#else
#define MP_Load_sw_U_X_ALL_CAL_SETTINGS
#endif // MP_Load_sw_U_CAL_IN_USE
#ifdef MP_Load_U_CAL_IN_USE
#define MP_Load_U_X_ALL_CAL_SETTINGS X(MP_Load_U)
#else
#define MP_Load_U_X_ALL_CAL_SETTINGS
#endif // MP_Load_U_CAL_IN_USE
#ifdef MR_Off_CAL_IN_USE
#define MR_Off_X_ALL_CAL_SETTINGS X(MR_Off)
#else
#define MR_Off_X_ALL_CAL_SETTINGS
#endif // MR_Off_CAL_IN_USE
#ifdef MR_On_CAL_IN_USE
#define MR_On_X_ALL_CAL_SETTINGS X(MR_On)
#else
#define MR_On_X_ALL_CAL_SETTINGS
#endif // MR_On_CAL_IN_USE
#ifdef Sub_ON_CAL_IN_USE
#define Sub_ON_X_ALL_CAL_SETTINGS X(Sub_ON)
#else
#define Sub_ON_X_ALL_CAL_SETTINGS
#endif // Sub_ON_CAL_IN_USE
#ifdef Temp_CAL_IN_USE
#define Temp_X_ALL_CAL_SETTINGS X(Temp)
#else
#define Temp_X_ALL_CAL_SETTINGS
#endif // Temp_CAL_IN_USE
#ifdef VE_Bus_BMSChargeDisconnect_CAL_IN_USE
#define VE_Bus_BMSChargeDisconnect_X_ALL_CAL_SETTINGS X(VE_Bus_BMSChargeDisconnect)
#else
#define VE_Bus_BMSChargeDisconnect_X_ALL_CAL_SETTINGS
#endif // VE_Bus_BMSChargeDisconnect_CAL_IN_USE
#ifdef VE_Bus_BMSLoadDisconnect_CAL_IN_USE
#define VE_Bus_BMSLoadDisconnect_X_ALL_CAL_SETTINGS X(VE_Bus_BMSLoadDisconnect)
#else
#define VE_Bus_BMSLoadDisconnect_X_ALL_CAL_SETTINGS
#endif // VE_Bus_BMSLoadDisconnect_CAL_IN_USE
#ifdef VREF_INT_CAL_IN_USE
#define VREF_INT_X_ALL_CAL_SETTINGS X(VREF_INT)
#else
#define VREF_INT_X_ALL_CAL_SETTINGS
#endif // VREF_INT_CAL_IN_USE
#ifdef Vrev3V_CAL_IN_USE
#define Vrev3V_X_ALL_CAL_SETTINGS X(Vrev3V)
#else
#define Vrev3V_X_ALL_CAL_SETTINGS
#endif // Vrev3V_CAL_IN_USE
