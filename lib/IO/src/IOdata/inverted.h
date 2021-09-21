/**
 * @file inverted.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief sets all _INVERT Macros to true if set if not to false
 * @version 0.1
 * @date 20.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#ifndef AD_Charge_INVERT
#define AD_Charge_INVERT false
#else
#undef AD_Charge_INVERT
#define AD_Charge_INVERT true
#endif // AD_Charge_INVERT
#ifndef AD_Load_INVERT
#define AD_Load_INVERT false
#else
#undef AD_Load_INVERT
#define AD_Load_INVERT true
#endif // AD_Load_INVERT
#ifndef AD_Load_sw_INVERT
#define AD_Load_sw_INVERT false
#else
#undef AD_Load_sw_INVERT
#define AD_Load_sw_INVERT true
#endif // AD_Load_sw_INVERT
#ifndef AD_Shunt_INVERT
#define AD_Shunt_INVERT false
#else
#undef AD_Shunt_INVERT
#define AD_Shunt_INVERT true
#endif // AD_Shunt_INVERT
#ifndef AD_Virtual_Gnd_INVERT
#define AD_Virtual_Gnd_INVERT false
#else
#undef AD_Virtual_Gnd_INVERT
#define AD_Virtual_Gnd_INVERT true
#endif // AD_Virtual_Gnd_INVERT
#ifndef BU_C1_INVERT
#define BU_C1_INVERT false
#else
#undef BU_C1_INVERT
#define BU_C1_INVERT true
#endif // BU_C1_INVERT
#ifndef BU_C2_INVERT
#define BU_C2_INVERT false
#else
#undef BU_C2_INVERT
#define BU_C2_INVERT true
#endif // BU_C2_INVERT
#ifndef BU_C3_INVERT
#define BU_C3_INVERT false
#else
#undef BU_C3_INVERT
#define BU_C3_INVERT true
#endif // BU_C3_INVERT
#ifndef BU_C4_INVERT
#define BU_C4_INVERT false
#else
#undef BU_C4_INVERT
#define BU_C4_INVERT true
#endif // BU_C4_INVERT
#ifndef Charge_disconnect_INVERT
#define Charge_disconnect_INVERT false
#else
#undef Charge_disconnect_INVERT
#define Charge_disconnect_INVERT true
#endif // Charge_disconnect_INVERT
#ifndef Charge_Disconnect_Alarm_INVERT
#define Charge_Disconnect_Alarm_INVERT false
#else
#undef Charge_Disconnect_Alarm_INVERT
#define Charge_Disconnect_Alarm_INVERT true
#endif // Charge_Disconnect_Alarm_INVERT
#ifndef CPU_TEMP_INVERT
#define CPU_TEMP_INVERT false
#else
#undef CPU_TEMP_INVERT
#define CPU_TEMP_INVERT true
#endif // CPU_TEMP_INVERT
#ifndef DB01_INVERT
#define DB01_INVERT false
#else
#undef DB01_INVERT
#define DB01_INVERT true
#endif // DB01_INVERT
#ifndef DB02_INVERT
#define DB02_INVERT false
#else
#undef DB02_INVERT
#define DB02_INVERT true
#endif // DB02_INVERT
#ifndef DB03_INVERT
#define DB03_INVERT false
#else
#undef DB03_INVERT
#define DB03_INVERT true
#endif // DB03_INVERT
#ifndef DB04_INVERT
#define DB04_INVERT false
#else
#undef DB04_INVERT
#define DB04_INVERT true
#endif // DB04_INVERT
#ifndef DB05_INVERT
#define DB05_INVERT false
#else
#undef DB05_INVERT
#define DB05_INVERT true
#endif // DB05_INVERT
#ifndef DB06_INVERT
#define DB06_INVERT false
#else
#undef DB06_INVERT
#define DB06_INVERT true
#endif // DB06_INVERT
#ifndef DB07_INVERT
#define DB07_INVERT false
#else
#undef DB07_INVERT
#define DB07_INVERT true
#endif // DB07_INVERT
#ifndef DB08_INVERT
#define DB08_INVERT false
#else
#undef DB08_INVERT
#define DB08_INVERT true
#endif // DB08_INVERT
#ifndef DIP1_INVERT
#define DIP1_INVERT false
#else
#undef DIP1_INVERT
#define DIP1_INVERT true
#endif // DIP1_INVERT
#ifndef DIP2_INVERT
#define DIP2_INVERT false
#else
#undef DIP2_INVERT
#define DIP2_INVERT true
#endif // DIP2_INVERT
#ifndef DIP3_INVERT
#define DIP3_INVERT false
#else
#undef DIP3_INVERT
#define DIP3_INVERT true
#endif // DIP3_INVERT
#ifndef GPI_3_INVERT
#define GPI_3_INVERT false
#else
#undef GPI_3_INVERT
#define GPI_3_INVERT true
#endif // GPI_3_INVERT
#ifndef GPI_4_INVERT
#define GPI_4_INVERT false
#else
#undef GPI_4_INVERT
#define GPI_4_INVERT true
#endif // GPI_4_INVERT
#ifndef GPO_1_INVERT
#define GPO_1_INVERT false
#else
#undef GPO_1_INVERT
#define GPO_1_INVERT true
#endif // GPO_1_INVERT
#ifndef GPO_2_INVERT
#define GPO_2_INVERT false
#else
#undef GPO_2_INVERT
#define GPO_2_INVERT true
#endif // GPO_2_INVERT
#ifndef GPO_3_INVERT
#define GPO_3_INVERT false
#else
#undef GPO_3_INVERT
#define GPO_3_INVERT true
#endif // GPO_3_INVERT
#ifndef GPO_4_INVERT
#define GPO_4_INVERT false
#else
#undef GPO_4_INVERT
#define GPO_4_INVERT true
#endif // GPO_4_INVERT
#ifndef GPO_Charge_INVERT
#define GPO_Charge_INVERT false
#else
#undef GPO_Charge_INVERT
#define GPO_Charge_INVERT true
#endif // GPO_Charge_INVERT
#ifndef GPO_Load_INVERT
#define GPO_Load_INVERT false
#else
#undef GPO_Load_INVERT
#define GPO_Load_INVERT true
#endif // GPO_Load_INVERT
#ifndef GPO_Load_sw_INVERT
#define GPO_Load_sw_INVERT false
#else
#undef GPO_Load_sw_INVERT
#define GPO_Load_sw_INVERT true
#endif // GPO_Load_sw_INVERT
#ifndef LED1_INVERT
#define LED1_INVERT false
#else
#undef LED1_INVERT
#define LED1_INVERT true
#endif // LED1_INVERT
#ifndef LED2_INVERT
#define LED2_INVERT false
#else
#undef LED2_INVERT
#define LED2_INVERT true
#endif // LED2_INVERT
#ifndef LED3_INVERT
#define LED3_INVERT false
#else
#undef LED3_INVERT
#define LED3_INVERT true
#endif // LED3_INVERT
#ifndef LED4_INVERT
#define LED4_INVERT false
#else
#undef LED4_INVERT
#define LED4_INVERT true
#endif // LED4_INVERT
#ifndef LED5_INVERT
#define LED5_INVERT false
#else
#undef LED5_INVERT
#define LED5_INVERT true
#endif // LED5_INVERT
#ifndef Load_disconnect_INVERT
#define Load_disconnect_INVERT false
#else
#undef Load_disconnect_INVERT
#define Load_disconnect_INVERT true
#endif // Load_disconnect_INVERT
#ifndef Load_Disconnect_Alarm_INVERT
#define Load_Disconnect_Alarm_INVERT false
#else
#undef Load_Disconnect_Alarm_INVERT
#define Load_Disconnect_Alarm_INVERT true
#endif // Load_Disconnect_Alarm_INVERT
#ifndef Load_switched_Switch_INVERT
#define Load_switched_Switch_INVERT false
#else
#undef Load_switched_Switch_INVERT
#define Load_switched_Switch_INVERT true
#endif // Load_switched_Switch_INVERT
#ifndef Main_On_INVERT
#define Main_On_INVERT false
#else
#undef Main_On_INVERT
#define Main_On_INVERT true
#endif // Main_On_INVERT
#ifndef Main_Switch_INVERT
#define Main_Switch_INVERT false
#else
#undef Main_Switch_INVERT
#define Main_Switch_INVERT true
#endif // Main_Switch_INVERT
#ifndef MP_Batt_U_INVERT
#define MP_Batt_U_INVERT false
#else
#undef MP_Batt_U_INVERT
#define MP_Batt_U_INVERT true
#endif // MP_Batt_U_INVERT
#ifndef MP_C1_INVERT
#define MP_C1_INVERT false
#else
#undef MP_C1_INVERT
#define MP_C1_INVERT true
#endif // MP_C1_INVERT
#ifndef MP_C2_INVERT
#define MP_C2_INVERT false
#else
#undef MP_C2_INVERT
#define MP_C2_INVERT true
#endif // MP_C2_INVERT
#ifndef MP_C3_INVERT
#define MP_C3_INVERT false
#else
#undef MP_C3_INVERT
#define MP_C3_INVERT true
#endif // MP_C3_INVERT
#ifndef MP_C4_INVERT
#define MP_C4_INVERT false
#else
#undef MP_C4_INVERT
#define MP_C4_INVERT true
#endif // MP_C4_INVERT
#ifndef MP_Charge_INVERT
#define MP_Charge_INVERT false
#else
#undef MP_Charge_INVERT
#define MP_Charge_INVERT true
#endif // MP_Charge_INVERT
#ifndef MP_Load_sw_U_INVERT
#define MP_Load_sw_U_INVERT false
#else
#undef MP_Load_sw_U_INVERT
#define MP_Load_sw_U_INVERT true
#endif // MP_Load_sw_U_INVERT
#ifndef MP_Load_U_INVERT
#define MP_Load_U_INVERT false
#else
#undef MP_Load_U_INVERT
#define MP_Load_U_INVERT true
#endif // MP_Load_U_INVERT
#ifndef MR_Off_INVERT
#define MR_Off_INVERT false
#else
#undef MR_Off_INVERT
#define MR_Off_INVERT true
#endif // MR_Off_INVERT
#ifndef MR_On_INVERT
#define MR_On_INVERT false
#else
#undef MR_On_INVERT
#define MR_On_INVERT true
#endif // MR_On_INVERT
#ifndef Sub_ON_INVERT
#define Sub_ON_INVERT false
#else
#undef Sub_ON_INVERT
#define Sub_ON_INVERT true
#endif // Sub_ON_INVERT
#ifndef Temp_INVERT
#define Temp_INVERT false
#else
#undef Temp_INVERT
#define Temp_INVERT true
#endif // Temp_INVERT
#ifndef VE_Bus_BMSChargeDisconnect_INVERT
#define VE_Bus_BMSChargeDisconnect_INVERT false
#else
#undef VE_Bus_BMSChargeDisconnect_INVERT
#define VE_Bus_BMSChargeDisconnect_INVERT true
#endif // VE_Bus_BMSChargeDisconnect_INVERT
#ifndef VE_Bus_BMSLoadDisconnect_INVERT
#define VE_Bus_BMSLoadDisconnect_INVERT false
#else
#undef VE_Bus_BMSLoadDisconnect_INVERT
#define VE_Bus_BMSLoadDisconnect_INVERT true
#endif // VE_Bus_BMSLoadDisconnect_INVERT
#ifndef VREF_INT_INVERT
#define VREF_INT_INVERT false
#else
#undef VREF_INT_INVERT
#define VREF_INT_INVERT true
#endif // VREF_INT_INVERT
#ifndef Vrev3V_INVERT
#define Vrev3V_INVERT false
#else
#undef Vrev3V_INVERT
#define Vrev3V_INVERT true
#endif // Vrev3V_INVERT
