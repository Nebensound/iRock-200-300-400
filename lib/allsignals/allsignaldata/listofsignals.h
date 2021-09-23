/**
 * @file listofsignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Defines _X_ALL_SIG macros based on the "siginuse.h" file,
 *        that will be part of the ALL_SIG macro. It is output of "Signals.numbers".
 * @version 0.1
 * @date 21.09.2021
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

#include "siginuse.h"

#ifdef AD_Charge_SIG_IN_USE
#define AD_Charge_X_ALL_SIG X(AD_Charge)
#else
#define AD_Charge_X_ALL_SIG
#endif // AD_Charge_SIG_IN_USE
#ifdef AD_Load_SIG_IN_USE
#define AD_Load_X_ALL_SIG X(AD_Load)
#else
#define AD_Load_X_ALL_SIG
#endif // AD_Load_SIG_IN_USE
#ifdef AD_Load_sw_SIG_IN_USE
#define AD_Load_sw_X_ALL_SIG X(AD_Load_sw)
#else
#define AD_Load_sw_X_ALL_SIG
#endif // AD_Load_sw_SIG_IN_USE
#ifdef AD_Shunt_SIG_IN_USE
#define AD_Shunt_X_ALL_SIG X(AD_Shunt)
#else
#define AD_Shunt_X_ALL_SIG
#endif // AD_Shunt_SIG_IN_USE
#ifdef AD_Virtual_Gnd_SIG_IN_USE
#define AD_Virtual_Gnd_X_ALL_SIG X(AD_Virtual_Gnd)
#else
#define AD_Virtual_Gnd_X_ALL_SIG
#endif // AD_Virtual_Gnd_SIG_IN_USE
#ifdef BU_C1_SIG_IN_USE
#define BU_C1_X_ALL_SIG X(BU_C1)
#else
#define BU_C1_X_ALL_SIG
#endif // BU_C1_SIG_IN_USE
#ifdef BU_C2_SIG_IN_USE
#define BU_C2_X_ALL_SIG X(BU_C2)
#else
#define BU_C2_X_ALL_SIG
#endif // BU_C2_SIG_IN_USE
#ifdef BU_C3_SIG_IN_USE
#define BU_C3_X_ALL_SIG X(BU_C3)
#else
#define BU_C3_X_ALL_SIG
#endif // BU_C3_SIG_IN_USE
#ifdef BU_C4_SIG_IN_USE
#define BU_C4_X_ALL_SIG X(BU_C4)
#else
#define BU_C4_X_ALL_SIG
#endif // BU_C4_SIG_IN_USE
#ifdef Charge_disconnect_SIG_IN_USE
#define Charge_disconnect_X_ALL_SIG X(Charge_disconnect)
#else
#define Charge_disconnect_X_ALL_SIG
#endif // Charge_disconnect_SIG_IN_USE
#ifdef Charge_Disconnect_Alarm_SIG_IN_USE
#define Charge_Disconnect_Alarm_X_ALL_SIG X(Charge_Disconnect_Alarm)
#else
#define Charge_Disconnect_Alarm_X_ALL_SIG
#endif // Charge_Disconnect_Alarm_SIG_IN_USE
#ifdef CPU_TEMP_SIG_IN_USE
#define CPU_TEMP_X_ALL_SIG X(CPU_TEMP)
#else
#define CPU_TEMP_X_ALL_SIG
#endif // CPU_TEMP_SIG_IN_USE
#ifdef DB01_SIG_IN_USE
#define DB01_X_ALL_SIG X(DB01)
#else
#define DB01_X_ALL_SIG
#endif // DB01_SIG_IN_USE
#ifdef DB02_SIG_IN_USE
#define DB02_X_ALL_SIG X(DB02)
#else
#define DB02_X_ALL_SIG
#endif // DB02_SIG_IN_USE
#ifdef DB03_SIG_IN_USE
#define DB03_X_ALL_SIG X(DB03)
#else
#define DB03_X_ALL_SIG
#endif // DB03_SIG_IN_USE
#ifdef DB04_SIG_IN_USE
#define DB04_X_ALL_SIG X(DB04)
#else
#define DB04_X_ALL_SIG
#endif // DB04_SIG_IN_USE
#ifdef DB05_SIG_IN_USE
#define DB05_X_ALL_SIG X(DB05)
#else
#define DB05_X_ALL_SIG
#endif // DB05_SIG_IN_USE
#ifdef DB06_SIG_IN_USE
#define DB06_X_ALL_SIG X(DB06)
#else
#define DB06_X_ALL_SIG
#endif // DB06_SIG_IN_USE
#ifdef DB07_SIG_IN_USE
#define DB07_X_ALL_SIG X(DB07)
#else
#define DB07_X_ALL_SIG
#endif // DB07_SIG_IN_USE
#ifdef DB08_SIG_IN_USE
#define DB08_X_ALL_SIG X(DB08)
#else
#define DB08_X_ALL_SIG
#endif // DB08_SIG_IN_USE
#ifdef DIP1_SIG_IN_USE
#define DIP1_X_ALL_SIG X(DIP1)
#else
#define DIP1_X_ALL_SIG
#endif // DIP1_SIG_IN_USE
#ifdef DIP2_SIG_IN_USE
#define DIP2_X_ALL_SIG X(DIP2)
#else
#define DIP2_X_ALL_SIG
#endif // DIP2_SIG_IN_USE
#ifdef DIP3_SIG_IN_USE
#define DIP3_X_ALL_SIG X(DIP3)
#else
#define DIP3_X_ALL_SIG
#endif // DIP3_SIG_IN_USE
#ifdef GPI_3_SIG_IN_USE
#define GPI_3_X_ALL_SIG X(GPI_3)
#else
#define GPI_3_X_ALL_SIG
#endif // GPI_3_SIG_IN_USE
#ifdef GPI_4_SIG_IN_USE
#define GPI_4_X_ALL_SIG X(GPI_4)
#else
#define GPI_4_X_ALL_SIG
#endif // GPI_4_SIG_IN_USE
#ifdef GPO_1_SIG_IN_USE
#define GPO_1_X_ALL_SIG X(GPO_1)
#else
#define GPO_1_X_ALL_SIG
#endif // GPO_1_SIG_IN_USE
#ifdef GPO_2_SIG_IN_USE
#define GPO_2_X_ALL_SIG X(GPO_2)
#else
#define GPO_2_X_ALL_SIG
#endif // GPO_2_SIG_IN_USE
#ifdef GPO_3_SIG_IN_USE
#define GPO_3_X_ALL_SIG X(GPO_3)
#else
#define GPO_3_X_ALL_SIG
#endif // GPO_3_SIG_IN_USE
#ifdef GPO_4_SIG_IN_USE
#define GPO_4_X_ALL_SIG X(GPO_4)
#else
#define GPO_4_X_ALL_SIG
#endif // GPO_4_SIG_IN_USE
#ifdef GPO_Charge_SIG_IN_USE
#define GPO_Charge_X_ALL_SIG X(GPO_Charge)
#else
#define GPO_Charge_X_ALL_SIG
#endif // GPO_Charge_SIG_IN_USE
#ifdef GPO_Load_SIG_IN_USE
#define GPO_Load_X_ALL_SIG X(GPO_Load)
#else
#define GPO_Load_X_ALL_SIG
#endif // GPO_Load_SIG_IN_USE
#ifdef GPO_Load_sw_SIG_IN_USE
#define GPO_Load_sw_X_ALL_SIG X(GPO_Load_sw)
#else
#define GPO_Load_sw_X_ALL_SIG
#endif // GPO_Load_sw_SIG_IN_USE
#ifdef LED1_SIG_IN_USE
#define LED1_X_ALL_SIG X(LED1)
#else
#define LED1_X_ALL_SIG
#endif // LED1_SIG_IN_USE
#ifdef LED2_SIG_IN_USE
#define LED2_X_ALL_SIG X(LED2)
#else
#define LED2_X_ALL_SIG
#endif // LED2_SIG_IN_USE
#ifdef LED3_SIG_IN_USE
#define LED3_X_ALL_SIG X(LED3)
#else
#define LED3_X_ALL_SIG
#endif // LED3_SIG_IN_USE
#ifdef LED4_SIG_IN_USE
#define LED4_X_ALL_SIG X(LED4)
#else
#define LED4_X_ALL_SIG
#endif // LED4_SIG_IN_USE
#ifdef LED5_SIG_IN_USE
#define LED5_X_ALL_SIG X(LED5)
#else
#define LED5_X_ALL_SIG
#endif // LED5_SIG_IN_USE
#ifdef Load_disconnect_SIG_IN_USE
#define Load_disconnect_X_ALL_SIG X(Load_disconnect)
#else
#define Load_disconnect_X_ALL_SIG
#endif // Load_disconnect_SIG_IN_USE
#ifdef Load_Disconnect_Alarm_SIG_IN_USE
#define Load_Disconnect_Alarm_X_ALL_SIG X(Load_Disconnect_Alarm)
#else
#define Load_Disconnect_Alarm_X_ALL_SIG
#endif // Load_Disconnect_Alarm_SIG_IN_USE
#ifdef Load_switched_Switch_SIG_IN_USE
#define Load_switched_Switch_X_ALL_SIG X(Load_switched_Switch)
#else
#define Load_switched_Switch_X_ALL_SIG
#endif // Load_switched_Switch_SIG_IN_USE
#ifdef Main_On_SIG_IN_USE
#define Main_On_X_ALL_SIG X(Main_On)
#else
#define Main_On_X_ALL_SIG
#endif // Main_On_SIG_IN_USE
#ifdef Main_Switch_SIG_IN_USE
#define Main_Switch_X_ALL_SIG X(Main_Switch)
#else
#define Main_Switch_X_ALL_SIG
#endif // Main_Switch_SIG_IN_USE
#ifdef MP_Batt_U_SIG_IN_USE
#define MP_Batt_U_X_ALL_SIG X(MP_Batt_U)
#else
#define MP_Batt_U_X_ALL_SIG
#endif // MP_Batt_U_SIG_IN_USE
#ifdef MP_C1_SIG_IN_USE
#define MP_C1_X_ALL_SIG X(MP_C1)
#else
#define MP_C1_X_ALL_SIG
#endif // MP_C1_SIG_IN_USE
#ifdef MP_C2_SIG_IN_USE
#define MP_C2_X_ALL_SIG X(MP_C2)
#else
#define MP_C2_X_ALL_SIG
#endif // MP_C2_SIG_IN_USE
#ifdef MP_C3_SIG_IN_USE
#define MP_C3_X_ALL_SIG X(MP_C3)
#else
#define MP_C3_X_ALL_SIG
#endif // MP_C3_SIG_IN_USE
#ifdef MP_C4_SIG_IN_USE
#define MP_C4_X_ALL_SIG X(MP_C4)
#else
#define MP_C4_X_ALL_SIG
#endif // MP_C4_SIG_IN_USE
#ifdef MP_Charge_SIG_IN_USE
#define MP_Charge_X_ALL_SIG X(MP_Charge)
#else
#define MP_Charge_X_ALL_SIG
#endif // MP_Charge_SIG_IN_USE
#ifdef MP_Load_sw_U_SIG_IN_USE
#define MP_Load_sw_U_X_ALL_SIG X(MP_Load_sw_U)
#else
#define MP_Load_sw_U_X_ALL_SIG
#endif // MP_Load_sw_U_SIG_IN_USE
#ifdef MP_Load_U_SIG_IN_USE
#define MP_Load_U_X_ALL_SIG X(MP_Load_U)
#else
#define MP_Load_U_X_ALL_SIG
#endif // MP_Load_U_SIG_IN_USE
#ifdef MR_Off_SIG_IN_USE
#define MR_Off_X_ALL_SIG X(MR_Off)
#else
#define MR_Off_X_ALL_SIG
#endif // MR_Off_SIG_IN_USE
#ifdef MR_On_SIG_IN_USE
#define MR_On_X_ALL_SIG X(MR_On)
#else
#define MR_On_X_ALL_SIG
#endif // MR_On_SIG_IN_USE
#ifdef Sub_ON_SIG_IN_USE
#define Sub_ON_X_ALL_SIG X(Sub_ON)
#else
#define Sub_ON_X_ALL_SIG
#endif // Sub_ON_SIG_IN_USE
#ifdef Temp_SIG_IN_USE
#define Temp_X_ALL_SIG X(Temp)
#else
#define Temp_X_ALL_SIG
#endif // Temp_SIG_IN_USE
#ifdef VE_Bus_BMSChargeDisconnect_SIG_IN_USE
#define VE_Bus_BMSChargeDisconnect_X_ALL_SIG X(VE_Bus_BMSChargeDisconnect)
#else
#define VE_Bus_BMSChargeDisconnect_X_ALL_SIG
#endif // VE_Bus_BMSChargeDisconnect_SIG_IN_USE
#ifdef VE_Bus_BMSLoadDisconnect_SIG_IN_USE
#define VE_Bus_BMSLoadDisconnect_X_ALL_SIG X(VE_Bus_BMSLoadDisconnect)
#else
#define VE_Bus_BMSLoadDisconnect_X_ALL_SIG
#endif // VE_Bus_BMSLoadDisconnect_SIG_IN_USE
#ifdef VREF_INT_SIG_IN_USE
#define VREF_INT_X_ALL_SIG X(VREF_INT)
#else
#define VREF_INT_X_ALL_SIG
#endif // VREF_INT_SIG_IN_USE
#ifdef Vrev3V_SIG_IN_USE
#define Vrev3V_X_ALL_SIG X(Vrev3V)
#else
#define Vrev3V_X_ALL_SIG
#endif // Vrev3V_SIG_IN_USE