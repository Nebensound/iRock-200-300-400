#define DIGETS4

#ifndef GENERAL_H
#define GENERAL_H
#include <Arduino.h>

#define VREF_INT_EXTERN PNUM_NOT_DEFINED

// Macro to mor easyly define scales
#define SCALE(X1, Y1, X2, Y2, digets, expand) \
    ((X1)*digets) / expand, ((Y1)*digets) / expand, ((X2)*digets) / expand, ((Y2)*digets) / expand
// defining missing variables for AD_Charge
/* #ifndef AD_Charge_EXISTS
#define AD_Charge_EXISTS false
#endif // AD_Charge_EXISTS */
#ifndef AD_Charge_PIN
#define AD_Charge_PIN PNUM_NOT_DEFINED
#endif // AD_Charge_PIN
#ifndef AD_Charge_INVERT
#define AD_Charge_INVERT NULL
#endif // AD_Charge_INVERT
#ifndef AD_Charge_TYPE
#define AD_Charge_TYPE INPUT
#endif // AD_Charge_TYPE
#ifndef AD_Charge_GAIN
#define AD_Charge_GAIN NULL
#endif // AD_Charge_GAIN

// defining missing variables for AD_Load
/* #ifndef AD_Load_EXISTS
#define AD_Load_EXISTS false
#endif // AD_Load_EXISTS */
#ifndef AD_Load_PIN
#define AD_Load_PIN PNUM_NOT_DEFINED
#endif // AD_Load_PIN
#ifndef AD_Load_INVERT
#define AD_Load_INVERT NULL
#endif // AD_Load_INVERT
#ifndef AD_Load_TYPE
#define AD_Load_TYPE INPUT
#endif // AD_Load_TYPE
#ifndef AD_Load_GAIN
#define AD_Load_GAIN NULL
#endif // AD_Load_GAIN

// defining missing variables for AD_Load_sw
/* #ifndef AD_Load_sw_EXISTS
#define AD_Load_sw_EXISTS false
#endif // AD_Load_sw_EXISTS */
#ifndef AD_Load_sw_PIN
#define AD_Load_sw_PIN PNUM_NOT_DEFINED
#endif // AD_Load_sw_PIN
#ifndef AD_Load_sw_INVERT
#define AD_Load_sw_INVERT NULL
#endif // AD_Load_sw_INVERT
#ifndef AD_Load_sw_TYPE
#define AD_Load_sw_TYPE INPUT
#endif // AD_Load_sw_TYPE
#ifndef AD_Load_sw_GAIN
#define AD_Load_sw_GAIN NULL
#endif // AD_Load_sw_GAIN

// defining missing variables for AD_Shunt
/* #ifndef AD_Shunt_EXISTS
#define AD_Shunt_EXISTS false
#endif // AD_Shunt_EXISTS */
#ifndef AD_Shunt_PIN
#define AD_Shunt_PIN PNUM_NOT_DEFINED
#endif // AD_Shunt_PIN
#ifndef AD_Shunt_INVERT
#define AD_Shunt_INVERT NULL
#endif // AD_Shunt_INVERT
#ifndef AD_Shunt_TYPE
#define AD_Shunt_TYPE INPUT
#endif // AD_Shunt_TYPE
#ifndef AD_Shunt_GAIN
#define AD_Shunt_GAIN NULL
#endif // AD_Shunt_GAIN

// defining missing variables for AD_Virtual_Gnd
/* #ifndef AD_Virtual_Gnd_EXISTS
#define AD_Virtual_Gnd_EXISTS false
#endif // AD_Virtual_Gnd_EXISTS */
#ifndef AD_Virtual_Gnd_PIN
#define AD_Virtual_Gnd_PIN PNUM_NOT_DEFINED
#endif // AD_Virtual_Gnd_PIN
#ifndef AD_Virtual_Gnd_INVERT
#define AD_Virtual_Gnd_INVERT NULL
#endif // AD_Virtual_Gnd_INVERT
#ifndef AD_Virtual_Gnd_TYPE
#define AD_Virtual_Gnd_TYPE INPUT
#endif // AD_Virtual_Gnd_TYPE
#ifndef AD_Virtual_Gnd_GAIN
#define AD_Virtual_Gnd_GAIN NULL
#endif // AD_Virtual_Gnd_GAIN

// defining missing variables for CPU_TEMP
/* #ifndef CPU_TEMP_EXISTS
#define CPU_TEMP_EXISTS false
#endif // CPU_TEMP_EXISTS */
#ifndef CPU_TEMP_PIN
#define CPU_TEMP_PIN PNUM_NOT_DEFINED
#endif // CPU_TEMP_PIN
#ifndef CPU_TEMP_INVERT
#define CPU_TEMP_INVERT NULL
#endif // CPU_TEMP_INVERT
#ifndef CPU_TEMP_TYPE
#define CPU_TEMP_TYPE INPUT
#endif // CPU_TEMP_TYPE
#ifndef CPU_TEMP_GAIN
#define CPU_TEMP_GAIN NULL
#endif // CPU_TEMP_GAIN

