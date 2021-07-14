#ifndef IO_NAMES_H
#define IO_NAMES_H
#include <Arduino.h>


#if AD_Charge_EXISTS == true
extern const char AD_ChargeName[];
#endif
#if AD_Load_EXISTS == true
extern const char AD_LoadName[];
#endif
#if AD_Load_sw_EXISTS == true
extern const char AD_Load_swName[];
#endif
#if AD_Shunt_EXISTS == true
extern const char AD_ShuntName[];
#endif
#if AD_Virtual_Gnd_EXISTS == true
extern const char AD_Virtual_GndName[];
#endif
#if CPU_TEMP_EXISTS == true
extern const char CPU_TEMPName[];
#endif
#if MP_Batt_U_EXISTS == true
extern const char MP_Batt_UName[];
#endif
#if MP_C1_EXISTS == true
extern const char MP_C1Name[];
#endif
#if MP_C2_EXISTS == true
extern const char MP_C2Name[];
#endif
#if MP_C3_EXISTS == true
extern const char MP_C3Name[];
#endif
#if MP_C4_EXISTS == true
extern const char MP_C4Name[];
#endif
#if MP_Charge_EXISTS == true
extern const char MP_ChargeName[];
#endif
#if MP_Load_sw_U_EXISTS == true
extern const char MP_Load_sw_UName[];
#endif
#if MP_Load_U_EXISTS == true
extern const char MP_Load_UName[];
#endif
#if VREF_INT_EXISTS == true
extern const char VREF_INTName[];
#endif

#if Load_switched_Switch_EXISTS == true
extern const char Load_switched_SwitchName[];
#endif
#if Main_Switch_EXISTS == true
extern const char Main_SwitchName[];
#endif
#if DIP1_EXISTS == true
extern const char DIP1Name[];
#endif
#if DIP2_EXISTS == true
extern const char DIP2Name[];
#endif
#if DIP3_EXISTS == true
extern const char DIP3Name[];
#endif
#if Temp_EXISTS == true
extern const char TempName[];
#endif
#if DB01_EXISTS == true
extern const char DB01Name[];
#endif
#if DB02_EXISTS == true
extern const char DB02Name[];
#endif
#if DB03_EXISTS == true
extern const char DB03Name[];
#endif
#if DB04_EXISTS == true
extern const char DB04Name[];
#endif

#if BU_C1_EXISTS == true
extern const char BU_C1Name[];
#endif
#if BU_C2_EXISTS == true
extern const char BU_C2Name[];
#endif
#if BU_C3_EXISTS == true
extern const char BU_C3Name[];
#endif
#if BU_C4_EXISTS == true
extern const char BU_C4Name[];
#endif
#if Charge_disconnect_EXISTS == true
extern const char Charge_disconnectName[];
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
extern const char Charge_Disconnect_AlarmName[];
#endif
#if GPO_Charge_EXISTS == true
extern const char GPO_ChargeName[];
#endif
#if GPO_Load_EXISTS == true
extern const char GPO_LoadName[];
#endif
#if GPO_Load_sw_EXISTS == true
extern const char GPO_Load_swName[];
#endif
#if LED1_EXISTS == true
extern const char LED1Name[];
#endif
#if LED2_EXISTS == true
extern const char LED2Name[];
#endif
#if LED3_EXISTS == true
extern const char LED3Name[];
#endif
#if LED4_EXISTS == true
extern const char LED4Name[];
#endif
#if LED5_EXISTS == true
extern const char LED5Name[];
#endif
#if Load_disconnect_EXISTS == true
extern const char Load_disconnectName[];
#endif
#if Load_Disconnect_Alarm_EXISTS == true
extern const char Load_Disconnect_AlarmName[];
#endif
#if Main_On_EXISTS == true
extern const char Main_OnName[];
#endif
#if MR_Off_EXISTS == true
extern const char MR_OffName[];
#endif
#if MR_On_EXISTS == true
extern const char MR_OnName[];
#endif
#if Sub_ON_EXISTS == true
extern const char Sub_ONName[];
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
extern const char VE_Bus_BMSChargeDisconnectName[];
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
extern const char VE_Bus_BMSLoadDisconnectName[];
#endif
#if GPO_1_EXISTS == true
extern const char GPO_1Name[];
#endif
#if GPO_2_EXISTS == true
extern const char GPO_2Name[];
#endif
#if GPO_3_EXISTS == true
extern const char GPO_3Name[];
#endif
#if GPO_4_EXISTS == true
extern const char GPO_4Name[];
#endif
#if DB05_EXISTS == true
extern const char DB05Name[];
#endif
#if DB06_EXISTS == true
extern const char DB06Name[];
#endif
#if DB07_EXISTS == true
extern const char DB07Name[];
#endif
#if DB08_EXISTS == true
extern const char DB08Name[];
#endif

#if Vrev3V_EXISTS == true
extern const char Vrev3VName[];
#endif
#endif // IO_NAMES_H