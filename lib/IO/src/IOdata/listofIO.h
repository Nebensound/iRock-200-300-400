/**
 * @file listofIO.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Creates a X() Macro for every IO that exists and its signal is defined as in use
 * @version 0.1
 * @date 20.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#if !defined(ARDUINO_IROCK_V1) && !defined(ARDUINO_IROCK_V1_1) && !defined(ARDUINO_IROCK_V2)
// defining variables for LED1
#define LED1_EXISTS
#define LED1_PIN LED_BUILTIN
#define LED1_TYPE OUTPUT
#endif

#include "allsignaldata/siginuse.h"

#if defined(AD_Charge_EXISTS) && defined(AD_Charge_SIG_IN_USE)
#define AD_Charge_X_ALL_IO X(AD_Charge)
#else
#define AD_Charge_X_ALL_IO
#endif // AD_Charge_EXISTS && AD_Charge_SIG_IN_USE
#if defined(AD_Load_EXISTS) && defined(AD_Load_SIG_IN_USE)
#define AD_Load_X_ALL_IO X(AD_Load)
#else
#define AD_Load_X_ALL_IO
#endif // AD_Load_EXISTS && AD_Load_SIG_IN_USE
#if defined(AD_Load_sw_EXISTS) && defined(AD_Load_sw_SIG_IN_USE)
#define AD_Load_sw_X_ALL_IO X(AD_Load_sw)
#else
#define AD_Load_sw_X_ALL_IO
#endif // AD_Load_sw_EXISTS && AD_Load_sw_SIG_IN_USE
#if defined(AD_Shunt_EXISTS) && defined(AD_Shunt_SIG_IN_USE)
#define AD_Shunt_X_ALL_IO X(AD_Shunt)
#else
#define AD_Shunt_X_ALL_IO
#endif // AD_Shunt_EXISTS && AD_Shunt_SIG_IN_USE
#if defined(AD_Virtual_Gnd_EXISTS) && defined(AD_Virtual_Gnd_SIG_IN_USE)
#define AD_Virtual_Gnd_X_ALL_IO X(AD_Virtual_Gnd)
#else
#define AD_Virtual_Gnd_X_ALL_IO
#endif // AD_Virtual_Gnd_EXISTS && AD_Virtual_Gnd_SIG_IN_USE
#if defined(BU_C1_EXISTS) && defined(BU_C1_SIG_IN_USE)
#define BU_C1_X_ALL_IO X(BU_C1)
#else
#define BU_C1_X_ALL_IO
#endif // BU_C1_EXISTS && BU_C1_SIG_IN_USE
#if defined(BU_C2_EXISTS) && defined(BU_C2_SIG_IN_USE)
#define BU_C2_X_ALL_IO X(BU_C2)
#else
#define BU_C2_X_ALL_IO
#endif // BU_C2_EXISTS && BU_C2_SIG_IN_USE
#if defined(BU_C3_EXISTS) && defined(BU_C3_SIG_IN_USE)
#define BU_C3_X_ALL_IO X(BU_C3)
#else
#define BU_C3_X_ALL_IO
#endif // BU_C3_EXISTS && BU_C3_SIG_IN_USE
#if defined(BU_C4_EXISTS) && defined(BU_C4_SIG_IN_USE)
#define BU_C4_X_ALL_IO X(BU_C4)
#else
#define BU_C4_X_ALL_IO
#endif // BU_C4_EXISTS && BU_C4_SIG_IN_USE
#if defined(Charge_disconnect_EXISTS) && defined(Charge_disconnect_SIG_IN_USE)
#define Charge_disconnect_X_ALL_IO X(Charge_disconnect)
#else
#define Charge_disconnect_X_ALL_IO
#endif // Charge_disconnect_EXISTS && Charge_disconnect_SIG_IN_USE
#if defined(Charge_Disconnect_Alarm_EXISTS) && defined(Charge_Disconnect_Alarm_SIG_IN_USE)
#define Charge_Disconnect_Alarm_X_ALL_IO X(Charge_Disconnect_Alarm)
#else
#define Charge_Disconnect_Alarm_X_ALL_IO
#endif // Charge_Disconnect_Alarm_EXISTS && Charge_Disconnect_Alarm_SIG_IN_USE
#if defined(CPU_TEMP_EXISTS) && defined(CPU_TEMP_SIG_IN_USE)
#define CPU_TEMP_X_ALL_IO X(CPU_TEMP)
#else
#define CPU_TEMP_X_ALL_IO
#endif // CPU_TEMP_EXISTS && CPU_TEMP_SIG_IN_USE
#if defined(DB01_EXISTS) && defined(DB01_SIG_IN_USE)
#define DB01_X_ALL_IO X(DB01)
#else
#define DB01_X_ALL_IO
#endif // DB01_EXISTS && DB01_SIG_IN_USE
#if defined(DB02_EXISTS) && defined(DB02_SIG_IN_USE)
#define DB02_X_ALL_IO X(DB02)
#else
#define DB02_X_ALL_IO
#endif // DB02_EXISTS && DB02_SIG_IN_USE
#if defined(DB03_EXISTS) && defined(DB03_SIG_IN_USE)
#define DB03_X_ALL_IO X(DB03)
#else
#define DB03_X_ALL_IO
#endif // DB03_EXISTS && DB03_SIG_IN_USE
#if defined(DB04_EXISTS) && defined(DB04_SIG_IN_USE)
#define DB04_X_ALL_IO X(DB04)
#else
#define DB04_X_ALL_IO
#endif // DB04_EXISTS && DB04_SIG_IN_USE
#if defined(DB05_EXISTS) && defined(DB05_SIG_IN_USE)
#define DB05_X_ALL_IO X(DB05)
#else
#define DB05_X_ALL_IO
#endif // DB05_EXISTS && DB05_SIG_IN_USE
#if defined(DB06_EXISTS) && defined(DB06_SIG_IN_USE)
#define DB06_X_ALL_IO X(DB06)
#else
#define DB06_X_ALL_IO
#endif // DB06_EXISTS && DB06_SIG_IN_USE
#if defined(DB07_EXISTS) && defined(DB07_SIG_IN_USE)
#define DB07_X_ALL_IO X(DB07)
#else
#define DB07_X_ALL_IO
#endif // DB07_EXISTS && DB07_SIG_IN_USE
#if defined(DB08_EXISTS) && defined(DB08_SIG_IN_USE)
#define DB08_X_ALL_IO X(DB08)
#else
#define DB08_X_ALL_IO
#endif // DB08_EXISTS && DB08_SIG_IN_USE
#if defined(DIP1_EXISTS) && defined(DIP1_SIG_IN_USE)
#define DIP1_X_ALL_IO X(DIP1)
#else
#define DIP1_X_ALL_IO
#endif // DIP1_EXISTS && DIP1_SIG_IN_USE
#if defined(DIP2_EXISTS) && defined(DIP2_SIG_IN_USE)
#define DIP2_X_ALL_IO X(DIP2)
#else
#define DIP2_X_ALL_IO
#endif // DIP2_EXISTS && DIP2_SIG_IN_USE
#if defined(DIP3_EXISTS) && defined(DIP3_SIG_IN_USE)
#define DIP3_X_ALL_IO X(DIP3)
#else
#define DIP3_X_ALL_IO
#endif // DIP3_EXISTS && DIP3_SIG_IN_USE
#if defined(GPI_3_EXISTS) && defined(GPI_3_SIG_IN_USE)
#define GPI_3_X_ALL_IO X(GPI_3)
#else
#define GPI_3_X_ALL_IO
#endif // GPI_3_EXISTS && GPI_3_SIG_IN_USE
#if defined(GPI_4_EXISTS) && defined(GPI_4_SIG_IN_USE)
#define GPI_4_X_ALL_IO X(GPI_4)
#else
#define GPI_4_X_ALL_IO
#endif // GPI_4_EXISTS && GPI_4_SIG_IN_USE
#if defined(GPO_1_EXISTS) && defined(GPO_1_SIG_IN_USE)
#define GPO_1_X_ALL_IO X(GPO_1)
#else
#define GPO_1_X_ALL_IO
#endif // GPO_1_EXISTS && GPO_1_SIG_IN_USE
#if defined(GPO_2_EXISTS) && defined(GPO_2_SIG_IN_USE)
#define GPO_2_X_ALL_IO X(GPO_2)
#else
#define GPO_2_X_ALL_IO
#endif // GPO_2_EXISTS && GPO_2_SIG_IN_USE
#if defined(GPO_3_EXISTS) && defined(GPO_3_SIG_IN_USE)
#define GPO_3_X_ALL_IO X(GPO_3)
#else
#define GPO_3_X_ALL_IO
#endif // GPO_3_EXISTS && GPO_3_SIG_IN_USE
#if defined(GPO_4_EXISTS) && defined(GPO_4_SIG_IN_USE)
#define GPO_4_X_ALL_IO X(GPO_4)
#else
#define GPO_4_X_ALL_IO
#endif // GPO_4_EXISTS && GPO_4_SIG_IN_USE
#if defined(GPO_Charge_EXISTS) && defined(GPO_Charge_SIG_IN_USE)
#define GPO_Charge_X_ALL_IO X(GPO_Charge)
#else
#define GPO_Charge_X_ALL_IO
#endif // GPO_Charge_EXISTS && GPO_Charge_SIG_IN_USE
#if defined(GPO_Load_EXISTS) && defined(GPO_Load_SIG_IN_USE)
#define GPO_Load_X_ALL_IO X(GPO_Load)
#else
#define GPO_Load_X_ALL_IO
#endif // GPO_Load_EXISTS && GPO_Load_SIG_IN_USE
#if defined(GPO_Load_sw_EXISTS) && defined(GPO_Load_sw_SIG_IN_USE)
#define GPO_Load_sw_X_ALL_IO X(GPO_Load_sw)
#else
#define GPO_Load_sw_X_ALL_IO
#endif // GPO_Load_sw_EXISTS && GPO_Load_sw_SIG_IN_USE
#if defined(LED1_EXISTS) && defined(LED1_SIG_IN_USE)
#define LED1_X_ALL_IO X(LED1)
#else
#define LED1_X_ALL_IO
#endif // LED1_EXISTS && LED1_SIG_IN_USE
#if defined(LED2_EXISTS) && defined(LED2_SIG_IN_USE)
#define LED2_X_ALL_IO X(LED2)
#else
#define LED2_X_ALL_IO
#endif // LED2_EXISTS && LED2_SIG_IN_USE
#if defined(LED3_EXISTS) && defined(LED3_SIG_IN_USE)
#define LED3_X_ALL_IO X(LED3)
#else
#define LED3_X_ALL_IO
#endif // LED3_EXISTS && LED3_SIG_IN_USE
#if defined(LED4_EXISTS) && defined(LED4_SIG_IN_USE)
#define LED4_X_ALL_IO X(LED4)
#else
#define LED4_X_ALL_IO
#endif // LED4_EXISTS && LED4_SIG_IN_USE
#if defined(LED5_EXISTS) && defined(LED5_SIG_IN_USE)
#define LED5_X_ALL_IO X(LED5)
#else
#define LED5_X_ALL_IO
#endif // LED5_EXISTS && LED5_SIG_IN_USE
#if defined(Load_disconnect_EXISTS) && defined(Load_disconnect_SIG_IN_USE)
#define Load_disconnect_X_ALL_IO X(Load_disconnect)
#else
#define Load_disconnect_X_ALL_IO
#endif // Load_disconnect_EXISTS && Load_disconnect_SIG_IN_USE
#if defined(Load_Disconnect_Alarm_EXISTS) && defined(Load_Disconnect_Alarm_SIG_IN_USE)
#define Load_Disconnect_Alarm_X_ALL_IO X(Load_Disconnect_Alarm)
#else
#define Load_Disconnect_Alarm_X_ALL_IO
#endif // Load_Disconnect_Alarm_EXISTS && Load_Disconnect_Alarm_SIG_IN_USE
#if defined(Load_switched_Switch_EXISTS) && defined(Load_switched_Switch_SIG_IN_USE)
#define Load_switched_Switch_X_ALL_IO X(Load_switched_Switch)
#else
#define Load_switched_Switch_X_ALL_IO
#endif // Load_switched_Switch_EXISTS && Load_switched_Switch_SIG_IN_USE
#if defined(Main_On_EXISTS) && defined(Main_On_SIG_IN_USE)
#define Main_On_X_ALL_IO X(Main_On)
#else
#define Main_On_X_ALL_IO
#endif // Main_On_EXISTS && Main_On_SIG_IN_USE
#if defined(Main_Switch_EXISTS) && defined(Main_Switch_SIG_IN_USE)
#define Main_Switch_X_ALL_IO X(Main_Switch)
#else
#define Main_Switch_X_ALL_IO
#endif // Main_Switch_EXISTS && Main_Switch_SIG_IN_USE
#if defined(MP_Batt_U_EXISTS) && defined(MP_Batt_U_SIG_IN_USE)
#define MP_Batt_U_X_ALL_IO X(MP_Batt_U)
#else
#define MP_Batt_U_X_ALL_IO
#endif // MP_Batt_U_EXISTS && MP_Batt_U_SIG_IN_USE
#if defined(MP_C1_EXISTS) && defined(MP_C1_SIG_IN_USE)
#define MP_C1_X_ALL_IO X(MP_C1)
#else
#define MP_C1_X_ALL_IO
#endif // MP_C1_EXISTS && MP_C1_SIG_IN_USE
#if defined(MP_C2_EXISTS) && defined(MP_C2_SIG_IN_USE)
#define MP_C2_X_ALL_IO X(MP_C2)
#else
#define MP_C2_X_ALL_IO
#endif // MP_C2_EXISTS && MP_C2_SIG_IN_USE
#if defined(MP_C3_EXISTS) && defined(MP_C3_SIG_IN_USE)
#define MP_C3_X_ALL_IO X(MP_C3)
#else
#define MP_C3_X_ALL_IO
#endif // MP_C3_EXISTS && MP_C3_SIG_IN_USE
#if defined(MP_C4_EXISTS) && defined(MP_C4_SIG_IN_USE)
#define MP_C4_X_ALL_IO X(MP_C4)
#else
#define MP_C4_X_ALL_IO
#endif // MP_C4_EXISTS && MP_C4_SIG_IN_USE
#if defined(MP_Charge_EXISTS) && defined(MP_Charge_SIG_IN_USE)
#define MP_Charge_X_ALL_IO X(MP_Charge)
#else
#define MP_Charge_X_ALL_IO
#endif // MP_Charge_EXISTS && MP_Charge_SIG_IN_USE
#if defined(MP_Load_sw_U_EXISTS) && defined(MP_Load_sw_U_SIG_IN_USE)
#define MP_Load_sw_U_X_ALL_IO X(MP_Load_sw_U)
#else
#define MP_Load_sw_U_X_ALL_IO
#endif // MP_Load_sw_U_EXISTS && MP_Load_sw_U_SIG_IN_USE
#if defined(MP_Load_U_EXISTS) && defined(MP_Load_U_SIG_IN_USE)
#define MP_Load_U_X_ALL_IO X(MP_Load_U)
#else
#define MP_Load_U_X_ALL_IO
#endif // MP_Load_U_EXISTS && MP_Load_U_SIG_IN_USE
#if defined(MR_Off_EXISTS) && defined(MR_Off_SIG_IN_USE)
#define MR_Off_X_ALL_IO X(MR_Off)
#else
#define MR_Off_X_ALL_IO
#endif // MR_Off_EXISTS && MR_Off_SIG_IN_USE
#if defined(MR_On_EXISTS) && defined(MR_On_SIG_IN_USE)
#define MR_On_X_ALL_IO X(MR_On)
#else
#define MR_On_X_ALL_IO
#endif // MR_On_EXISTS && MR_On_SIG_IN_USE
#if defined(Sub_ON_EXISTS) && defined(Sub_ON_SIG_IN_USE)
#define Sub_ON_X_ALL_IO X(Sub_ON)
#else
#define Sub_ON_X_ALL_IO
#endif // Sub_ON_EXISTS && Sub_ON_SIG_IN_USE
#if defined(Temp_EXISTS) && defined(Temp_SIG_IN_USE)
#define Temp_X_ALL_IO X(Temp)
#else
#define Temp_X_ALL_IO
#endif // Temp_EXISTS && Temp_SIG_IN_USE
#if defined(VE_Bus_BMSChargeDisconnect_EXISTS) && defined(VE_Bus_BMSChargeDisconnect_SIG_IN_USE)
#define VE_Bus_BMSChargeDisconnect_X_ALL_IO X(VE_Bus_BMSChargeDisconnect)
#else
#define VE_Bus_BMSChargeDisconnect_X_ALL_IO
#endif // VE_Bus_BMSChargeDisconnect_EXISTS && VE_Bus_BMSChargeDisconnect_SIG_IN_USE
#if defined(VE_Bus_BMSLoadDisconnect_EXISTS) && defined(VE_Bus_BMSLoadDisconnect_SIG_IN_USE)
#define VE_Bus_BMSLoadDisconnect_X_ALL_IO X(VE_Bus_BMSLoadDisconnect)
#else
#define VE_Bus_BMSLoadDisconnect_X_ALL_IO
#endif // VE_Bus_BMSLoadDisconnect_EXISTS && VE_Bus_BMSLoadDisconnect_SIG_IN_USE
#if defined(VREF_INT_EXISTS) && defined(VREF_INT_SIG_IN_USE)
#define VREF_INT_X_ALL_IO X(VREF_INT)
#else
#define VREF_INT_X_ALL_IO
#endif // VREF_INT_EXISTS && VREF_INT_SIG_IN_USE
#if defined(Vrev3V_EXISTS) && defined(Vrev3V_SIG_IN_USE)
#define Vrev3V_X_ALL_IO X(Vrev3V)
#else
#define Vrev3V_X_ALL_IO
#endif // Vrev3V_EXISTS && Vrev3V_SIG_IN_USE