// defining missing variables for MP_Batt_U
/* #ifndef MP_Batt_U_EXISTS
#define MP_Batt_U_EXISTS false
#endif // MP_Batt_U_EXISTS */
#ifndef MP_Batt_U_PIN
#define MP_Batt_U_PIN PNUM_NOT_DEFINED
#endif // MP_Batt_U_PIN
#ifndef MP_Batt_U_INVERT
#define MP_Batt_U_INVERT NULL
#endif // MP_Batt_U_INVERT
#ifndef MP_Batt_U_TYPE
#define MP_Batt_U_TYPE INPUT
#endif // MP_Batt_U_TYPE
#ifndef MP_Batt_U_GAIN
#define MP_Batt_U_GAIN NULL
#endif // MP_Batt_U_GAIN

// defining missing variables for MP_C1
/* #ifndef MP_C1_EXISTS
#define MP_C1_EXISTS false
#endif // MP_C1_EXISTS */
#ifndef MP_C1_PIN
#define MP_C1_PIN PNUM_NOT_DEFINED
#endif // MP_C1_PIN
#ifndef MP_C1_INVERT
#define MP_C1_INVERT NULL
#endif // MP_C1_INVERT
#ifndef MP_C1_TYPE
#define MP_C1_TYPE INPUT
#endif // MP_C1_TYPE
#ifndef MP_C1_GAIN
#define MP_C1_GAIN NULL
#endif // MP_C1_GAIN

// defining missing variables for MP_C2
/* #ifndef MP_C2_EXISTS
#define MP_C2_EXISTS false
#endif // MP_C2_EXISTS */
#ifndef MP_C2_PIN
#define MP_C2_PIN PNUM_NOT_DEFINED
#endif // MP_C2_PIN
#ifndef MP_C2_INVERT
#define MP_C2_INVERT NULL
#endif // MP_C2_INVERT
#ifndef MP_C2_TYPE
#define MP_C2_TYPE INPUT
#endif // MP_C2_TYPE
#ifndef MP_C2_GAIN
#define MP_C2_GAIN NULL
#endif // MP_C2_GAIN

// defining missing variables for MP_C3
/* #ifndef MP_C3_EXISTS
#define MP_C3_EXISTS false
#endif // MP_C3_EXISTS */
#ifndef MP_C3_PIN
#define MP_C3_PIN PNUM_NOT_DEFINED
#endif // MP_C3_PIN
#ifndef MP_C3_INVERT
#define MP_C3_INVERT NULL
#endif // MP_C3_INVERT
#ifndef MP_C3_TYPE
#define MP_C3_TYPE INPUT
#endif // MP_C3_TYPE
#ifndef MP_C3_GAIN
#define MP_C3_GAIN NULL
#endif // MP_C3_GAIN

// defining missing variables for MP_C4
/* #ifndef MP_C4_EXISTS
#define MP_C4_EXISTS false
#endif // MP_C4_EXISTS */
#ifndef MP_C4_PIN
#define MP_C4_PIN PNUM_NOT_DEFINED
#endif // MP_C4_PIN
#ifndef MP_C4_INVERT
#define MP_C4_INVERT NULL
#endif // MP_C4_INVERT
#ifndef MP_C4_TYPE
#define MP_C4_TYPE INPUT
#endif // MP_C4_TYPE
#ifndef MP_C4_GAIN
#define MP_C4_GAIN NULL
#endif // MP_C4_GAIN

// defining missing variables for MP_Charge
/* #ifndef MP_Charge_EXISTS
#define MP_Charge_EXISTS false
#endif // MP_Charge_EXISTS */
#ifndef MP_Charge_PIN
#define MP_Charge_PIN PNUM_NOT_DEFINED
#endif // MP_Charge_PIN
#ifndef MP_Charge_INVERT
#define MP_Charge_INVERT NULL
#endif // MP_Charge_INVERT
#ifndef MP_Charge_TYPE
#define MP_Charge_TYPE INPUT
#endif // MP_Charge_TYPE
#ifndef MP_Charge_GAIN
#define MP_Charge_GAIN NULL
#endif // MP_Charge_GAIN

// defining missing variables for MP_Load_sw_U
/* #ifndef MP_Load_sw_U_EXISTS
#define MP_Load_sw_U_EXISTS false
#endif // MP_Load_sw_U_EXISTS */
#ifndef MP_Load_sw_U_PIN
#define MP_Load_sw_U_PIN PNUM_NOT_DEFINED
#endif // MP_Load_sw_U_PIN
#ifndef MP_Load_sw_U_INVERT
#define MP_Load_sw_U_INVERT NULL
#endif // MP_Load_sw_U_INVERT
#ifndef MP_Load_sw_U_TYPE
#define MP_Load_sw_U_TYPE INPUT
#endif // MP_Load_sw_U_TYPE
#ifndef MP_Load_sw_U_GAIN
#define MP_Load_sw_U_GAIN NULL
#endif // MP_Load_sw_U_GAIN

// defining missing variables for MP_Load_U
/* #ifndef MP_Load_U_EXISTS
#define MP_Load_U_EXISTS false
#endif // MP_Load_U_EXISTS */
#ifndef MP_Load_U_PIN
#define MP_Load_U_PIN PNUM_NOT_DEFINED
#endif // MP_Load_U_PIN
#ifndef MP_Load_U_INVERT
#define MP_Load_U_INVERT NULL
#endif // MP_Load_U_INVERT
#ifndef MP_Load_U_TYPE
#define MP_Load_U_TYPE INPUT
#endif // MP_Load_U_TYPE
#ifndef MP_Load_U_GAIN
#define MP_Load_U_GAIN NULL
#endif // MP_Load_U_GAIN

