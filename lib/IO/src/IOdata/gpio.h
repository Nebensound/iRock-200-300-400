/**
 * @file gpio.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief sets all _GPIO Macros to true if set if not to false
 * @version 0.1
 * @date 20.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */
#pragma once

#ifndef AD_Charge_GPIO
#define AD_Charge_GPIO false
#else
#undef AD_Charge_GPIO
#define AD_Charge_GPIO true
#endif // AD_Charge_GPIO
#ifndef AD_Load_GPIO
#define AD_Load_GPIO false
#else
#undef AD_Load_GPIO
#define AD_Load_GPIO true
#endif // AD_Load_GPIO
#ifndef AD_Load_sw_GPIO
#define AD_Load_sw_GPIO false
#else
#undef AD_Load_sw_GPIO
#define AD_Load_sw_GPIO true
#endif // AD_Load_sw_GPIO
#ifndef AD_Shunt_GPIO
#define AD_Shunt_GPIO false
#else
#undef AD_Shunt_GPIO
#define AD_Shunt_GPIO true
#endif // AD_Shunt_GPIO
#ifndef AD_Virtual_Gnd_GPIO
#define AD_Virtual_Gnd_GPIO false
#else
#undef AD_Virtual_Gnd_GPIO
#define AD_Virtual_Gnd_GPIO true
#endif // AD_Virtual_Gnd_GPIO
#ifndef BU_C1_GPIO
#define BU_C1_GPIO false
#else
#undef BU_C1_GPIO
#define BU_C1_GPIO true
#endif // BU_C1_GPIO
#ifndef BU_C2_GPIO
#define BU_C2_GPIO false
#else
#undef BU_C2_GPIO
#define BU_C2_GPIO true
#endif // BU_C2_GPIO
#ifndef BU_C3_GPIO
#define BU_C3_GPIO false
#else
#undef BU_C3_GPIO
#define BU_C3_GPIO true
#endif // BU_C3_GPIO
#ifndef BU_C4_GPIO
#define BU_C4_GPIO false
#else
#undef BU_C4_GPIO
#define BU_C4_GPIO true
#endif // BU_C4_GPIO
#ifndef Charge_disconnect_GPIO
#define Charge_disconnect_GPIO false
#else
#undef Charge_disconnect_GPIO
#define Charge_disconnect_GPIO true
#endif // Charge_disconnect_GPIO
#ifndef Charge_Disconnect_Alarm_GPIO
#define Charge_Disconnect_Alarm_GPIO false
#else
#undef Charge_Disconnect_Alarm_GPIO
#define Charge_Disconnect_Alarm_GPIO true
#endif // Charge_Disconnect_Alarm_GPIO
#ifndef CPU_TEMP_GPIO
#define CPU_TEMP_GPIO false
#else
#undef CPU_TEMP_GPIO
#define CPU_TEMP_GPIO true
#endif // CPU_TEMP_GPIO
#ifndef DB01_GPIO
#define DB01_GPIO false
#else
#undef DB01_GPIO
#define DB01_GPIO true
#endif // DB01_GPIO
#ifndef DB02_GPIO
#define DB02_GPIO false
#else
#undef DB02_GPIO
#define DB02_GPIO true
#endif // DB02_GPIO
#ifndef DB03_GPIO
#define DB03_GPIO false
#else
#undef DB03_GPIO
#define DB03_GPIO true
#endif // DB03_GPIO
#ifndef DB04_GPIO
#define DB04_GPIO false
#else
#undef DB04_GPIO
#define DB04_GPIO true
#endif // DB04_GPIO
#ifndef DB05_GPIO
#define DB05_GPIO false
#else
#undef DB05_GPIO
#define DB05_GPIO true
#endif // DB05_GPIO
#ifndef DB06_GPIO
#define DB06_GPIO false
#else
#undef DB06_GPIO
#define DB06_GPIO true
#endif // DB06_GPIO
#ifndef DB07_GPIO
#define DB07_GPIO false
#else
#undef DB07_GPIO
#define DB07_GPIO true
#endif // DB07_GPIO
#ifndef DB08_GPIO
#define DB08_GPIO false
#else
#undef DB08_GPIO
#define DB08_GPIO true
#endif // DB08_GPIO
#ifndef DIP1_GPIO
#define DIP1_GPIO false
#else
#undef DIP1_GPIO
#define DIP1_GPIO true
#endif // DIP1_GPIO
#ifndef DIP2_GPIO
#define DIP2_GPIO false
#else
#undef DIP2_GPIO
#define DIP2_GPIO true
#endif // DIP2_GPIO
#ifndef DIP3_GPIO
#define DIP3_GPIO false
#else
#undef DIP3_GPIO
#define DIP3_GPIO true
#endif // DIP3_GPIO
#ifndef GPI_3_GPIO
#define GPI_3_GPIO false
#else
#undef GPI_3_GPIO
#define GPI_3_GPIO true
#endif // GPI_3_GPIO
#ifndef GPI_4_GPIO
#define GPI_4_GPIO false
#else
#undef GPI_4_GPIO
#define GPI_4_GPIO true
#endif // GPI_4_GPIO
#ifndef GPO_1_GPIO
#define GPO_1_GPIO false
#else
#undef GPO_1_GPIO
#define GPO_1_GPIO true
#endif // GPO_1_GPIO
#ifndef GPO_2_GPIO
#define GPO_2_GPIO false
#else
#undef GPO_2_GPIO
#define GPO_2_GPIO true
#endif // GPO_2_GPIO
#ifndef GPO_3_GPIO
#define GPO_3_GPIO false
#else
#undef GPO_3_GPIO
#define GPO_3_GPIO true
#endif // GPO_3_GPIO
#ifndef GPO_4_GPIO
#define GPO_4_GPIO false
#else
#undef GPO_4_GPIO
#define GPO_4_GPIO true
#endif // GPO_4_GPIO
#ifndef GPO_Charge_GPIO
#define GPO_Charge_GPIO false
#else
#undef GPO_Charge_GPIO
#define GPO_Charge_GPIO true
#endif // GPO_Charge_GPIO
#ifndef GPO_Load_GPIO
#define GPO_Load_GPIO false
#else
#undef GPO_Load_GPIO
#define GPO_Load_GPIO true
#endif // GPO_Load_GPIO
#ifndef GPO_Load_sw_GPIO
#define GPO_Load_sw_GPIO false
#else
#undef GPO_Load_sw_GPIO
#define GPO_Load_sw_GPIO true
#endif // GPO_Load_sw_GPIO
#ifndef LED1_GPIO
#define LED1_GPIO false
#else
#undef LED1_GPIO
#define LED1_GPIO true
#endif // LED1_GPIO
#ifndef LED2_GPIO
#define LED2_GPIO false
#else
#undef LED2_GPIO
#define LED2_GPIO true
#endif // LED2_GPIO
#ifndef LED3_GPIO
#define LED3_GPIO false
#else
#undef LED3_GPIO
#define LED3_GPIO true
#endif // LED3_GPIO
#ifndef LED4_GPIO
#define LED4_GPIO false
#else
#undef LED4_GPIO
#define LED4_GPIO true
#endif // LED4_GPIO
#ifndef LED5_GPIO
#define LED5_GPIO false
#else
#undef LED5_GPIO
#define LED5_GPIO true
#endif // LED5_GPIO
#ifndef Load_disconnect_GPIO
#define Load_disconnect_GPIO false
#else
#undef Load_disconnect_GPIO
#define Load_disconnect_GPIO true
#endif // Load_disconnect_GPIO
#ifndef Load_Disconnect_Alarm_GPIO
#define Load_Disconnect_Alarm_GPIO false
#else
#undef Load_Disconnect_Alarm_GPIO
#define Load_Disconnect_Alarm_GPIO true
#endif // Load_Disconnect_Alarm_GPIO
#ifndef Load_switched_Switch_GPIO
#define Load_switched_Switch_GPIO false
#else
#undef Load_switched_Switch_GPIO
#define Load_switched_Switch_GPIO true
#endif // Load_switched_Switch_GPIO
#ifndef Main_On_GPIO
#define Main_On_GPIO false
#else
#undef Main_On_GPIO
#define Main_On_GPIO true
#endif // Main_On_GPIO
#ifndef Main_Switch_GPIO
#define Main_Switch_GPIO false
#else
#undef Main_Switch_GPIO
#define Main_Switch_GPIO true
#endif // Main_Switch_GPIO
#ifndef MP_Batt_U_GPIO
#define MP_Batt_U_GPIO false
#else
#undef MP_Batt_U_GPIO
#define MP_Batt_U_GPIO true
#endif // MP_Batt_U_GPIO
#ifndef MP_C1_GPIO
#define MP_C1_GPIO false
#else
#undef MP_C1_GPIO
#define MP_C1_GPIO true
#endif // MP_C1_GPIO
#ifndef MP_C2_GPIO
#define MP_C2_GPIO false
#else
#undef MP_C2_GPIO
#define MP_C2_GPIO true
#endif // MP_C2_GPIO
#ifndef MP_C3_GPIO
#define MP_C3_GPIO false
#else
#undef MP_C3_GPIO
#define MP_C3_GPIO true
#endif // MP_C3_GPIO
#ifndef MP_C4_GPIO
#define MP_C4_GPIO false
#else
#undef MP_C4_GPIO
#define MP_C4_GPIO true
#endif // MP_C4_GPIO
#ifndef MP_Charge_GPIO
#define MP_Charge_GPIO false
#else
#undef MP_Charge_GPIO
#define MP_Charge_GPIO true
#endif // MP_Charge_GPIO
#ifndef MP_Load_sw_U_GPIO
#define MP_Load_sw_U_GPIO false
#else
#undef MP_Load_sw_U_GPIO
#define MP_Load_sw_U_GPIO true
#endif // MP_Load_sw_U_GPIO
#ifndef MP_Load_U_GPIO
#define MP_Load_U_GPIO false
#else
#undef MP_Load_U_GPIO
#define MP_Load_U_GPIO true
#endif // MP_Load_U_GPIO
#ifndef MR_Off_GPIO
#define MR_Off_GPIO false
#else
#undef MR_Off_GPIO
#define MR_Off_GPIO true
#endif // MR_Off_GPIO
#ifndef MR_On_GPIO
#define MR_On_GPIO false
#else
#undef MR_On_GPIO
#define MR_On_GPIO true
#endif // MR_On_GPIO
#ifndef Sub_ON_GPIO
#define Sub_ON_GPIO false
#else
#undef Sub_ON_GPIO
#define Sub_ON_GPIO true
#endif // Sub_ON_GPIO
#ifndef Temp_GPIO
#define Temp_GPIO false
#else
#undef Temp_GPIO
#define Temp_GPIO true
#endif // Temp_GPIO
#ifndef VE_Bus_BMSChargeDisconnect_GPIO
#define VE_Bus_BMSChargeDisconnect_GPIO false
#else
#undef VE_Bus_BMSChargeDisconnect_GPIO
#define VE_Bus_BMSChargeDisconnect_GPIO true
#endif // VE_Bus_BMSChargeDisconnect_GPIO
#ifndef VE_Bus_BMSLoadDisconnect_GPIO
#define VE_Bus_BMSLoadDisconnect_GPIO false
#else
#undef VE_Bus_BMSLoadDisconnect_GPIO
#define VE_Bus_BMSLoadDisconnect_GPIO true
#endif // VE_Bus_BMSLoadDisconnect_GPIO
#ifndef VREF_INT_GPIO
#define VREF_INT_GPIO false
#else
#undef VREF_INT_GPIO
#define VREF_INT_GPIO true
#endif // VREF_INT_GPIO
#ifndef Vrev3V_GPIO
#define Vrev3V_GPIO false
#else
#undef Vrev3V_GPIO
#define Vrev3V_GPIO true
#endif // Vrev3V_GPIO
