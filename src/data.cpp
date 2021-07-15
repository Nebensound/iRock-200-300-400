#include "IO.h"

#if AD_Charge_EXISTS == true
analogvalue AD_Chargevalue{0, true};
scale AD_ChargeScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration AD_ChargeCalibration {0, powint(10, DIGETS)};
IO AD_Charge {analoginput, (const char *)AD_ChargeName, AD_Charge_TYPE, AD_Charge_PIN, "A", AD_Charge_GAIN, &AD_ChargeScale, &AD_Chargevalue, &AD_ChargeCalibration};
#endif
#if AD_Load_EXISTS == true
analogvalue AD_Loadvalue{0, true};
scale AD_LoadScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration AD_LoadCalibration {0, powint(10, DIGETS)};
IO AD_Load {analoginput, (const char *)AD_LoadName, AD_Load_TYPE, AD_Load_PIN, "A", AD_Load_GAIN, &AD_LoadScale, &AD_Loadvalue, &AD_LoadCalibration};
#endif
#if AD_Load_sw_EXISTS == true
analogvalue AD_Load_swvalue{0, true};
scale AD_Load_swScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration AD_Load_swCalibration {0, powint(10, DIGETS)};
IO AD_Load_sw {analoginput, (const char *)AD_Load_swName, AD_Load_sw_TYPE, AD_Load_sw_PIN, "A", AD_Load_sw_GAIN, &AD_Load_swScale, &AD_Load_swvalue, &AD_Load_swCalibration};
#endif
#if AD_Shunt_EXISTS == true
analogvalue AD_Shuntvalue{0, true};
scale AD_ShuntScale{SCALE(5, -2000, 25, 2000, DIGETS, 1)};
calibration AD_ShuntCalibration {0, powint(10, DIGETS)};
IO AD_Shunt {analoginput, (const char *)AD_ShuntName, AD_Shunt_TYPE, AD_Shunt_PIN, "A", AD_Shunt_GAIN, &AD_ShuntScale, &AD_Shuntvalue, &AD_ShuntCalibration};
#endif
#if AD_Virtual_Gnd_EXISTS == true
analogvalue AD_Virtual_Gndvalue{0, true};
scale AD_Virtual_GndScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration AD_Virtual_GndCalibration {0, powint(10, DIGETS)};
IO AD_Virtual_Gnd {analoginput, (const char *)AD_Virtual_GndName, AD_Virtual_Gnd_TYPE, AD_Virtual_Gnd_PIN, "V", AD_Virtual_Gnd_GAIN, &AD_Virtual_GndScale, &AD_Virtual_Gndvalue, &AD_Virtual_GndCalibration};
#endif
#if CPU_TEMP_EXISTS == true
analogvalue CPU_TEMPvalue{0, true};
scale CPU_TEMPScale{SCALE((*TEMPSENSOR_CAL1_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * pow(10, 0), (TEMPSENSOR_CAL1_TEMP) * pow(10, 0), (*TEMPSENSOR_CAL2_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * pow(10, 0), (TEMPSENSOR_CAL2_TEMP) * pow(10, 0), DIGETS, 0)};
calibration CPU_TEMPCalibration {0, powint(10, DIGETS)};
IO CPU_TEMP {analoginput, (const char *)CPU_TEMPName, CPU_TEMP_TYPE, CPU_TEMP_PIN, "°C", CPU_TEMP_GAIN, &CPU_TEMPScale, &CPU_TEMPvalue, &CPU_TEMPCalibration};
#endif
#if MP_Batt_U_EXISTS == true
analogvalue MP_Batt_Uvalue{0, true};
scale MP_Batt_UScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_Batt_UCalibration {0, powint(10, DIGETS)};
IO MP_Batt_U {analoginput, (const char *)MP_Batt_UName, MP_Batt_U_TYPE, MP_Batt_U_PIN, "V", MP_Batt_U_GAIN, &MP_Batt_UScale, &MP_Batt_Uvalue, &MP_Batt_UCalibration};
#endif
#if MP_C1_EXISTS == true
analogvalue MP_C1value{0, true};
scale MP_C1Scale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_C1Calibration {0, powint(10, DIGETS)};
IO MP_C1 {analoginput, (const char *)MP_C1Name, MP_C1_TYPE, MP_C1_PIN, "V", MP_C1_GAIN, &MP_C1Scale, &MP_C1value, &MP_C1Calibration};
#endif
#if MP_C2_EXISTS == true
analogvalue MP_C2value{0, true};
scale MP_C2Scale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_C2Calibration {0, powint(10, DIGETS)};
IO MP_C2 {analoginput, (const char *)MP_C2Name, MP_C2_TYPE, MP_C2_PIN, "V", MP_C2_GAIN, &MP_C2Scale, &MP_C2value, &MP_C2Calibration};
#endif
#if MP_C3_EXISTS == true
analogvalue MP_C3value{0, true};
scale MP_C3Scale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_C3Calibration {0, powint(10, DIGETS)};
IO MP_C3 {analoginput, (const char *)MP_C3Name, MP_C3_TYPE, MP_C3_PIN, "V", MP_C3_GAIN, &MP_C3Scale, &MP_C3value, &MP_C3Calibration};
#endif
#if MP_C4_EXISTS == true
analogvalue MP_C4value{0, true};
scale MP_C4Scale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_C4Calibration {0, powint(10, DIGETS)};
IO MP_C4 {analoginput, (const char *)MP_C4Name, MP_C4_TYPE, MP_C4_PIN, "V", MP_C4_GAIN, &MP_C4Scale, &MP_C4value, &MP_C4Calibration};
#endif
#if MP_Charge_EXISTS == true
analogvalue MP_Chargevalue{0, true};
scale MP_ChargeScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_ChargeCalibration {0, powint(10, DIGETS)};
IO MP_Charge {analoginput, (const char *)MP_ChargeName, MP_Charge_TYPE, MP_Charge_PIN, "V", MP_Charge_GAIN, &MP_ChargeScale, &MP_Chargevalue, &MP_ChargeCalibration};
#endif
#if MP_Load_sw_U_EXISTS == true
analogvalue MP_Load_sw_Uvalue{0, true};
scale MP_Load_sw_UScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_Load_sw_UCalibration {0, powint(10, DIGETS)};
IO MP_Load_sw_U {analoginput, (const char *)MP_Load_sw_UName, MP_Load_sw_U_TYPE, MP_Load_sw_U_PIN, "V", MP_Load_sw_U_GAIN, &MP_Load_sw_UScale, &MP_Load_sw_Uvalue, &MP_Load_sw_UCalibration};
#endif
#if MP_Load_U_EXISTS == true
analogvalue MP_Load_Uvalue{0, true};
scale MP_Load_UScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration MP_Load_UCalibration {0, powint(10, DIGETS)};
IO MP_Load_U {analoginput, (const char *)MP_Load_UName, MP_Load_U_TYPE, MP_Load_U_PIN, "V", MP_Load_U_GAIN, &MP_Load_UScale, &MP_Load_Uvalue, &MP_Load_UCalibration};
#endif
#if VREF_INT_EXISTS == true
analogvalue VREF_INTvalue{3, true};
scale VREF_INTScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration VREF_INTCalibration {0, powint(10, DIGETS)};
IO VREF_INT {analoginput, (const char *)VREF_INTName, VREF_INT_TYPE, VREF_INT_PIN, "V", VREF_INT_GAIN, &VREF_INTScale, &VREF_INTvalue, &VREF_INTCalibration};
#endif

#if Load_switched_Switch_EXISTS == true
digitalvalue Load_switched_Switchvalue{false, true};
IO Load_switched_Switch {digitalinput, (const char *)Load_switched_SwitchName, Load_switched_Switch_TYPE, Load_switched_Switch_PIN, true, &Load_switched_Switchvalue};
#endif
#if Main_Switch_EXISTS == true
digitalvalue Main_Switchvalue{false, true};
IO Main_Switch {digitalinput, (const char *)Main_SwitchName, Main_Switch_TYPE, Main_Switch_PIN, true, &Main_Switchvalue};
#endif
#if DIP1_EXISTS == true
digitalvalue DIP1value{false, true};
IO DIP1 {digitalinput, (const char *)DIP1Name, DIP1_TYPE, DIP1_PIN, false, &DIP1value};
#endif
#if DIP2_EXISTS == true
digitalvalue DIP2value{false, true};
IO DIP2 {digitalinput, (const char *)DIP2Name, DIP2_TYPE, DIP2_PIN, false, &DIP2value};
#endif
#if DIP3_EXISTS == true
digitalvalue DIP3value{false, true};
IO DIP3 {digitalinput, (const char *)DIP3Name, DIP3_TYPE, DIP3_PIN, false, &DIP3value};
#endif
#if Temp_EXISTS == true
digitalvalue Tempvalue{false, true};
IO Temp {digitalinput, (const char *)TempName, Temp_TYPE, Temp_PIN, false, &Tempvalue};
#endif
#if DB01_EXISTS == true
digitalvalue DB01value{false, true};
IO DB01 {digitalinput, (const char *)DB01Name, DB01_TYPE, DB01_PIN, false, &DB01value};
#endif
#if DB02_EXISTS == true
digitalvalue DB02value{false, true};
IO DB02 {digitalinput, (const char *)DB02Name, DB02_TYPE, DB02_PIN, false, &DB02value};
#endif
#if DB03_EXISTS == true
digitalvalue DB03value{false, true};
IO DB03 {digitalinput, (const char *)DB03Name, DB03_TYPE, DB03_PIN, false, &DB03value};
#endif
#if DB04_EXISTS == true
digitalvalue DB04value{false, true};
IO DB04 {digitalinput, (const char *)DB04Name, DB04_TYPE, DB04_PIN, false, &DB04value};
#endif

#if BU_C1_EXISTS == true
digitalvalue BU_C1value{false, false};
IO BU_C1 {digitaloutput, (const char *)BU_C1Name, BU_C1_TYPE, BU_C1_PIN, false, &BU_C1value};
#endif
#if BU_C2_EXISTS == true
digitalvalue BU_C2value{false, false};
IO BU_C2 {digitaloutput, (const char *)BU_C2Name, BU_C2_TYPE, BU_C2_PIN, false, &BU_C2value};
#endif
#if BU_C3_EXISTS == true
digitalvalue BU_C3value{false, false};
IO BU_C3 {digitaloutput, (const char *)BU_C3Name, BU_C3_TYPE, BU_C3_PIN, false, &BU_C3value};
#endif
#if BU_C4_EXISTS == true
digitalvalue BU_C4value{false, false};
IO BU_C4 {digitaloutput, (const char *)BU_C4Name, BU_C4_TYPE, BU_C4_PIN, false, &BU_C4value};
#endif
#if Charge_disconnect_EXISTS == true
digitalvalue Charge_disconnectvalue{true, false};
IO Charge_disconnect {digitaloutput, (const char *)Charge_disconnectName, Charge_disconnect_TYPE, Charge_disconnect_PIN, false, &Charge_disconnectvalue};
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
digitalvalue Charge_Disconnect_Alarmvalue{false, false};
IO Charge_Disconnect_Alarm {digitaloutput, (const char *)Charge_Disconnect_AlarmName, Charge_Disconnect_Alarm_TYPE, Charge_Disconnect_Alarm_PIN, false, &Charge_Disconnect_Alarmvalue};
#endif
#if GPO_Charge_EXISTS == true
digitalvalue GPO_Chargevalue{true, false};
IO GPO_Charge {digitaloutput, (const char *)GPO_ChargeName, GPO_Charge_TYPE, GPO_Charge_PIN, false, &GPO_Chargevalue};
#endif
#if GPO_Load_EXISTS == true
digitalvalue GPO_Loadvalue{true, false};
IO GPO_Load {digitaloutput, (const char *)GPO_LoadName, GPO_Load_TYPE, GPO_Load_PIN, false, &GPO_Loadvalue};
#endif
#if GPO_Load_sw_EXISTS == true
digitalvalue GPO_Load_swvalue{true, false};
IO GPO_Load_sw {digitaloutput, (const char *)GPO_Load_swName, GPO_Load_sw_TYPE, GPO_Load_sw_PIN, false, &GPO_Load_swvalue};
#endif
#if LED1_EXISTS == true
digitalvalue LED1value{false, false};
IO LED1 {digitaloutput, (const char *)LED1Name, LED1_TYPE, LED1_PIN, false, &LED1value};
#endif
#if LED2_EXISTS == true
digitalvalue LED2value{false, false};
IO LED2 {digitaloutput, (const char *)LED2Name, LED2_TYPE, LED2_PIN, false, &LED2value};
#endif
#if LED3_EXISTS == true
digitalvalue LED3value{false, false};
IO LED3 {digitaloutput, (const char *)LED3Name, LED3_TYPE, LED3_PIN, false, &LED3value};
#endif
#if LED4_EXISTS == true
digitalvalue LED4value{false, false};
IO LED4 {digitaloutput, (const char *)LED4Name, LED4_TYPE, LED4_PIN, false, &LED4value};
#endif
#if LED5_EXISTS == true
digitalvalue LED5value{false, false};
IO LED5 {digitaloutput, (const char *)LED5Name, LED5_TYPE, LED5_PIN, false, &LED5value};
#endif
#if Load_disconnect_EXISTS == true
digitalvalue Load_disconnectvalue{true, false};
IO Load_disconnect {digitaloutput, (const char *)Load_disconnectName, Load_disconnect_TYPE, Load_disconnect_PIN, false, &Load_disconnectvalue};
#endif
#if Load_Disconnect_Alarm_EXISTS == true
digitalvalue Load_Disconnect_Alarmvalue{false, false};
IO Load_Disconnect_Alarm {digitaloutput, (const char *)Load_Disconnect_AlarmName, Load_Disconnect_Alarm_TYPE, Load_Disconnect_Alarm_PIN, false, &Load_Disconnect_Alarmvalue};
#endif
#if Main_On_EXISTS == true
digitalvalue Main_Onvalue{false, false};
IO Main_On {digitaloutput, (const char *)Main_OnName, Main_On_TYPE, Main_On_PIN, false, &Main_Onvalue};
#endif
#if MR_Off_EXISTS == true
digitalvalue MR_Offvalue{false, false};
IO MR_Off {digitaloutput, (const char *)MR_OffName, MR_Off_TYPE, MR_Off_PIN, false, &MR_Offvalue};
#endif
#if MR_On_EXISTS == true
digitalvalue MR_Onvalue{false, false};
IO MR_On {digitaloutput, (const char *)MR_OnName, MR_On_TYPE, MR_On_PIN, false, &MR_Onvalue};
#endif
#if Sub_ON_EXISTS == true
digitalvalue Sub_ONvalue{false, false};
IO Sub_ON {digitaloutput, (const char *)Sub_ONName, Sub_ON_TYPE, Sub_ON_PIN, false, &Sub_ONvalue};
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
digitalvalue VE_Bus_BMSChargeDisconnectvalue{true, false};
IO VE_Bus_BMSChargeDisconnect {digitaloutput, (const char *)VE_Bus_BMSChargeDisconnectName, VE_Bus_BMSChargeDisconnect_TYPE, VE_Bus_BMSChargeDisconnect_PIN, false, &VE_Bus_BMSChargeDisconnectvalue};
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
digitalvalue VE_Bus_BMSLoadDisconnectvalue{true, false};
IO VE_Bus_BMSLoadDisconnect {digitaloutput, (const char *)VE_Bus_BMSLoadDisconnectName, VE_Bus_BMSLoadDisconnect_TYPE, VE_Bus_BMSLoadDisconnect_PIN, false, &VE_Bus_BMSLoadDisconnectvalue};
#endif
#if GPO_1_EXISTS == true
digitalvalue GPO_1value{false, false};
IO GPO_1 {digitaloutput, (const char *)GPO_1Name, GPO_1_TYPE, GPO_1_PIN, false, &GPO_1value};
#endif
#if GPO_2_EXISTS == true
digitalvalue GPO_2value{false, false};
IO GPO_2 {digitaloutput, (const char *)GPO_2Name, GPO_2_TYPE, GPO_2_PIN, false, &GPO_2value};
#endif
#if GPO_3_EXISTS == true
digitalvalue GPO_3value{false, false};
IO GPO_3 {digitaloutput, (const char *)GPO_3Name, GPO_3_TYPE, GPO_3_PIN, false, &GPO_3value};
#endif
#if GPO_4_EXISTS == true
digitalvalue GPO_4value{false, false};
IO GPO_4 {digitaloutput, (const char *)GPO_4Name, GPO_4_TYPE, GPO_4_PIN, false, &GPO_4value};
#endif
#if DB05_EXISTS == true
digitalvalue DB05value{false, false};
IO DB05 {digitaloutput, (const char *)DB05Name, DB05_TYPE, DB05_PIN, false, &DB05value};
#endif
#if DB06_EXISTS == true
digitalvalue DB06value{false, false};
IO DB06 {digitaloutput, (const char *)DB06Name, DB06_TYPE, DB06_PIN, false, &DB06value};
#endif
#if DB07_EXISTS == true
digitalvalue DB07value{false, false};
IO DB07 {digitaloutput, (const char *)DB07Name, DB07_TYPE, DB07_PIN, false, &DB07value};
#endif
#if DB08_EXISTS == true
digitalvalue DB08value{false, false};
IO DB08 {digitaloutput, (const char *)DB08Name, DB08_TYPE, DB08_PIN, false, &DB08value};
#endif

#if Vrev3V_EXISTS == true
analogvalue Vrev3Vvalue{3, false};
scale Vrev3VScale{SCALE(0, 0, 1, 1, DIGETS, 0)};
calibration Vrev3VCalibration {0, powint(10, DIGETS)};
IO Vrev3V {analogoutput, (const char *)Vrev3VName, Vrev3V_TYPE, Vrev3V_PIN, "V", Vrev3V_GAIN, &Vrev3VScale, &Vrev3Vvalue, &Vrev3VCalibration};
#endif