// defining missing variables for VREF_INT
/* #ifndef VREF_INT_EXISTS
#define VREF_INT_EXISTS false
#endif // VREF_INT_EXISTS */
#ifndef VREF_INT_PIN
#define VREF_INT_PIN PNUM_NOT_DEFINED
#endif // VREF_INT_PIN
#ifndef VREF_INT_INVERT
#define VREF_INT_INVERT NULL
#endif // VREF_INT_INVERT
#ifndef VREF_INT_TYPE
#define VREF_INT_TYPE INPUT
#endif // VREF_INT_TYPE
#ifndef VREF_INT_GAIN
#define VREF_INT_GAIN NULL
#endif // VREF_INT_GAIN

// defining missing variables for Load_switched_Switch
/* #ifndef Load_switched_Switch_EXISTS
#define Load_switched_Switch_EXISTS false
#endif // Load_switched_Switch_EXISTS */
#ifndef Load_switched_Switch_PIN
#define Load_switched_Switch_PIN PNUM_NOT_DEFINED
#endif // Load_switched_Switch_PIN
#ifndef Load_switched_Switch_INVERT
#define Load_switched_Switch_INVERT NULL
#endif // Load_switched_Switch_INVERT
#ifndef Load_switched_Switch_TYPE
#define Load_switched_Switch_TYPE INPUT
#endif // Load_switched_Switch_TYPE
#ifndef Load_switched_Switch_GAIN
#define Load_switched_Switch_GAIN NULL
#endif // Load_switched_Switch_GAIN

// defining missing variables for Main_Switch
/* #ifndef Main_Switch_EXISTS
#define Main_Switch_EXISTS false
#endif // Main_Switch_EXISTS */
#ifndef Main_Switch_PIN
#define Main_Switch_PIN PNUM_NOT_DEFINED
#endif // Main_Switch_PIN
#ifndef Main_Switch_INVERT
#define Main_Switch_INVERT NULL
#endif // Main_Switch_INVERT
#ifndef Main_Switch_TYPE
#define Main_Switch_TYPE INPUT
#endif // Main_Switch_TYPE
#ifndef Main_Switch_GAIN
#define Main_Switch_GAIN NULL
#endif // Main_Switch_GAIN

// defining missing variables for DIP1
/* #ifndef DIP1_EXISTS
#define DIP1_EXISTS false
#endif // DIP1_EXISTS */
#ifndef DIP1_PIN
#define DIP1_PIN PNUM_NOT_DEFINED
#endif // DIP1_PIN
#ifndef DIP1_INVERT
#define DIP1_INVERT NULL
#endif // DIP1_INVERT
#ifndef DIP1_TYPE
#define DIP1_TYPE INPUT
#endif // DIP1_TYPE
#ifndef DIP1_GAIN
#define DIP1_GAIN NULL
#endif // DIP1_GAIN

// defining missing variables for DIP2
/* #ifndef DIP2_EXISTS
#define DIP2_EXISTS false
#endif // DIP2_EXISTS */
#ifndef DIP2_PIN
#define DIP2_PIN PNUM_NOT_DEFINED
#endif // DIP2_PIN
#ifndef DIP2_INVERT
#define DIP2_INVERT NULL
#endif // DIP2_INVERT
#ifndef DIP2_TYPE
#define DIP2_TYPE INPUT
#endif // DIP2_TYPE
#ifndef DIP2_GAIN
#define DIP2_GAIN NULL
#endif // DIP2_GAIN

// defining missing variables for DIP3
/* #ifndef DIP3_EXISTS
#define DIP3_EXISTS false
#endif // DIP3_EXISTS */
#ifndef DIP3_PIN
#define DIP3_PIN PNUM_NOT_DEFINED
#endif // DIP3_PIN
#ifndef DIP3_INVERT
#define DIP3_INVERT NULL
#endif // DIP3_INVERT
#ifndef DIP3_TYPE
#define DIP3_TYPE INPUT
#endif // DIP3_TYPE
#ifndef DIP3_GAIN
#define DIP3_GAIN NULL
#endif // DIP3_GAIN

// defining missing variables for Temp
/* #ifndef Temp_EXISTS
#define Temp_EXISTS false
#endif // Temp_EXISTS */
#ifndef Temp_PIN
#define Temp_PIN PNUM_NOT_DEFINED
#endif // Temp_PIN
#ifndef Temp_INVERT
#define Temp_INVERT NULL
#endif // Temp_INVERT
#ifndef Temp_TYPE
#define Temp_TYPE INPUT
#endif // Temp_TYPE
#ifndef Temp_GAIN
#define Temp_GAIN NULL
#endif // Temp_GAIN

// defining missing variables for DB01
/* #ifndef DB01_EXISTS
#define DB01_EXISTS false
#endif // DB01_EXISTS */
#ifndef DB01_PIN
#define DB01_PIN PNUM_NOT_DEFINED
#endif // DB01_PIN
#ifndef DB01_INVERT
#define DB01_INVERT NULL
#endif // DB01_INVERT
#ifndef DB01_TYPE
#define DB01_TYPE INPUT
#endif // DB01_TYPE
#ifndef DB01_GAIN
#define DB01_GAIN NULL
#endif // DB01_GAIN

