#include "lists.h"
#include "IO.h"
#include "data.h"

IO *const allios[]
{
#ifdef AD_Charge_EXISTS
        &AD_Charge,
#endif
#ifdef AD_Load_EXISTS
            &AD_Load,
#endif
#ifdef AD_Load_sw_EXISTS
            &AD_Load_sw,
#endif
#ifdef AD_Shunt_EXISTS
            &AD_Shunt,
#endif
#ifdef AD_Virtual_Gnd_EXISTS
            &AD_Virtual_Gnd,
#endif
#ifdef CPU_TEMP_EXISTS
            &CPU_TEMP,
#endif
#ifdef MP_Batt_U_EXISTS
            &MP_Batt_U,
#endif
#ifdef MP_C1_EXISTS
            &MP_C1,
#endif
#ifdef MP_C2_EXISTS
            &MP_C2,
#endif
#ifdef MP_C3_EXISTS
            &MP_C3,
#endif
#ifdef MP_C4_EXISTS
            &MP_C4,
#endif
#ifdef MP_Charge_EXISTS
            &MP_Charge,
#endif
#ifdef MP_Load_sw_U_EXISTS
            &MP_Load_sw_U,
#endif
#ifdef MP_Load_U_EXISTS
            &MP_Load_U,
#endif
#ifdef VREF_INT_EXISTS
            &VREF_INT,
#endif

#ifdef Load_switched_Switch_EXISTS
            &Load_switched_Switch,
#endif
#ifdef Main_Switch_EXISTS
            &Main_Switch,
#endif
#ifdef DIP1_EXISTS
            &DIP1,
#endif
#ifdef DIP2_EXISTS
            &DIP2,
#endif
#ifdef DIP3_EXISTS
            &DIP3,
#endif
#ifdef Temp_EXISTS
            &Temp,
#endif
#ifdef DB01_EXISTS
            &DB01,
#endif
#ifdef DB02_EXISTS
            &DB02,
#endif
#ifdef DB03_EXISTS
            &DB03,
#endif
#ifdef DB04_EXISTS
            &DB04,
#endif

#ifdef BU_C1_EXISTS
            &BU_C1,
#endif
#ifdef BU_C2_EXISTS
            &BU_C2,
#endif
#ifdef BU_C3_EXISTS
            &BU_C3,
#endif
#ifdef BU_C4_EXISTS
            &BU_C4,
#endif
#ifdef Charge_disconnect_EXISTS
            &Charge_disconnect,
#endif
#ifdef Charge_Disconnect_Alarm_EXISTS
            &Charge_Disconnect_Alarm,
#endif
#ifdef GPO_Charge_EXISTS
            &GPO_Charge,
#endif
#ifdef GPO_Load_EXISTS
            &GPO_Load,
#endif
#ifdef GPO_Load_sw_EXISTS
            &GPO_Load_sw,
#endif
#ifdef LED1_EXISTS
            &LED1,
#endif
#ifdef LED2_EXISTS
            &LED2,
#endif
#ifdef LED3_EXISTS
            &LED3,
#endif
#ifdef LED4_EXISTS
            &LED4,
#endif
#ifdef LED5_EXISTS
            &LED5,
#endif
#ifdef Load_disconnect_EXISTS
            &Load_disconnect,
#endif
#ifdef Load_Disconnect_Alarm_EXISTS
            &Load_Disconnect_Alarm,
#endif
#ifdef Main_On_EXISTS
            &Main_On,
#endif
#ifdef MR_Off_EXISTS
            &MR_Off,
#endif
#ifdef MR_On_EXISTS
            &MR_On,
#endif
#ifdef Sub_ON_EXISTS
            &Sub_ON,
#endif
#ifdef VE_Bus_BMSChargeDisconnect_EXISTS
            &VE_Bus_BMSChargeDisconnect,
#endif
#ifdef VE_Bus_BMSLoadDisconnect_EXISTS
            &VE_Bus_BMSLoadDisconnect,
#endif
#ifdef GPO_1_EXISTS
            &GPO_1,
#endif
#ifdef GPO_2_EXISTS
            &GPO_2,
#endif
#ifdef GPO_3_EXISTS
            &GPO_3,
#endif
#ifdef GPO_4_EXISTS
            &GPO_4,
#endif
#ifdef DB05_EXISTS
            &DB05,
#endif
#ifdef DB06_EXISTS
            &DB06,
#endif
#ifdef DB07_EXISTS
            &DB07,
#endif
#ifdef DB08_EXISTS
            &DB08,
#endif

#ifdef Vrev3V_EXISTS
            &Vrev3V,
#endif
            NULL
}; /* 
IO *const analoginputs[]
{

#ifdef AD_Charge_EXISTS
        &AD_Charge,
#endif
#ifdef AD_Load_EXISTS
            &AD_Load,
#endif
#ifdef AD_Load_sw_EXISTS
            &AD_Load_sw,
#endif
#ifdef AD_Shunt_EXISTS
            &AD_Shunt,
#endif
#ifdef AD_Virtual_Gnd_EXISTS
            &AD_Virtual_Gnd,
#endif
#ifdef CPU_TEMP_EXISTS
            &CPU_TEMP,
#endif
#ifdef MP_Batt_U_EXISTS
            &MP_Batt_U,
#endif
#ifdef MP_C1_EXISTS
            &MP_C1,
#endif
#ifdef MP_C2_EXISTS
            &MP_C2,
#endif
#ifdef MP_C3_EXISTS
            &MP_C3,
#endif
#ifdef MP_C4_EXISTS
            &MP_C4,
#endif
#ifdef MP_Charge_EXISTS
            &MP_Charge,
#endif
#ifdef MP_Load_sw_U_EXISTS
            &MP_Load_sw_U,
#endif
#ifdef MP_Load_U_EXISTS
            &MP_Load_U,
#endif
#ifdef VREF_INT_EXISTS
            &VREF_INT,
#endif
            NULL
};
IO *const analogoutputs[]
{

#ifdef Vrev3V_EXISTS
        &Vrev3V,
#endif
            NULL
};
IO *const digitalinputs[]
{

#ifdef Load_switched_Switch_EXISTS
        &Load_switched_Switch,
#endif
#ifdef Main_Switch_EXISTS
            &Main_Switch,
#endif
#ifdef DIP1_EXISTS
            &DIP1,
#endif
#ifdef DIP2_EXISTS
            &DIP2,
#endif
#ifdef DIP3_EXISTS
            &DIP3,
#endif
#ifdef Temp_EXISTS
            &Temp,
#endif
#ifdef DB01_EXISTS
            &DB01,
#endif
#ifdef DB02_EXISTS
            &DB02,
#endif
#ifdef DB03_EXISTS
            &DB03,
#endif
#ifdef DB04_EXISTS
            &DB04,
#endif
            NULL
};
IO *const digitaloutputs[]
{

#ifdef BU_C1_EXISTS
        &BU_C1,
#endif
#ifdef BU_C2_EXISTS
            &BU_C2,
#endif
#ifdef BU_C3_EXISTS
            &BU_C3,
#endif
#ifdef BU_C4_EXISTS
            &BU_C4,
#endif
#ifdef Charge_disconnect_EXISTS
            &Charge_disconnect,
#endif
#ifdef Charge_Disconnect_Alarm_EXISTS
            &Charge_Disconnect_Alarm,
#endif
#ifdef GPO_Charge_EXISTS
            &GPO_Charge,
#endif
#ifdef GPO_Load_EXISTS
            &GPO_Load,
#endif
#ifdef GPO_Load_sw_EXISTS
            &GPO_Load_sw,
#endif
#ifdef LED1_EXISTS
            &LED1,
#endif
#ifdef LED2_EXISTS
            &LED2,
#endif
#ifdef LED3_EXISTS
            &LED3,
#endif
#ifdef LED4_EXISTS
            &LED4,
#endif
#ifdef LED5_EXISTS
            &LED5,
#endif
#ifdef Load_disconnect_EXISTS
            &Load_disconnect,
#endif
#ifdef Load_Disconnect_Alarm_EXISTS
            &Load_Disconnect_Alarm,
#endif
#ifdef Main_On_EXISTS
            &Main_On,
#endif
#ifdef MR_Off_EXISTS
            &MR_Off,
#endif
#ifdef MR_On_EXISTS
            &MR_On,
#endif
#ifdef Sub_ON_EXISTS
            &Sub_ON,
#endif
#ifdef VE_Bus_BMSChargeDisconnect_EXISTS
            &VE_Bus_BMSChargeDisconnect,
#endif
#ifdef VE_Bus_BMSLoadDisconnect_EXISTS
            &VE_Bus_BMSLoadDisconnect,
#endif
#ifdef GPO_1_EXISTS
            &GPO_1,
#endif
#ifdef GPO_2_EXISTS
            &GPO_2,
#endif
#ifdef GPO_3_EXISTS
            &GPO_3,
#endif
#ifdef GPO_4_EXISTS
            &GPO_4,
#endif
#ifdef DB05_EXISTS
            &DB05,
#endif
#ifdef DB06_EXISTS
            &DB06,
#endif
#ifdef DB07_EXISTS
            &DB07,
#endif
#ifdef DB08_EXISTS
            &DB08,
#endif
            NULL
};
 */