#include "IO.h"


#if AD_Charge_EXISTS == true
IO AD_Charge {analoginput, (const char *)AD_ChargeName, AD_Charge_TYPE, "A", AD_Charge_GAIN};
#endif
#if AD_Load_EXISTS == true
IO AD_Load {analoginput, (const char *)AD_LoadName, AD_Load_TYPE, "A", AD_Load_GAIN};
#endif
#if AD_Load_sw_EXISTS == true
IO AD_Load_sw {analoginput, (const char *)AD_Load_swName, AD_Load_sw_TYPE, "A", AD_Load_sw_GAIN};
#endif
#if AD_Shunt_EXISTS == true
IO AD_Shunt {analoginput, (const char *)AD_ShuntName, AD_Shunt_TYPE, "A", AD_Shunt_GAIN, SCALE(5, -2000, 25, 2000, DIGETS, 1)};
#endif
#if AD_Virtual_Gnd_EXISTS == true
IO AD_Virtual_Gnd {analoginput, (const char *)AD_Virtual_GndName, AD_Virtual_Gnd_TYPE, "V", AD_Virtual_Gnd_GAIN};
#endif
#if CPU_TEMP_EXISTS == true
IO CPU_TEMP {analoginput, (const char *)CPU_TEMPName, CPU_TEMP_TYPE, "°C", CPU_TEMP_GAIN, SCALE((*TEMPSENSOR_CAL1_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * pow(10, 0), (TEMPSENSOR_CAL1_TEMP) * pow(10, 0), (*TEMPSENSOR_CAL2_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * pow(10, 0), (TEMPSENSOR_CAL2_TEMP) * pow(10, 0), DIGETS, 0)};
#endif
#if MP_Batt_U_EXISTS == true
IO MP_Batt_U {analoginput, (const char *)MP_Batt_UName, MP_Batt_U_TYPE, "V", MP_Batt_U_GAIN};
#endif
#if MP_C1_EXISTS == true
IO MP_C1 {analoginput, (const char *)MP_C1Name, MP_C1_TYPE, "V", MP_C1_GAIN};
#endif
#if MP_C2_EXISTS == true
IO MP_C2 {analoginput, (const char *)MP_C2Name, MP_C2_TYPE, "V", MP_C2_GAIN};
#endif
#if MP_C3_EXISTS == true
IO MP_C3 {analoginput, (const char *)MP_C3Name, MP_C3_TYPE, "V", MP_C3_GAIN};
#endif
#if MP_C4_EXISTS == true
IO MP_C4 {analoginput, (const char *)MP_C4Name, MP_C4_TYPE, "V", MP_C4_GAIN};
#endif
#if MP_Charge_EXISTS == true
IO MP_Charge {analoginput, (const char *)MP_ChargeName, MP_Charge_TYPE, "V", MP_Charge_GAIN};
#endif
#if MP_Load_sw_U_EXISTS == true
IO MP_Load_sw_U {analoginput, (const char *)MP_Load_sw_UName, MP_Load_sw_U_TYPE, "V", MP_Load_sw_U_GAIN};
#endif
#if MP_Load_U_EXISTS == true
IO MP_Load_U {analoginput, (const char *)MP_Load_UName, MP_Load_U_TYPE, "V", MP_Load_U_GAIN};
#endif
#if VREF_INT_EXISTS == true
IO VREF_INT {analoginput, (const char *)VREF_INTName, VREF_INT_TYPE, "V", VREF_INT_GAIN};
#endif

#if Load_switched_Switch_EXISTS == true
IO Load_switched_Switch {digitalinput, (const char *)Load_switched_SwitchName, Load_switched_Switch_TYPE, true};
#endif
#if Main_Switch_EXISTS == true
IO Main_Switch {digitalinput, (const char *)Main_SwitchName, Main_Switch_TYPE, true};
#endif
#if DIP1_EXISTS == true
IO DIP1 {digitalinput, (const char *)DIP1Name, DIP1_TYPE, false};
#endif
#if DIP2_EXISTS == true
IO DIP2 {digitalinput, (const char *)DIP2Name, DIP2_TYPE, false};
#endif
#if DIP3_EXISTS == true
IO DIP3 {digitalinput, (const char *)DIP3Name, DIP3_TYPE, false};
#endif
#if Temp_EXISTS == true
IO Temp {digitalinput, (const char *)TempName, Temp_TYPE, false};
#endif
#if DB01_EXISTS == true
IO DB01 {digitalinput, (const char *)DB01Name, DB01_TYPE, false};
#endif
#if DB02_EXISTS == true
IO DB02 {digitalinput, (const char *)DB02Name, DB02_TYPE, false};
#endif
#if DB03_EXISTS == true
IO DB03 {digitalinput, (const char *)DB03Name, DB03_TYPE, false};
#endif
#if DB04_EXISTS == true
IO DB04 {digitalinput, (const char *)DB04Name, DB04_TYPE, false};
#endif

#if BU_C1_EXISTS == true
IO BU_C1 {digitaloutput, (const char *)BU_C1Name, BU_C1_TYPE, false, false};
#endif
#if BU_C2_EXISTS == true
IO BU_C2 {digitaloutput, (const char *)BU_C2Name, BU_C2_TYPE, false, false};
#endif
#if BU_C3_EXISTS == true
IO BU_C3 {digitaloutput, (const char *)BU_C3Name, BU_C3_TYPE, false, false};
#endif
#if BU_C4_EXISTS == true
IO BU_C4 {digitaloutput, (const char *)BU_C4Name, BU_C4_TYPE, false, false};
#endif
#if Charge_disconnect_EXISTS == true
IO Charge_disconnect {digitaloutput, (const char *)Charge_disconnectName, Charge_disconnect_TYPE, false, true};
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
IO Charge_Disconnect_Alarm {digitaloutput, (const char *)Charge_Disconnect_AlarmName, Charge_Disconnect_Alarm_TYPE, false, false};
#endif
#if GPO_Charge_EXISTS == true
IO GPO_Charge {digitaloutput, (const char *)GPO_ChargeName, GPO_Charge_TYPE, false, true};
#endif
#if GPO_Load_EXISTS == true
IO GPO_Load {digitaloutput, (const char *)GPO_LoadName, GPO_Load_TYPE, false, true};
#endif
#if GPO_Load_sw_EXISTS == true
IO GPO_Load_sw {digitaloutput, (const char *)GPO_Load_swName, GPO_Load_sw_TYPE, false, true};
#endif
#if LED1_EXISTS == true
IO LED1 {digitaloutput, (const char *)LED1Name, LED1_TYPE, false, false};
#endif
#if LED2_EXISTS == true
IO LED2 {digitaloutput, (const char *)LED2Name, LED2_TYPE, false, false};
#endif
#if LED3_EXISTS == true
IO LED3 {digitaloutput, (const char *)LED3Name, LED3_TYPE, false, false};
#endif
#if LED4_EXISTS == true
IO LED4 {digitaloutput, (const char *)LED4Name, LED4_TYPE, false, false};
#endif
#if LED5_EXISTS == true
IO LED5 {digitaloutput, (const char *)LED5Name, LED5_TYPE, false, false};
#endif
#if Load_disconnect_EXISTS == true
IO Load_disconnect {digitaloutput, (const char *)Load_disconnectName, Load_disconnect_TYPE, false, true};
#endif
#if Load_Disconnect_Alarm_EXISTS == true
IO Load_Disconnect_Alarm {digitaloutput, (const char *)Load_Disconnect_AlarmName, Load_Disconnect_Alarm_TYPE, false, false};
#endif
#if Main_On_EXISTS == true
IO Main_On {digitaloutput, (const char *)Main_OnName, Main_On_TYPE, false, false};
#endif
#if MR_Off_EXISTS == true
IO MR_Off {digitaloutput, (const char *)MR_OffName, MR_Off_TYPE, false, false};
#endif
#if MR_On_EXISTS == true
IO MR_On {digitaloutput, (const char *)MR_OnName, MR_On_TYPE, false, false};
#endif
#if Sub_ON_EXISTS == true
IO Sub_ON {digitaloutput, (const char *)Sub_ONName, Sub_ON_TYPE, false, false};
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
IO VE_Bus_BMSChargeDisconnect {digitaloutput, (const char *)VE_Bus_BMSChargeDisconnectName, VE_Bus_BMSChargeDisconnect_TYPE, false, true};
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
IO VE_Bus_BMSLoadDisconnect {digitaloutput, (const char *)VE_Bus_BMSLoadDisconnectName, VE_Bus_BMSLoadDisconnect_TYPE, false, true};
#endif
#if GPO_1_EXISTS == true
IO GPO_1 {digitaloutput, (const char *)GPO_1Name, GPO_1_TYPE, false, false};
#endif
#if GPO_2_EXISTS == true
IO GPO_2 {digitaloutput, (const char *)GPO_2Name, GPO_2_TYPE, false, false};
#endif
#if GPO_3_EXISTS == true
IO GPO_3 {digitaloutput, (const char *)GPO_3Name, GPO_3_TYPE, false, false};
#endif
#if GPO_4_EXISTS == true
IO GPO_4 {digitaloutput, (const char *)GPO_4Name, GPO_4_TYPE, false, false};
#endif
#if DB05_EXISTS == true
IO DB05 {digitaloutput, (const char *)DB05Name, DB05_TYPE, false, false};
#endif
#if DB06_EXISTS == true
IO DB06 {digitaloutput, (const char *)DB06Name, DB06_TYPE, false, false};
#endif
#if DB07_EXISTS == true
IO DB07 {digitaloutput, (const char *)DB07Name, DB07_TYPE, false, false};
#endif
#if DB08_EXISTS == true
IO DB08 {digitaloutput, (const char *)DB08Name, DB08_TYPE, false, false};
#endif

#if Vrev3V_EXISTS == true
IO Vrev3V {analogoutput, (const char *)Vrev3VName, Vrev3V_TYPE, "V", Vrev3V_GAIN, SCALE(0, 0, 1, 1, DIGETS, 0), 3};
#endif