// defining missing variables for DB02
/* #ifndef DB02_EXISTS
#define DB02_EXISTS false
#endif // DB02_EXISTS */
#ifndef DB02_PIN
#define DB02_PIN PNUM_NOT_DEFINED
#endif // DB02_PIN
#ifndef DB02_INVERT
#define DB02_INVERT NULL
#endif // DB02_INVERT
#ifndef DB02_TYPE
#define DB02_TYPE INPUT
#endif // DB02_TYPE
#ifndef DB02_GAIN
#define DB02_GAIN NULL
#endif // DB02_GAIN

// defining missing variables for DB03
/* #ifndef DB03_EXISTS
#define DB03_EXISTS false
#endif // DB03_EXISTS */
#ifndef DB03_PIN
#define DB03_PIN PNUM_NOT_DEFINED
#endif // DB03_PIN
#ifndef DB03_INVERT
#define DB03_INVERT NULL
#endif // DB03_INVERT
#ifndef DB03_TYPE
#define DB03_TYPE INPUT
#endif // DB03_TYPE
#ifndef DB03_GAIN
#define DB03_GAIN NULL
#endif // DB03_GAIN

// defining missing variables for DB04
/* #ifndef DB04_EXISTS
#define DB04_EXISTS false
#endif // DB04_EXISTS */
#ifndef DB04_PIN
#define DB04_PIN PNUM_NOT_DEFINED
#endif // DB04_PIN
#ifndef DB04_INVERT
#define DB04_INVERT NULL
#endif // DB04_INVERT
#ifndef DB04_TYPE
#define DB04_TYPE INPUT
#endif // DB04_TYPE
#ifndef DB04_GAIN
#define DB04_GAIN NULL
#endif // DB04_GAIN

// defining missing variables for BU_C1
/* #ifndef BU_C1_EXISTS
#define BU_C1_EXISTS false
#endif // BU_C1_EXISTS */
#ifndef BU_C1_PIN
#define BU_C1_PIN PNUM_NOT_DEFINED
#endif // BU_C1_PIN
#ifndef BU_C1_INVERT
#define BU_C1_INVERT NULL
#endif // BU_C1_INVERT
#ifndef BU_C1_TYPE
#define BU_C1_TYPE INPUT
#endif // BU_C1_TYPE
#ifndef BU_C1_GAIN
#define BU_C1_GAIN NULL
#endif // BU_C1_GAIN

// defining missing variables for BU_C2
/* #ifndef BU_C2_EXISTS
#define BU_C2_EXISTS false
#endif // BU_C2_EXISTS */
#ifndef BU_C2_PIN
#define BU_C2_PIN PNUM_NOT_DEFINED
#endif // BU_C2_PIN
#ifndef BU_C2_INVERT
#define BU_C2_INVERT NULL
#endif // BU_C2_INVERT
#ifndef BU_C2_TYPE
#define BU_C2_TYPE INPUT
#endif // BU_C2_TYPE
#ifndef BU_C2_GAIN
#define BU_C2_GAIN NULL
#endif // BU_C2_GAIN

// defining missing variables for BU_C3
/* #ifndef BU_C3_EXISTS
#define BU_C3_EXISTS false
#endif // BU_C3_EXISTS */
#ifndef BU_C3_PIN
#define BU_C3_PIN PNUM_NOT_DEFINED
#endif // BU_C3_PIN
#ifndef BU_C3_INVERT
#define BU_C3_INVERT NULL
#endif // BU_C3_INVERT
#ifndef BU_C3_TYPE
#define BU_C3_TYPE INPUT
#endif // BU_C3_TYPE
#ifndef BU_C3_GAIN
#define BU_C3_GAIN NULL
#endif // BU_C3_GAIN

// defining missing variables for BU_C4
/* #ifndef BU_C4_EXISTS
#define BU_C4_EXISTS false
#endif // BU_C4_EXISTS */
#ifndef BU_C4_PIN
#define BU_C4_PIN PNUM_NOT_DEFINED
#endif // BU_C4_PIN
#ifndef BU_C4_INVERT
#define BU_C4_INVERT NULL
#endif // BU_C4_INVERT
#ifndef BU_C4_TYPE
#define BU_C4_TYPE INPUT
#endif // BU_C4_TYPE
#ifndef BU_C4_GAIN
#define BU_C4_GAIN NULL
#endif // BU_C4_GAIN

// defining missing variables for Charge_disconnect
/* #ifndef Charge_disconnect_EXISTS
#define Charge_disconnect_EXISTS false
#endif // Charge_disconnect_EXISTS */
#ifndef Charge_disconnect_PIN
#define Charge_disconnect_PIN PNUM_NOT_DEFINED
#endif // Charge_disconnect_PIN
#ifndef Charge_disconnect_INVERT
#define Charge_disconnect_INVERT NULL
#endif // Charge_disconnect_INVERT
#ifndef Charge_disconnect_TYPE
#define Charge_disconnect_TYPE INPUT
#endif // Charge_disconnect_TYPE
#ifndef Charge_disconnect_GAIN
#define Charge_disconnect_GAIN NULL
#endif // Charge_disconnect_GAIN

