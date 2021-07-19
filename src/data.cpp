#include "IO.h"
#if AD_Charge_EXISTS == true
const struct IOdata AD_Chargedata {AD_Charge_PIN, AD_Charge_GAIN, (const char *) &AD_ChargeName, "A", analoginput, AD_Charge_INVERT, AD_Charge_TYPE};
analogvalue AD_Chargevalue{0, true};
const struct scaledata AD_Chargescaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale AD_ChargeScale{&AD_Chargescaledata};
calibration AD_ChargeCalibration {0};
IO AD_Charge {&AD_Chargedata, &AD_Chargevalue, &AD_ChargeCalibration};
#endif
#if AD_Load_EXISTS == true
const struct IOdata AD_Loaddata {AD_Load_PIN, AD_Load_GAIN, (const char *) &AD_LoadName, "A", analoginput, AD_Load_INVERT, AD_Load_TYPE};
analogvalue AD_Loadvalue{0, true};
const struct scaledata AD_Loadscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale AD_LoadScale{&AD_Loadscaledata};
calibration AD_LoadCalibration {8};
IO AD_Load {&AD_Loaddata, &AD_Loadvalue, &AD_LoadCalibration};
#endif
#if AD_Load_sw_EXISTS == true
const struct IOdata AD_Load_swdata {AD_Load_sw_PIN, AD_Load_sw_GAIN, (const char *) &AD_Load_swName, "A", analoginput, AD_Load_sw_INVERT, AD_Load_sw_TYPE};
analogvalue AD_Load_swvalue{0, true};
const struct scaledata AD_Load_swscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale AD_Load_swScale{&AD_Load_swscaledata};
calibration AD_Load_swCalibration {16};
IO AD_Load_sw {&AD_Load_swdata, &AD_Load_swvalue, &AD_Load_swCalibration};
#endif
#if AD_Shunt_EXISTS == true
const struct IOdata AD_Shuntdata {AD_Shunt_PIN, AD_Shunt_GAIN, (const char *) &AD_ShuntName, "A", analoginput, AD_Shunt_INVERT, AD_Shunt_TYPE};
analogvalue AD_Shuntvalue{0, true};
const struct scaledata AD_Shuntscaledata{SCALE(5, -2000, 25, 2000, DIGETS_F, EX1)};
scale AD_ShuntScale{&AD_Shuntscaledata};
calibration AD_ShuntCalibration {24};
IO AD_Shunt {&AD_Shuntdata, &AD_Shuntvalue, &AD_ShuntCalibration};
#endif
#if AD_Virtual_Gnd_EXISTS == true
const struct IOdata AD_Virtual_Gnddata {AD_Virtual_Gnd_PIN, AD_Virtual_Gnd_GAIN, (const char *) &AD_Virtual_GndName, "V", analoginput, AD_Virtual_Gnd_INVERT, AD_Virtual_Gnd_TYPE};
analogvalue AD_Virtual_Gndvalue{0, true};
const struct scaledata AD_Virtual_Gndscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale AD_Virtual_GndScale{&AD_Virtual_Gndscaledata};
calibration AD_Virtual_GndCalibration {32};
IO AD_Virtual_Gnd {&AD_Virtual_Gnddata, &AD_Virtual_Gndvalue, &AD_Virtual_GndCalibration};
#endif
#if CPU_TEMP_EXISTS == true
const struct IOdata CPU_TEMPdata {CPU_TEMP_PIN, CPU_TEMP_GAIN, (const char *) &CPU_TEMPName, "°C", analoginput, CPU_TEMP_INVERT, CPU_TEMP_TYPE};
analogvalue CPU_TEMPvalue{0, true};
const struct scaledata CPU_TEMPscaledata{SCALE((*TEMPSENSOR_CAL1_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * powint(10, 0), (TEMPSENSOR_CAL1_TEMP) * powint(10, 0), (*TEMPSENSOR_CAL2_ADDR * powint(10, DIGETS) * 3 / (powint(2, ANALOGRESULUTION) - 1)) * powint(10, 0), (TEMPSENSOR_CAL2_TEMP) * powint(10, 0), DIGETS_F, EX0)};
scale CPU_TEMPScale{&CPU_TEMPscaledata};
calibration CPU_TEMPCalibration {40};
IO CPU_TEMP {&CPU_TEMPdata, &CPU_TEMPvalue, &CPU_TEMPCalibration};
#endif
#if MP_Batt_U_EXISTS == true
const struct IOdata MP_Batt_Udata {MP_Batt_U_PIN, MP_Batt_U_GAIN, (const char *) &MP_Batt_UName, "V", analoginput, MP_Batt_U_INVERT, MP_Batt_U_TYPE};
analogvalue MP_Batt_Uvalue{0, true};
const struct scaledata MP_Batt_Uscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_Batt_UScale{&MP_Batt_Uscaledata};
calibration MP_Batt_UCalibration {48};
IO MP_Batt_U {&MP_Batt_Udata, &MP_Batt_Uvalue, &MP_Batt_UCalibration};
#endif
#if MP_C1_EXISTS == true
const struct IOdata MP_C1data {MP_C1_PIN, MP_C1_GAIN, (const char *) &MP_C1Name, "V", analoginput, MP_C1_INVERT, MP_C1_TYPE};
analogvalue MP_C1value{0, true};
const struct scaledata MP_C1scaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_C1Scale{&MP_C1scaledata};
calibration MP_C1Calibration {56};
IO MP_C1 {&MP_C1data, &MP_C1value, &MP_C1Calibration};
#endif
#if MP_C2_EXISTS == true
const struct IOdata MP_C2data {MP_C2_PIN, MP_C2_GAIN, (const char *) &MP_C2Name, "V", analoginput, MP_C2_INVERT, MP_C2_TYPE};
analogvalue MP_C2value{0, true};
const struct scaledata MP_C2scaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_C2Scale{&MP_C2scaledata};
calibration MP_C2Calibration {64};
IO MP_C2 {&MP_C2data, &MP_C2value, &MP_C2Calibration};
#endif
#if MP_C3_EXISTS == true
const struct IOdata MP_C3data {MP_C3_PIN, MP_C3_GAIN, (const char *) &MP_C3Name, "V", analoginput, MP_C3_INVERT, MP_C3_TYPE};
analogvalue MP_C3value{0, true};
const struct scaledata MP_C3scaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_C3Scale{&MP_C3scaledata};
calibration MP_C3Calibration {72};
IO MP_C3 {&MP_C3data, &MP_C3value, &MP_C3Calibration};
#endif
#if MP_C4_EXISTS == true
const struct IOdata MP_C4data {MP_C4_PIN, MP_C4_GAIN, (const char *) &MP_C4Name, "V", analoginput, MP_C4_INVERT, MP_C4_TYPE};
analogvalue MP_C4value{0, true};
const struct scaledata MP_C4scaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_C4Scale{&MP_C4scaledata};
calibration MP_C4Calibration {80};
IO MP_C4 {&MP_C4data, &MP_C4value, &MP_C4Calibration};
#endif
#if MP_Charge_EXISTS == true
const struct IOdata MP_Chargedata {MP_Charge_PIN, MP_Charge_GAIN, (const char *) &MP_ChargeName, "V", analoginput, MP_Charge_INVERT, MP_Charge_TYPE};
analogvalue MP_Chargevalue{0, true};
const struct scaledata MP_Chargescaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_ChargeScale{&MP_Chargescaledata};
calibration MP_ChargeCalibration {88};
IO MP_Charge {&MP_Chargedata, &MP_Chargevalue, &MP_ChargeCalibration};
#endif
#if MP_Load_sw_U_EXISTS == true
const struct IOdata MP_Load_sw_Udata {MP_Load_sw_U_PIN, MP_Load_sw_U_GAIN, (const char *) &MP_Load_sw_UName, "V", analoginput, MP_Load_sw_U_INVERT, MP_Load_sw_U_TYPE};
analogvalue MP_Load_sw_Uvalue{0, true};
const struct scaledata MP_Load_sw_Uscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_Load_sw_UScale{&MP_Load_sw_Uscaledata};
calibration MP_Load_sw_UCalibration {96};
IO MP_Load_sw_U {&MP_Load_sw_Udata, &MP_Load_sw_Uvalue, &MP_Load_sw_UCalibration};
#endif
#if MP_Load_U_EXISTS == true
const struct IOdata MP_Load_Udata {MP_Load_U_PIN, MP_Load_U_GAIN, (const char *) &MP_Load_UName, "V", analoginput, MP_Load_U_INVERT, MP_Load_U_TYPE};
analogvalue MP_Load_Uvalue{0, true};
const struct scaledata MP_Load_Uscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale MP_Load_UScale{&MP_Load_Uscaledata};
calibration MP_Load_UCalibration {104};
IO MP_Load_U {&MP_Load_Udata, &MP_Load_Uvalue, &MP_Load_UCalibration};
#endif
#if VREF_INT_EXISTS == true
const struct IOdata VREF_INTdata {VREF_INT_PIN, VREF_INT_GAIN, (const char *) &VREF_INTName, "V", analoginput, VREF_INT_INVERT, VREF_INT_TYPE};
analogvalue VREF_INTvalue{3, true};
const struct scaledata VREF_INTscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale VREF_INTScale{&VREF_INTscaledata};
calibration VREF_INTCalibration {112};
IO VREF_INT {&VREF_INTdata, &VREF_INTvalue, &VREF_INTCalibration};
#endif
#if Load_switched_Switch_EXISTS == true
const struct IOdata Load_switched_Switchdata {Load_switched_Switch_PIN, Load_switched_Switch_GAIN, (const char *) &Load_switched_SwitchName, "", digitalinput, Load_switched_Switch_INVERT, Load_switched_Switch_TYPE};
digitalvalue Load_switched_Switchvalue{false, true};
IO Load_switched_Switch {&Load_switched_Switchdata, &Load_switched_Switchvalue, true};
#endif
#if Main_Switch_EXISTS == true
const struct IOdata Main_Switchdata {Main_Switch_PIN, Main_Switch_GAIN, (const char *) &Main_SwitchName, "", digitalinput, Main_Switch_INVERT, Main_Switch_TYPE};
digitalvalue Main_Switchvalue{false, true};
IO Main_Switch {&Main_Switchdata, &Main_Switchvalue, true};
#endif
#if DIP1_EXISTS == true
const struct IOdata DIP1data {DIP1_PIN, DIP1_GAIN, (const char *) &DIP1Name, "", digitalinput, DIP1_INVERT, DIP1_TYPE};
digitalvalue DIP1value{false, true};
IO DIP1 {&DIP1data, &DIP1value, false};
#endif
#if DIP2_EXISTS == true
const struct IOdata DIP2data {DIP2_PIN, DIP2_GAIN, (const char *) &DIP2Name, "", digitalinput, DIP2_INVERT, DIP2_TYPE};
digitalvalue DIP2value{false, true};
IO DIP2 {&DIP2data, &DIP2value, false};
#endif
#if DIP3_EXISTS == true
const struct IOdata DIP3data {DIP3_PIN, DIP3_GAIN, (const char *) &DIP3Name, "", digitalinput, DIP3_INVERT, DIP3_TYPE};
digitalvalue DIP3value{false, true};
IO DIP3 {&DIP3data, &DIP3value, false};
#endif
#if Temp_EXISTS == true
const struct IOdata Tempdata {Temp_PIN, Temp_GAIN, (const char *) &TempName, "", digitalinput, Temp_INVERT, Temp_TYPE};
digitalvalue Tempvalue{false, true};
IO Temp {&Tempdata, &Tempvalue, false};
#endif
#if DB01_EXISTS == true
const struct IOdata DB01data {DB01_PIN, DB01_GAIN, (const char *) &DB01Name, "", digitalinput, DB01_INVERT, DB01_TYPE};
digitalvalue DB01value{false, true};
IO DB01 {&DB01data, &DB01value, false};
#endif
#if DB02_EXISTS == true
const struct IOdata DB02data {DB02_PIN, DB02_GAIN, (const char *) &DB02Name, "", digitalinput, DB02_INVERT, DB02_TYPE};
digitalvalue DB02value{false, true};
IO DB02 {&DB02data, &DB02value, false};
#endif
#if DB03_EXISTS == true
const struct IOdata DB03data {DB03_PIN, DB03_GAIN, (const char *) &DB03Name, "", digitalinput, DB03_INVERT, DB03_TYPE};
digitalvalue DB03value{false, true};
IO DB03 {&DB03data, &DB03value, false};
#endif
#if DB04_EXISTS == true
const struct IOdata DB04data {DB04_PIN, DB04_GAIN, (const char *) &DB04Name, "", digitalinput, DB04_INVERT, DB04_TYPE};
digitalvalue DB04value{false, true};
IO DB04 {&DB04data, &DB04value, false};
#endif
#if BU_C1_EXISTS == true
const struct IOdata BU_C1data {BU_C1_PIN, BU_C1_GAIN, (const char *) &BU_C1Name, "", digitaloutput, BU_C1_INVERT, BU_C1_TYPE};
digitalvalue BU_C1value{false, false};
IO BU_C1 {&BU_C1data, &BU_C1value, false};
#endif
#if BU_C2_EXISTS == true
const struct IOdata BU_C2data {BU_C2_PIN, BU_C2_GAIN, (const char *) &BU_C2Name, "", digitaloutput, BU_C2_INVERT, BU_C2_TYPE};
digitalvalue BU_C2value{false, false};
IO BU_C2 {&BU_C2data, &BU_C2value, false};
#endif
#if BU_C3_EXISTS == true
const struct IOdata BU_C3data {BU_C3_PIN, BU_C3_GAIN, (const char *) &BU_C3Name, "", digitaloutput, BU_C3_INVERT, BU_C3_TYPE};
digitalvalue BU_C3value{false, false};
IO BU_C3 {&BU_C3data, &BU_C3value, false};
#endif
#if BU_C4_EXISTS == true
const struct IOdata BU_C4data {BU_C4_PIN, BU_C4_GAIN, (const char *) &BU_C4Name, "", digitaloutput, BU_C4_INVERT, BU_C4_TYPE};
digitalvalue BU_C4value{false, false};
IO BU_C4 {&BU_C4data, &BU_C4value, false};
#endif
#if Charge_disconnect_EXISTS == true
const struct IOdata Charge_disconnectdata {Charge_disconnect_PIN, Charge_disconnect_GAIN, (const char *) &Charge_disconnectName, "", digitaloutput, Charge_disconnect_INVERT, Charge_disconnect_TYPE};
digitalvalue Charge_disconnectvalue{true, false};
IO Charge_disconnect {&Charge_disconnectdata, &Charge_disconnectvalue, false};
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
const struct IOdata Charge_Disconnect_Alarmdata {Charge_Disconnect_Alarm_PIN, Charge_Disconnect_Alarm_GAIN, (const char *) &Charge_Disconnect_AlarmName, "", digitaloutput, Charge_Disconnect_Alarm_INVERT, Charge_Disconnect_Alarm_TYPE};
digitalvalue Charge_Disconnect_Alarmvalue{false, false};
IO Charge_Disconnect_Alarm {&Charge_Disconnect_Alarmdata, &Charge_Disconnect_Alarmvalue, false};
#endif
#if GPO_Charge_EXISTS == true
const struct IOdata GPO_Chargedata {GPO_Charge_PIN, GPO_Charge_GAIN, (const char *) &GPO_ChargeName, "", digitaloutput, GPO_Charge_INVERT, GPO_Charge_TYPE};
digitalvalue GPO_Chargevalue{true, false};
IO GPO_Charge {&GPO_Chargedata, &GPO_Chargevalue, false};
#endif
#if GPO_Load_EXISTS == true
const struct IOdata GPO_Loaddata {GPO_Load_PIN, GPO_Load_GAIN, (const char *) &GPO_LoadName, "", digitaloutput, GPO_Load_INVERT, GPO_Load_TYPE};
digitalvalue GPO_Loadvalue{true, false};
IO GPO_Load {&GPO_Loaddata, &GPO_Loadvalue, false};
#endif
#if GPO_Load_sw_EXISTS == true
const struct IOdata GPO_Load_swdata {GPO_Load_sw_PIN, GPO_Load_sw_GAIN, (const char *) &GPO_Load_swName, "", digitaloutput, GPO_Load_sw_INVERT, GPO_Load_sw_TYPE};
digitalvalue GPO_Load_swvalue{true, false};
IO GPO_Load_sw {&GPO_Load_swdata, &GPO_Load_swvalue, false};
#endif
#if LED1_EXISTS == true
const struct IOdata LED1data {LED1_PIN, LED1_GAIN, (const char *) &LED1Name, "", digitaloutput, LED1_INVERT, LED1_TYPE};
digitalvalue LED1value{false, false};
IO LED1 {&LED1data, &LED1value, false};
#endif
#if LED2_EXISTS == true
const struct IOdata LED2data {LED2_PIN, LED2_GAIN, (const char *) &LED2Name, "", digitaloutput, LED2_INVERT, LED2_TYPE};
digitalvalue LED2value{false, false};
IO LED2 {&LED2data, &LED2value, false};
#endif
#if LED3_EXISTS == true
const struct IOdata LED3data {LED3_PIN, LED3_GAIN, (const char *) &LED3Name, "", digitaloutput, LED3_INVERT, LED3_TYPE};
digitalvalue LED3value{false, false};
IO LED3 {&LED3data, &LED3value, false};
#endif
#if LED4_EXISTS == true
const struct IOdata LED4data {LED4_PIN, LED4_GAIN, (const char *) &LED4Name, "", digitaloutput, LED4_INVERT, LED4_TYPE};
digitalvalue LED4value{false, false};
IO LED4 {&LED4data, &LED4value, false};
#endif
#if LED5_EXISTS == true
const struct IOdata LED5data {LED5_PIN, LED5_GAIN, (const char *) &LED5Name, "", digitaloutput, LED5_INVERT, LED5_TYPE};
digitalvalue LED5value{false, false};
IO LED5 {&LED5data, &LED5value, false};
#endif
#if Load_disconnect_EXISTS == true
const struct IOdata Load_disconnectdata {Load_disconnect_PIN, Load_disconnect_GAIN, (const char *) &Load_disconnectName, "", digitaloutput, Load_disconnect_INVERT, Load_disconnect_TYPE};
digitalvalue Load_disconnectvalue{true, false};
IO Load_disconnect {&Load_disconnectdata, &Load_disconnectvalue, false};
#endif
#if Load_Disconnect_Alarm_EXISTS == true
const struct IOdata Load_Disconnect_Alarmdata {Load_Disconnect_Alarm_PIN, Load_Disconnect_Alarm_GAIN, (const char *) &Load_Disconnect_AlarmName, "", digitaloutput, Load_Disconnect_Alarm_INVERT, Load_Disconnect_Alarm_TYPE};
digitalvalue Load_Disconnect_Alarmvalue{false, false};
IO Load_Disconnect_Alarm {&Load_Disconnect_Alarmdata, &Load_Disconnect_Alarmvalue, false};
#endif
#if Main_On_EXISTS == true
const struct IOdata Main_Ondata {Main_On_PIN, Main_On_GAIN, (const char *) &Main_OnName, "", digitaloutput, Main_On_INVERT, Main_On_TYPE};
digitalvalue Main_Onvalue{false, false};
IO Main_On {&Main_Ondata, &Main_Onvalue, false};
#endif
#if MR_Off_EXISTS == true
const struct IOdata MR_Offdata {MR_Off_PIN, MR_Off_GAIN, (const char *) &MR_OffName, "", digitaloutput, MR_Off_INVERT, MR_Off_TYPE};
digitalvalue MR_Offvalue{false, false};
IO MR_Off {&MR_Offdata, &MR_Offvalue, false};
#endif
#if MR_On_EXISTS == true
const struct IOdata MR_Ondata {MR_On_PIN, MR_On_GAIN, (const char *) &MR_OnName, "", digitaloutput, MR_On_INVERT, MR_On_TYPE};
digitalvalue MR_Onvalue{false, false};
IO MR_On {&MR_Ondata, &MR_Onvalue, false};
#endif
#if Sub_ON_EXISTS == true
const struct IOdata Sub_ONdata {Sub_ON_PIN, Sub_ON_GAIN, (const char *) &Sub_ONName, "", digitaloutput, Sub_ON_INVERT, Sub_ON_TYPE};
digitalvalue Sub_ONvalue{false, false};
IO Sub_ON {&Sub_ONdata, &Sub_ONvalue, false};
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
const struct IOdata VE_Bus_BMSChargeDisconnectdata {VE_Bus_BMSChargeDisconnect_PIN, VE_Bus_BMSChargeDisconnect_GAIN, (const char *) &VE_Bus_BMSChargeDisconnectName, "", digitaloutput, VE_Bus_BMSChargeDisconnect_INVERT, VE_Bus_BMSChargeDisconnect_TYPE};
digitalvalue VE_Bus_BMSChargeDisconnectvalue{true, false};
IO VE_Bus_BMSChargeDisconnect {&VE_Bus_BMSChargeDisconnectdata, &VE_Bus_BMSChargeDisconnectvalue, false};
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
const struct IOdata VE_Bus_BMSLoadDisconnectdata {VE_Bus_BMSLoadDisconnect_PIN, VE_Bus_BMSLoadDisconnect_GAIN, (const char *) &VE_Bus_BMSLoadDisconnectName, "", digitaloutput, VE_Bus_BMSLoadDisconnect_INVERT, VE_Bus_BMSLoadDisconnect_TYPE};
digitalvalue VE_Bus_BMSLoadDisconnectvalue{true, false};
IO VE_Bus_BMSLoadDisconnect {&VE_Bus_BMSLoadDisconnectdata, &VE_Bus_BMSLoadDisconnectvalue, false};
#endif
#if GPO_1_EXISTS == true
const struct IOdata GPO_1data {GPO_1_PIN, GPO_1_GAIN, (const char *) &GPO_1Name, "", digitaloutput, GPO_1_INVERT, GPO_1_TYPE};
digitalvalue GPO_1value{false, false};
IO GPO_1 {&GPO_1data, &GPO_1value, false};
#endif
#if GPO_2_EXISTS == true
const struct IOdata GPO_2data {GPO_2_PIN, GPO_2_GAIN, (const char *) &GPO_2Name, "", digitaloutput, GPO_2_INVERT, GPO_2_TYPE};
digitalvalue GPO_2value{false, false};
IO GPO_2 {&GPO_2data, &GPO_2value, false};
#endif
#if GPO_3_EXISTS == true
const struct IOdata GPO_3data {GPO_3_PIN, GPO_3_GAIN, (const char *) &GPO_3Name, "", digitaloutput, GPO_3_INVERT, GPO_3_TYPE};
digitalvalue GPO_3value{false, false};
IO GPO_3 {&GPO_3data, &GPO_3value, false};
#endif
#if GPO_4_EXISTS == true
const struct IOdata GPO_4data {GPO_4_PIN, GPO_4_GAIN, (const char *) &GPO_4Name, "", digitaloutput, GPO_4_INVERT, GPO_4_TYPE};
digitalvalue GPO_4value{false, false};
IO GPO_4 {&GPO_4data, &GPO_4value, false};
#endif
#if DB05_EXISTS == true
const struct IOdata DB05data {DB05_PIN, DB05_GAIN, (const char *) &DB05Name, "", digitaloutput, DB05_INVERT, DB05_TYPE};
digitalvalue DB05value{false, false};
IO DB05 {&DB05data, &DB05value, false};
#endif
#if DB06_EXISTS == true
const struct IOdata DB06data {DB06_PIN, DB06_GAIN, (const char *) &DB06Name, "", digitaloutput, DB06_INVERT, DB06_TYPE};
digitalvalue DB06value{false, false};
IO DB06 {&DB06data, &DB06value, false};
#endif
#if DB07_EXISTS == true
const struct IOdata DB07data {DB07_PIN, DB07_GAIN, (const char *) &DB07Name, "", digitaloutput, DB07_INVERT, DB07_TYPE};
digitalvalue DB07value{false, false};
IO DB07 {&DB07data, &DB07value, false};
#endif
#if DB08_EXISTS == true
const struct IOdata DB08data {DB08_PIN, DB08_GAIN, (const char *) &DB08Name, "", digitaloutput, DB08_INVERT, DB08_TYPE};
digitalvalue DB08value{false, false};
IO DB08 {&DB08data, &DB08value, false};
#endif
#if Vrev3V_EXISTS == true
const struct IOdata Vrev3Vdata {Vrev3V_PIN, Vrev3V_GAIN, (const char *) &Vrev3VName, "V", analogoutput, Vrev3V_INVERT, Vrev3V_TYPE};
analogvalue Vrev3Vvalue{3, false};
const struct scaledata Vrev3Vscaledata{SCALE(0, 0, 1, 1, DIGETS_F, EX0)};
scale Vrev3VScale{&Vrev3Vscaledata};
calibration Vrev3VCalibration {120};
IO Vrev3V {&Vrev3Vdata, &Vrev3Vvalue, &Vrev3VCalibration};
#endif