#ifndef DATA_H
#define DATA_H
#include "IO.h"
#ifdef AD_Charge_EXISTS
extern const struct IOdata AD_Chargedata;
extern analogvalue AD_Chargevalue;
extern scale AD_ChargeScale;
extern calibration AD_ChargeCalibration;
extern IO AD_Charge;
#endif
#ifdef AD_Load_EXISTS
extern const struct IOdata AD_Loaddata;
extern analogvalue AD_Loadvalue;
extern scale AD_LoadScale;
extern calibration AD_LoadCalibration;
extern IO AD_Load;
#endif
#ifdef AD_Load_sw_EXISTS
extern const struct IOdata AD_Load_swdata;
extern analogvalue AD_Load_swvalue;
extern scale AD_Load_swScale;
extern calibration AD_Load_swCalibration;
extern IO AD_Load_sw;
#endif
#ifdef AD_Shunt_EXISTS
extern const struct IOdata AD_Shuntdata;
extern analogvalue AD_Shuntvalue;
extern scale AD_ShuntScale;
extern const struct scaledata AD_Shuntscaledata;
extern calibration AD_ShuntCalibration;
extern IO AD_Shunt;
#endif
#ifdef AD_Virtual_Gnd_EXISTS
extern const struct IOdata AD_Virtual_Gnddata;
extern analogvalue AD_Virtual_Gndvalue;
extern scale AD_Virtual_GndScale;
extern calibration AD_Virtual_GndCalibration;
extern IO AD_Virtual_Gnd;
#endif
#ifdef CPU_TEMP_EXISTS
extern const struct IOdata CPU_TEMPdata;
extern analogvalue CPU_TEMPvalue;
extern scale CPU_TEMPScale;
extern const struct scaledata CPU_TEMPscaledata;
extern calibration CPU_TEMPCalibration;
extern IO CPU_TEMP;
#endif
#ifdef MP_Batt_U_EXISTS
extern const struct IOdata MP_Batt_Udata;
extern analogvalue MP_Batt_Uvalue;
extern scale MP_Batt_UScale;
extern calibration MP_Batt_UCalibration;
extern IO MP_Batt_U;
#endif
#ifdef MP_C1_EXISTS
extern const struct IOdata MP_C1data;
extern analogvalue MP_C1value;
extern scale MP_C1Scale;
extern calibration MP_C1Calibration;
extern IO MP_C1;
#endif
#ifdef MP_C2_EXISTS
extern const struct IOdata MP_C2data;
extern analogvalue MP_C2value;
extern scale MP_C2Scale;
extern calibration MP_C2Calibration;
extern IO MP_C2;
#endif
#ifdef MP_C3_EXISTS
extern const struct IOdata MP_C3data;
extern analogvalue MP_C3value;
extern scale MP_C3Scale;
extern calibration MP_C3Calibration;
extern IO MP_C3;
#endif
#ifdef MP_C4_EXISTS
extern const struct IOdata MP_C4data;
extern analogvalue MP_C4value;
extern scale MP_C4Scale;
extern calibration MP_C4Calibration;
extern IO MP_C4;
#endif
#ifdef MP_Charge_EXISTS
extern const struct IOdata MP_Chargedata;
extern analogvalue MP_Chargevalue;
extern scale MP_ChargeScale;
extern calibration MP_ChargeCalibration;
extern IO MP_Charge;
#endif
#ifdef MP_Load_sw_U_EXISTS
extern const struct IOdata MP_Load_sw_Udata;
extern analogvalue MP_Load_sw_Uvalue;
extern scale MP_Load_sw_UScale;
extern calibration MP_Load_sw_UCalibration;
extern IO MP_Load_sw_U;
#endif
#ifdef MP_Load_U_EXISTS
extern const struct IOdata MP_Load_Udata;
extern analogvalue MP_Load_Uvalue;
extern scale MP_Load_UScale;
extern calibration MP_Load_UCalibration;
extern IO MP_Load_U;
#endif
#ifdef VREF_INT_EXISTS
extern const struct IOdata VREF_INTdata;
extern analogvalue VREF_INTvalue;
extern scale VREF_INTScale;
extern calibration VREF_INTCalibration;
extern IO VREF_INT;
#endif
#ifdef Load_switched_Switch_EXISTS
extern const struct IOdata Load_switched_Switchdata;
extern digitalvalue Load_switched_Switchvalue;
extern IO Load_switched_Switch;
#endif
#ifdef Main_Switch_EXISTS
extern const struct IOdata Main_Switchdata;
extern digitalvalue Main_Switchvalue;
extern IO Main_Switch;
#endif
#ifdef DIP1_EXISTS
extern const struct IOdata DIP1data;
extern digitalvalue DIP1value;
extern IO DIP1;
#endif
#ifdef DIP2_EXISTS
extern const struct IOdata DIP2data;
extern digitalvalue DIP2value;
extern IO DIP2;
#endif
#ifdef DIP3_EXISTS
extern const struct IOdata DIP3data;
extern digitalvalue DIP3value;
extern IO DIP3;
#endif
#ifdef Temp_EXISTS
extern const struct IOdata Tempdata;
extern digitalvalue Tempvalue;
extern IO Temp;
#endif
#ifdef DB01_EXISTS
extern const struct IOdata DB01data;
extern digitalvalue DB01value;
extern IO DB01;
#endif
#ifdef DB02_EXISTS
extern const struct IOdata DB02data;
extern digitalvalue DB02value;
extern IO DB02;
#endif
#ifdef DB03_EXISTS
extern const struct IOdata DB03data;
extern digitalvalue DB03value;
extern IO DB03;
#endif
#ifdef DB04_EXISTS
extern const struct IOdata DB04data;
extern digitalvalue DB04value;
extern IO DB04;
#endif
#ifdef BU_C1_EXISTS
extern const struct IOdata BU_C1data;
extern digitalvalue BU_C1value;
extern IO BU_C1;
#endif
#ifdef BU_C2_EXISTS
extern const struct IOdata BU_C2data;
extern digitalvalue BU_C2value;
extern IO BU_C2;
#endif
#ifdef BU_C3_EXISTS
extern const struct IOdata BU_C3data;
extern digitalvalue BU_C3value;
extern IO BU_C3;
#endif
#ifdef BU_C4_EXISTS
extern const struct IOdata BU_C4data;
extern digitalvalue BU_C4value;
extern IO BU_C4;
#endif
#ifdef Charge_disconnect_EXISTS
extern const struct IOdata Charge_disconnectdata;
extern digitalvalue Charge_disconnectvalue;
extern IO Charge_disconnect;
#endif
#ifdef Charge_Disconnect_Alarm_EXISTS
extern const struct IOdata Charge_Disconnect_Alarmdata;
extern digitalvalue Charge_Disconnect_Alarmvalue;
extern IO Charge_Disconnect_Alarm;
#endif
#ifdef GPO_Charge_EXISTS
extern const struct IOdata GPO_Chargedata;
extern digitalvalue GPO_Chargevalue;
extern IO GPO_Charge;
#endif
#ifdef GPO_Load_EXISTS
extern const struct IOdata GPO_Loaddata;
extern digitalvalue GPO_Loadvalue;
extern IO GPO_Load;
#endif
#ifdef GPO_Load_sw_EXISTS
extern const struct IOdata GPO_Load_swdata;
extern digitalvalue GPO_Load_swvalue;
extern IO GPO_Load_sw;
#endif
#ifdef LED1_EXISTS
extern const struct IOdata LED1data;
extern digitalvalue LED1value;
extern IO LED1;
#endif
#ifdef LED2_EXISTS
extern const struct IOdata LED2data;
extern digitalvalue LED2value;
extern IO LED2;
#endif
#ifdef LED3_EXISTS
extern const struct IOdata LED3data;
extern digitalvalue LED3value;
extern IO LED3;
#endif
#ifdef LED4_EXISTS
extern const struct IOdata LED4data;
extern digitalvalue LED4value;
extern IO LED4;
#endif
#ifdef LED5_EXISTS
extern const struct IOdata LED5data;
extern digitalvalue LED5value;
extern IO LED5;
#endif
#ifdef Load_disconnect_EXISTS
extern const struct IOdata Load_disconnectdata;
extern digitalvalue Load_disconnectvalue;
extern IO Load_disconnect;
#endif
#ifdef Load_Disconnect_Alarm_EXISTS
extern const struct IOdata Load_Disconnect_Alarmdata;
extern digitalvalue Load_Disconnect_Alarmvalue;
extern IO Load_Disconnect_Alarm;
#endif
#ifdef Main_On_EXISTS
extern const struct IOdata Main_Ondata;
extern digitalvalue Main_Onvalue;
extern IO Main_On;
#endif
#ifdef MR_Off_EXISTS
extern const struct IOdata MR_Offdata;
extern digitalvalue MR_Offvalue;
extern IO MR_Off;
#endif
#ifdef MR_On_EXISTS
extern const struct IOdata MR_Ondata;
extern digitalvalue MR_Onvalue;
extern IO MR_On;
#endif
#ifdef Sub_ON_EXISTS
extern const struct IOdata Sub_ONdata;
extern digitalvalue Sub_ONvalue;
extern IO Sub_ON;
#endif
#ifdef VE_Bus_BMSChargeDisconnect_EXISTS
extern const struct IOdata VE_Bus_BMSChargeDisconnectdata;
extern digitalvalue VE_Bus_BMSChargeDisconnectvalue;
extern IO VE_Bus_BMSChargeDisconnect;
#endif
#ifdef VE_Bus_BMSLoadDisconnect_EXISTS
extern const struct IOdata VE_Bus_BMSLoadDisconnectdata;
extern digitalvalue VE_Bus_BMSLoadDisconnectvalue;
extern IO VE_Bus_BMSLoadDisconnect;
#endif
#ifdef GPO_1_EXISTS
extern const struct IOdata GPO_1data;
extern digitalvalue GPO_1value;
extern IO GPO_1;
#endif
#ifdef GPO_2_EXISTS
extern const struct IOdata GPO_2data;
extern digitalvalue GPO_2value;
extern IO GPO_2;
#endif
#ifdef GPO_3_EXISTS
extern const struct IOdata GPO_3data;
extern digitalvalue GPO_3value;
extern IO GPO_3;
#endif
#ifdef GPO_4_EXISTS
extern const struct IOdata GPO_4data;
extern digitalvalue GPO_4value;
extern IO GPO_4;
#endif
#ifdef DB05_EXISTS
extern const struct IOdata DB05data;
extern digitalvalue DB05value;
extern IO DB05;
#endif
#ifdef DB06_EXISTS
extern const struct IOdata DB06data;
extern digitalvalue DB06value;
extern IO DB06;
#endif
#ifdef DB07_EXISTS
extern const struct IOdata DB07data;
extern digitalvalue DB07value;
extern IO DB07;
#endif
#ifdef DB08_EXISTS
extern const struct IOdata DB08data;
extern digitalvalue DB08value;
extern IO DB08;
#endif
#ifdef Vrev3V_EXISTS
extern const struct IOdata Vrev3Vdata;
extern analogvalue Vrev3Vvalue;
extern scale Vrev3VScale;
extern calibration Vrev3VCalibration;
extern IO Vrev3V;
#endif
#endif // DATA_H