// defining missing variables for Charge_Disconnect_Alarm
/* #ifndef Charge_Disconnect_Alarm_EXISTS
#define Charge_Disconnect_Alarm_EXISTS false
#endif // Charge_Disconnect_Alarm_EXISTS */
#ifndef Charge_Disconnect_Alarm_PIN
#define Charge_Disconnect_Alarm_PIN PNUM_NOT_DEFINED
#endif // Charge_Disconnect_Alarm_PIN
#ifndef Charge_Disconnect_Alarm_INVERT
#define Charge_Disconnect_Alarm_INVERT NULL
#endif // Charge_Disconnect_Alarm_INVERT
#ifndef Charge_Disconnect_Alarm_TYPE
#define Charge_Disconnect_Alarm_TYPE INPUT
#endif // Charge_Disconnect_Alarm_TYPE
#ifndef Charge_Disconnect_Alarm_GAIN
#define Charge_Disconnect_Alarm_GAIN NULL
#endif // Charge_Disconnect_Alarm_GAIN

// defining missing variables for GPO_Charge
/* #ifndef GPO_Charge_EXISTS
#define GPO_Charge_EXISTS false
#endif // GPO_Charge_EXISTS */
#ifndef GPO_Charge_PIN
#define GPO_Charge_PIN PNUM_NOT_DEFINED
#endif // GPO_Charge_PIN
#ifndef GPO_Charge_INVERT
#define GPO_Charge_INVERT NULL
#endif // GPO_Charge_INVERT
#ifndef GPO_Charge_TYPE
#define GPO_Charge_TYPE INPUT
#endif // GPO_Charge_TYPE
#ifndef GPO_Charge_GAIN
#define GPO_Charge_GAIN NULL
#endif // GPO_Charge_GAIN

// defining missing variables for GPO_Load
/* #ifndef GPO_Load_EXISTS
#define GPO_Load_EXISTS false
#endif // GPO_Load_EXISTS */
#ifndef GPO_Load_PIN
#define GPO_Load_PIN PNUM_NOT_DEFINED
#endif // GPO_Load_PIN
#ifndef GPO_Load_INVERT
#define GPO_Load_INVERT NULL
#endif // GPO_Load_INVERT
#ifndef GPO_Load_TYPE
#define GPO_Load_TYPE INPUT
#endif // GPO_Load_TYPE
#ifndef GPO_Load_GAIN
#define GPO_Load_GAIN NULL
#endif // GPO_Load_GAIN

// defining missing variables for GPO_Load_sw
/* #ifndef GPO_Load_sw_EXISTS
#define GPO_Load_sw_EXISTS false
#endif // GPO_Load_sw_EXISTS */
#ifndef GPO_Load_sw_PIN
#define GPO_Load_sw_PIN PNUM_NOT_DEFINED
#endif // GPO_Load_sw_PIN
#ifndef GPO_Load_sw_INVERT
#define GPO_Load_sw_INVERT NULL
#endif // GPO_Load_sw_INVERT
#ifndef GPO_Load_sw_TYPE
#define GPO_Load_sw_TYPE INPUT
#endif // GPO_Load_sw_TYPE
#ifndef GPO_Load_sw_GAIN
#define GPO_Load_sw_GAIN NULL
#endif // GPO_Load_sw_GAIN

// defining missing variables for LED1
/* #ifndef LED1_EXISTS
#define LED1_EXISTS false
#endif // LED1_EXISTS */
#ifndef LED1_PIN
#define LED1_PIN PNUM_NOT_DEFINED
#endif // LED1_PIN
#ifndef LED1_INVERT
#define LED1_INVERT NULL
#endif // LED1_INVERT
#ifndef LED1_TYPE
#define LED1_TYPE INPUT
#endif // LED1_TYPE
#ifndef LED1_GAIN
#define LED1_GAIN NULL
#endif // LED1_GAIN

// defining missing variables for LED2
/* #ifndef LED2_EXISTS
#define LED2_EXISTS false
#endif // LED2_EXISTS */
#ifndef LED2_PIN
#define LED2_PIN PNUM_NOT_DEFINED
#endif // LED2_PIN
#ifndef LED2_INVERT
#define LED2_INVERT NULL
#endif // LED2_INVERT
#ifndef LED2_TYPE
#define LED2_TYPE INPUT
#endif // LED2_TYPE
#ifndef LED2_GAIN
#define LED2_GAIN NULL
#endif // LED2_GAIN

// defining missing variables for LED3
/* #ifndef LED3_EXISTS
#define LED3_EXISTS false
#endif // LED3_EXISTS */
#ifndef LED3_PIN
#define LED3_PIN PNUM_NOT_DEFINED
#endif // LED3_PIN
#ifndef LED3_INVERT
#define LED3_INVERT NULL
#endif // LED3_INVERT
#ifndef LED3_TYPE
#define LED3_TYPE INPUT
#endif // LED3_TYPE
#ifndef LED3_GAIN
#define LED3_GAIN NULL
#endif // LED3_GAIN

