#ifndef IO_NAMES_H
#define IO_NAMES_H
#include <Arduino.h>

#if AD_Charge_EXISTS == true
extern const char AD_ChargeName[10];
#endif
#if AD_Load_EXISTS == true
extern const char AD_LoadName[8];
#endif
#if AD_Load_sw_EXISTS == true
extern const char AD_Load_swName[11];
#endif
#if AD_Shunt_EXISTS == true
extern const char AD_ShuntName[9];
#endif
#if AD_Virtual_Gnd_EXISTS == true
extern const char AD_Virtual_GndName[15];
#endif
#if CPU_TEMP_EXISTS == true
extern const char CPU_TEMPName[9];
#endif
#if MP_Batt_U_EXISTS == true
extern const char MP_Batt_UName[10];
#endif
#if MP_C1_EXISTS == true
extern const char MP_C1Name[6];
#endif
#if MP_C2_EXISTS == true
extern const char MP_C2Name[6];
#endif
#if MP_C3_EXISTS == true
extern const char MP_C3Name[6];
#endif
#if MP_C4_EXISTS == true
extern const char MP_C4Name[6];
#endif
#if MP_Charge_EXISTS == true
extern const char MP_ChargeName[10];
#endif
#if MP_Load_sw_U_EXISTS == true
extern const char MP_Load_sw_UName[13];
#endif
#if MP_Load_U_EXISTS == true
extern const char MP_Load_UName[10];
#endif
#if VREF_INT_EXISTS == true
extern const char VREF_INTName[9];
#endif

#if Load_switched_Switch_EXISTS == true
extern const char Load_switched_SwitchName[21];
#endif
#if Main_Switch_EXISTS == true
extern const char Main_SwitchName[12];
#endif
#if DIP1_EXISTS == true
extern const char DIP1Name[5];
#endif
#if DIP2_EXISTS == true
extern const char DIP2Name[5];
#endif
#if DIP3_EXISTS == true
extern const char DIP3Name[5];
#endif
#if Temp_EXISTS == true
extern const char TempName[5];
#endif
#if DB01_EXISTS == true
extern const char DB01Name[5];
#endif
#if DB02_EXISTS == true
extern const char DB02Name[5];
#endif
#if DB03_EXISTS == true
extern const char DB03Name[5];
#endif
#if DB04_EXISTS == true
extern const char DB04Name[5];
#endif

#if BU_C1_EXISTS == true
extern const char BU_C1Name[6];
#endif
#if BU_C2_EXISTS == true
extern const char BU_C2Name[6];
#endif
#if BU_C3_EXISTS == true
extern const char BU_C3Name[6];
#endif
#if BU_C4_EXISTS == true
extern const char BU_C4Name[6];
#endif
#if Charge_disconnect_EXISTS == true
extern const char Charge_disconnectName[18];
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
extern const char Charge_Disconnect_AlarmName[24];
#endif
#if GPO_Charge_EXISTS == true
extern const char GPO_ChargeName[11];
#endif
#if GPO_Load_EXISTS == true
extern const char GPO_LoadName[10];
#endif
#if GPO_Load_sw_EXISTS == true
extern const char GPO_Load_swName[12];
#endif
#if LED1_EXISTS == true
extern const char LED1Name[5];
#endif
#if LED2_EXISTS == true
extern const char LED2Name[5];
#endif
#if LED3_EXISTS == true
extern const char LED3Name[5];
#endif
#if LED4_EXISTS == true
extern const char LED4Name[5];
#endif
#if LED5_EXISTS == true
extern const char LED5Name[5];
#endif
#if Load_disconnect_EXISTS == true
extern const char Load_disconnectName[16];
#endif
#if Load_Disconnect_Alarm_EXISTS == true
extern const char Load_Disconnect_AlarmName[22];
#endif
#if Main_On_EXISTS == true
extern const char Main_OnName[8];
#endif
#if MR_Off_EXISTS == true
extern const char MR_OffName[7];
#endif
#if MR_On_EXISTS == true
extern const char MR_OnName[6];
#endif
#if Sub_ON_EXISTS == true
extern const char Sub_ONName[7];
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
extern const char VE_Bus_BMSChargeDisconnectName[27];
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
extern const char VE_Bus_BMSLoadDisconnectName[25];
#endif
#if GPO_1_EXISTS == true
extern const char GPO_1Name[6];
#endif
#if GPO_2_EXISTS == true
extern const char GPO_2Name[6];
#endif
#if GPO_3_EXISTS == true
extern const char GPO_3Name[6];
#endif
#if GPO_4_EXISTS == true
extern const char GPO_4Name[6];
#endif
#if DB05_EXISTS == true
extern const char DB05Name[5];
#endif
#if DB06_EXISTS == true
extern const char DB06Name[5];
#endif
#if DB07_EXISTS == true
extern const char DB07Name[5];
#endif
#if DB08_EXISTS == true
extern const char DB08Name[5];
#endif

#if Vrev3V_EXISTS == true
extern const char Vrev3VName[9];
#endif
#endif // IO_NAMES_H