// defining missing variables for LED4
/* #ifndef LED4_EXISTS
#define LED4_EXISTS false
#endif // LED4_EXISTS */
#ifndef LED4_PIN
#define LED4_PIN PNUM_NOT_DEFINED
#endif // LED4_PIN
#ifndef LED4_INVERT
#define LED4_INVERT NULL
#endif // LED4_INVERT
#ifndef LED4_TYPE
#define LED4_TYPE INPUT
#endif // LED4_TYPE
#ifndef LED4_GAIN
#define LED4_GAIN NULL
#endif // LED4_GAIN

// defining missing variables for LED5
/* #ifndef LED5_EXISTS
#define LED5_EXISTS false
#endif // LED5_EXISTS */
#ifndef LED5_PIN
#define LED5_PIN PNUM_NOT_DEFINED
#endif // LED5_PIN
#ifndef LED5_INVERT
#define LED5_INVERT NULL
#endif // LED5_INVERT
#ifndef LED5_TYPE
#define LED5_TYPE INPUT
#endif // LED5_TYPE
#ifndef LED5_GAIN
#define LED5_GAIN NULL
#endif // LED5_GAIN

// defining missing variables for Load_disconnect
/* #ifndef Load_disconnect_EXISTS
#define Load_disconnect_EXISTS false
#endif // Load_disconnect_EXISTS */
#ifndef Load_disconnect_PIN
#define Load_disconnect_PIN PNUM_NOT_DEFINED
#endif // Load_disconnect_PIN
#ifndef Load_disconnect_INVERT
#define Load_disconnect_INVERT NULL
#endif // Load_disconnect_INVERT
#ifndef Load_disconnect_TYPE
#define Load_disconnect_TYPE INPUT
#endif // Load_disconnect_TYPE
#ifndef Load_disconnect_GAIN
#define Load_disconnect_GAIN NULL
#endif // Load_disconnect_GAIN

// defining missing variables for Load_Disconnect_Alarm
/* #ifndef Load_Disconnect_Alarm_EXISTS
#define Load_Disconnect_Alarm_EXISTS false
#endif // Load_Disconnect_Alarm_EXISTS */
#ifndef Load_Disconnect_Alarm_PIN
#define Load_Disconnect_Alarm_PIN PNUM_NOT_DEFINED
#endif // Load_Disconnect_Alarm_PIN
#ifndef Load_Disconnect_Alarm_INVERT
#define Load_Disconnect_Alarm_INVERT NULL
#endif // Load_Disconnect_Alarm_INVERT
#ifndef Load_Disconnect_Alarm_TYPE
#define Load_Disconnect_Alarm_TYPE INPUT
#endif // Load_Disconnect_Alarm_TYPE
#ifndef Load_Disconnect_Alarm_GAIN
#define Load_Disconnect_Alarm_GAIN NULL
#endif // Load_Disconnect_Alarm_GAIN

// defining missing variables for Main_On
/* #ifndef Main_On_EXISTS
#define Main_On_EXISTS false
#endif // Main_On_EXISTS */
#ifndef Main_On_PIN
#define Main_On_PIN PNUM_NOT_DEFINED
#endif // Main_On_PIN
#ifndef Main_On_INVERT
#define Main_On_INVERT NULL
#endif // Main_On_INVERT
#ifndef Main_On_TYPE
#define Main_On_TYPE INPUT
#endif // Main_On_TYPE
#ifndef Main_On_GAIN
#define Main_On_GAIN NULL
#endif // Main_On_GAIN

// defining missing variables for MR_Off
/* #ifndef MR_Off_EXISTS
#define MR_Off_EXISTS false
#endif // MR_Off_EXISTS */
#ifndef MR_Off_PIN
#define MR_Off_PIN PNUM_NOT_DEFINED
#endif // MR_Off_PIN
#ifndef MR_Off_INVERT
#define MR_Off_INVERT NULL
#endif // MR_Off_INVERT
#ifndef MR_Off_TYPE
#define MR_Off_TYPE INPUT
#endif // MR_Off_TYPE
#ifndef MR_Off_GAIN
#define MR_Off_GAIN NULL
#endif // MR_Off_GAIN

// defining missing variables for MR_On
/* #ifndef MR_On_EXISTS
#define MR_On_EXISTS false
#endif // MR_On_EXISTS */
#ifndef MR_On_PIN
#define MR_On_PIN PNUM_NOT_DEFINED
#endif // MR_On_PIN
#ifndef MR_On_INVERT
#define MR_On_INVERT NULL
#endif // MR_On_INVERT
#ifndef MR_On_TYPE
#define MR_On_TYPE INPUT
#endif // MR_On_TYPE
#ifndef MR_On_GAIN
#define MR_On_GAIN NULL
#endif // MR_On_GAIN

// defining missing variables for Sub_ON
/* #ifndef Sub_ON_EXISTS
#define Sub_ON_EXISTS false
#endif // Sub_ON_EXISTS */
#ifndef Sub_ON_PIN
#define Sub_ON_PIN PNUM_NOT_DEFINED
#endif // Sub_ON_PIN
#ifndef Sub_ON_INVERT
#define Sub_ON_INVERT NULL
#endif // Sub_ON_INVERT
#ifndef Sub_ON_TYPE
#define Sub_ON_TYPE INPUT
#endif // Sub_ON_TYPE
#ifndef Sub_ON_GAIN
#define Sub_ON_GAIN NULL
#endif // Sub_ON_GAIN

// defining missing variables for VE_Bus_BMSChargeDisconnect
/* #ifndef VE_Bus_BMSChargeDisconnect_EXISTS
#define VE_Bus_BMSChargeDisconnect_EXISTS false
#endif // VE_Bus_BMSChargeDisconnect_EXISTS */
#ifndef VE_Bus_BMSChargeDisconnect_PIN
#define VE_Bus_BMSChargeDisconnect_PIN PNUM_NOT_DEFINED
#endif // VE_Bus_BMSChargeDisconnect_PIN
#ifndef VE_Bus_BMSChargeDisconnect_INVERT
#define VE_Bus_BMSChargeDisconnect_INVERT NULL
#endif // VE_Bus_BMSChargeDisconnect_INVERT
#ifndef VE_Bus_BMSChargeDisconnect_TYPE
#define VE_Bus_BMSChargeDisconnect_TYPE INPUT
#endif // VE_Bus_BMSChargeDisconnect_TYPE
#ifndef VE_Bus_BMSChargeDisconnect_GAIN
#define VE_Bus_BMSChargeDisconnect_GAIN NULL
#endif // VE_Bus_BMSChargeDisconnect_GAIN

// defining missing variables for VE_Bus_BMSLoadDisconnect
/* #ifndef VE_Bus_BMSLoadDisconnect_EXISTS
#define VE_Bus_BMSLoadDisconnect_EXISTS false
#endif // VE_Bus_BMSLoadDisconnect_EXISTS */
#ifndef VE_Bus_BMSLoadDisconnect_PIN
#define VE_Bus_BMSLoadDisconnect_PIN PNUM_NOT_DEFINED
#endif // VE_Bus_BMSLoadDisconnect_PIN
#ifndef VE_Bus_BMSLoadDisconnect_INVERT
#define VE_Bus_BMSLoadDisconnect_INVERT NULL
#endif // VE_Bus_BMSLoadDisconnect_INVERT
#ifndef VE_Bus_BMSLoadDisconnect_TYPE
#define VE_Bus_BMSLoadDisconnect_TYPE INPUT
#endif // VE_Bus_BMSLoadDisconnect_TYPE
#ifndef VE_Bus_BMSLoadDisconnect_GAIN
#define VE_Bus_BMSLoadDisconnect_GAIN NULL
#endif // VE_Bus_BMSLoadDisconnect_GAIN

// defining missing variables for GPO_1
/* #ifndef GPO_1_EXISTS
#define GPO_1_EXISTS false
#endif // GPO_1_EXISTS */
#ifndef GPO_1_PIN
#define GPO_1_PIN PNUM_NOT_DEFINED
#endif // GPO_1_PIN
#ifndef GPO_1_INVERT
#define GPO_1_INVERT NULL
#endif // GPO_1_INVERT
#ifndef GPO_1_TYPE
#define GPO_1_TYPE INPUT
#endif // GPO_1_TYPE
#ifndef GPO_1_GAIN
#define GPO_1_GAIN NULL
#endif // GPO_1_GAIN

// defining missing variables for GPO_2
/* #ifndef GPO_2_EXISTS
#define GPO_2_EXISTS false
#endif // GPO_2_EXISTS */
#ifndef GPO_2_PIN
#define GPO_2_PIN PNUM_NOT_DEFINED
#endif // GPO_2_PIN
#ifndef GPO_2_INVERT
#define GPO_2_INVERT NULL
#endif // GPO_2_INVERT
#ifndef GPO_2_TYPE
#define GPO_2_TYPE INPUT
#endif // GPO_2_TYPE
#ifndef GPO_2_GAIN
#define GPO_2_GAIN NULL
#endif // GPO_2_GAIN

// defining missing variables for GPO_3
/* #ifndef GPO_3_EXISTS
#define GPO_3_EXISTS false
#endif // GPO_3_EXISTS */
#ifndef GPO_3_PIN
#define GPO_3_PIN PNUM_NOT_DEFINED
#endif // GPO_3_PIN
#ifndef GPO_3_INVERT
#define GPO_3_INVERT NULL
#endif // GPO_3_INVERT
#ifndef GPO_3_TYPE
#define GPO_3_TYPE INPUT
#endif // GPO_3_TYPE
#ifndef GPO_3_GAIN
#define GPO_3_GAIN NULL
#endif // GPO_3_GAIN

// defining missing variables for GPO_4
/* #ifndef GPO_4_EXISTS
#define GPO_4_EXISTS false
#endif // GPO_4_EXISTS */
#ifndef GPO_4_PIN
#define GPO_4_PIN PNUM_NOT_DEFINED
#endif // GPO_4_PIN
#ifndef GPO_4_INVERT
#define GPO_4_INVERT NULL
#endif // GPO_4_INVERT
#ifndef GPO_4_TYPE
#define GPO_4_TYPE INPUT
#endif // GPO_4_TYPE
#ifndef GPO_4_GAIN
#define GPO_4_GAIN NULL
#endif // GPO_4_GAIN

// defining missing variables for DB05
/* #ifndef DB05_EXISTS
#define DB05_EXISTS false
#endif // DB05_EXISTS */
#ifndef DB05_PIN
#define DB05_PIN PNUM_NOT_DEFINED
#endif // DB05_PIN
#ifndef DB05_INVERT
#define DB05_INVERT NULL
#endif // DB05_INVERT
#ifndef DB05_TYPE
#define DB05_TYPE INPUT
#endif // DB05_TYPE
#ifndef DB05_GAIN
#define DB05_GAIN NULL
#endif // DB05_GAIN

// defining missing variables for DB06
/* #ifndef DB06_EXISTS
#define DB06_EXISTS false
#endif // DB06_EXISTS */
#ifndef DB06_PIN
#define DB06_PIN PNUM_NOT_DEFINED
#endif // DB06_PIN
#ifndef DB06_INVERT
#define DB06_INVERT NULL
#endif // DB06_INVERT
#ifndef DB06_TYPE
#define DB06_TYPE INPUT
#endif // DB06_TYPE
#ifndef DB06_GAIN
#define DB06_GAIN NULL
#endif // DB06_GAIN

// defining missing variables for DB07
/* #ifndef DB07_EXISTS
#define DB07_EXISTS false
#endif // DB07_EXISTS */
#ifndef DB07_PIN
#define DB07_PIN PNUM_NOT_DEFINED
#endif // DB07_PIN
#ifndef DB07_INVERT
#define DB07_INVERT NULL
#endif // DB07_INVERT
#ifndef DB07_TYPE
#define DB07_TYPE INPUT
#endif // DB07_TYPE
#ifndef DB07_GAIN
#define DB07_GAIN NULL
#endif // DB07_GAIN

// defining missing variables for DB08
/* #ifndef DB08_EXISTS
#define DB08_EXISTS false
#endif // DB08_EXISTS */
#ifndef DB08_PIN
#define DB08_PIN PNUM_NOT_DEFINED
#endif // DB08_PIN
#ifndef DB08_INVERT
#define DB08_INVERT NULL
#endif // DB08_INVERT
#ifndef DB08_TYPE
#define DB08_TYPE INPUT
#endif // DB08_TYPE
#ifndef DB08_GAIN
#define DB08_GAIN NULL
#endif // DB08_GAIN

// defining missing variables for Vrev3V
/* #ifndef Vrev3V_EXISTS
#define Vrev3V_EXISTS false
#endif // Vrev3V_EXISTS */
#ifndef Vrev3V_PIN
#define Vrev3V_PIN PNUM_NOT_DEFINED
#endif // Vrev3V_PIN
#ifndef Vrev3V_INVERT
#define Vrev3V_INVERT NULL
#endif // Vrev3V_INVERT
#ifndef Vrev3V_TYPE
#define Vrev3V_TYPE INPUT
#endif // Vrev3V_TYPE
#ifndef Vrev3V_GAIN
#define Vrev3V_GAIN NULL
#endif // Vrev3V_GAIN

#ifdef DIGETS0
#define DIGETS 0
#define DIGETS_F 1
#endif // DIGETS0
#ifdef DIGETS1
#define DIGETS 1
#define DIGETS_F 10
#endif // DIGETS1
#ifdef DIGETS2
#define DIGETS 2
#define DIGETS_F 100
#endif // DIGETS2
#ifdef DIGETS3
#define DIGETS 3
#define DIGETS_F 1000
#endif // DIGETS3
#ifdef DIGETS4
#define DIGETS 4
#define DIGETS_F 10000
#endif // DIGETS4
#ifdef DIGETS5
#define DIGETS 5
#define DIGETS_F 100000
#endif // DIGETS5
#ifdef DIGETS6
#define DIGETS 6
#define DIGETS_F 1000000
#endif // DIGETS6

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

#define EX0 1
#define EX1 10
#define EX2 100
#define EX3 1000
#define EX4 10000
#define EX5 100000
#define EX6 1000000

// Macro to more easyly print
#define PRINT_1(text) Serial.print(F(text));
#define PRINT_2(text, print)   \
    if (print)                 \
    {                          \
        Serial.print(F(text)); \
    }
#define PRINT_3(text, print, fixed) \
    if (print)                      \
    {                               \
        if (fixed)                  \
        {                           \
            Serial.print(F(text));  \
        }                           \
        else                        \
        {                           \
            Serial.print(text);     \
        }                           \
    }
#define PRINT_X(x, A, B, C, FUNC, ...) FUNC
#define PRINT(...) PRINT_X(, ##__VA_ARGS__,      \
                           PRINT_3(__VA_ARGS__), \
                           PRINT_2(__VA_ARGS__), \
                           PRINT_1(__VA_ARGS__))

#define PRINTLN_1(text) Serial.println(F(text));
#define PRINTLN_2(text, print)   \
    if (print)                   \
    {                            \
        Serial.println(F(text)); \
    }
#define PRINTLN_3(text, print, fixed) \
    if (print)                        \
    {                                 \
        if (fixed)                    \
        {                             \
            Serial.println(F(text));  \
        }                             \
        else                          \
        {                             \
            Serial.println(text);     \
        }                             \
    }
#define PRINTLN_X(x, A, B, C, FUNC, ...) FUNC
#define PRINTLN(...) PRINTLN_X(, ##__VA_ARGS__,        \
                               PRINTLN_3(__VA_ARGS__), \
                               PRINTLN_2(__VA_ARGS__), \
                               PRINTLN_1(__VA_ARGS__))

enum IOType : byte
{
    analoginput,
    digitalinput,
    digitaloutput,
    analogoutput
};

#endif // GENERAL_H