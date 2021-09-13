#include "lists.h"
#include "IO.h"
#include "data.h"

IO *const allios[]
{
#if AD_Charge_EXISTS == true
        &AD_Charge,
#endif
#if AD_Load_EXISTS == true
            &AD_Load,
#endif
#if AD_Load_sw_EXISTS == true
            &AD_Load_sw,
#endif
#if AD_Shunt_EXISTS == true
            &AD_Shunt,
#endif
#if AD_Virtual_Gnd_EXISTS == true
            &AD_Virtual_Gnd,
#endif
#if CPU_TEMP_EXISTS == true
            &CPU_TEMP,
#endif
#if MP_Batt_U_EXISTS == true
            &MP_Batt_U,
#endif
#if MP_C1_EXISTS == true
            &MP_C1,
#endif
#if MP_C2_EXISTS == true
            &MP_C2,
#endif
#if MP_C3_EXISTS == true
            &MP_C3,
#endif
#if MP_C4_EXISTS == true
            &MP_C4,
#endif
#if MP_Charge_EXISTS == true
            &MP_Charge,
#endif
#if MP_Load_sw_U_EXISTS == true
            &MP_Load_sw_U,
#endif
#if MP_Load_U_EXISTS == true
            &MP_Load_U,
#endif
#if VREF_INT_EXISTS == true
            &VREF_INT,
#endif

#if Load_switched_Switch_EXISTS == true
            &Load_switched_Switch,
#endif
#if Main_Switch_EXISTS == true
            &Main_Switch,
#endif
#if DIP1_EXISTS == true
            &DIP1,
#endif
#if DIP2_EXISTS == true
            &DIP2,
#endif
#if DIP3_EXISTS == true
            &DIP3,
#endif
#if Temp_EXISTS == true
            &Temp,
#endif
#if DB01_EXISTS == true
            &DB01,
#endif
#if DB02_EXISTS == true
            &DB02,
#endif
#if DB03_EXISTS == true
            &DB03,
#endif
#if DB04_EXISTS == true
            &DB04,
#endif

#if BU_C1_EXISTS == true
            &BU_C1,
#endif
#if BU_C2_EXISTS == true
            &BU_C2,
#endif
#if BU_C3_EXISTS == true
            &BU_C3,
#endif
#if BU_C4_EXISTS == true
            &BU_C4,
#endif
#if Charge_disconnect_EXISTS == true
            &Charge_disconnect,
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
            &Charge_Disconnect_Alarm,
#endif
#if GPO_Charge_EXISTS == true
            &GPO_Charge,
#endif
#if GPO_Load_EXISTS == true
            &GPO_Load,
#endif
#if GPO_Load_sw_EXISTS == true
            &GPO_Load_sw,
#endif
#if LED1_EXISTS == true
            &LED1,
#endif
#if LED2_EXISTS == true
            &LED2,
#endif
#if LED3_EXISTS == true
            &LED3,
#endif
#if LED4_EXISTS == true
            &LED4,
#endif
#if LED5_EXISTS == true
            &LED5,
#endif
#if Load_disconnect_EXISTS == true
            &Load_disconnect,
#endif
#if Load_Disconnect_Alarm_EXISTS == true
            &Load_Disconnect_Alarm,
#endif
#if Main_On_EXISTS == true
            &Main_On,
#endif
#if MR_Off_EXISTS == true
            &MR_Off,
#endif
#if MR_On_EXISTS == true
            &MR_On,
#endif
#if Sub_ON_EXISTS == true
            &Sub_ON,
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
            &VE_Bus_BMSChargeDisconnect,
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
            &VE_Bus_BMSLoadDisconnect,
#endif
#if GPO_1_EXISTS == true
            &GPO_1,
#endif
#if GPO_2_EXISTS == true
            &GPO_2,
#endif
#if GPO_3_EXISTS == true
            &GPO_3,
#endif
#if GPO_4_EXISTS == true
            &GPO_4,
#endif
#if DB05_EXISTS == true
            &DB05,
#endif
#if DB06_EXISTS == true
            &DB06,
#endif
#if DB07_EXISTS == true
            &DB07,
#endif
#if DB08_EXISTS == true
            &DB08,
#endif

#if Vrev3V_EXISTS == true
            &Vrev3V,
#endif
            NULL
}; /* 
IO *const analoginputs[]
{

#if AD_Charge_EXISTS == true
        &AD_Charge,
#endif
#if AD_Load_EXISTS == true
            &AD_Load,
#endif
#if AD_Load_sw_EXISTS == true
            &AD_Load_sw,
#endif
#if AD_Shunt_EXISTS == true
            &AD_Shunt,
#endif
#if AD_Virtual_Gnd_EXISTS == true
            &AD_Virtual_Gnd,
#endif
#if CPU_TEMP_EXISTS == true
            &CPU_TEMP,
#endif
#if MP_Batt_U_EXISTS == true
            &MP_Batt_U,
#endif
#if MP_C1_EXISTS == true
            &MP_C1,
#endif
#if MP_C2_EXISTS == true
            &MP_C2,
#endif
#if MP_C3_EXISTS == true
            &MP_C3,
#endif
#if MP_C4_EXISTS == true
            &MP_C4,
#endif
#if MP_Charge_EXISTS == true
            &MP_Charge,
#endif
#if MP_Load_sw_U_EXISTS == true
            &MP_Load_sw_U,
#endif
#if MP_Load_U_EXISTS == true
            &MP_Load_U,
#endif
#if VREF_INT_EXISTS == true
            &VREF_INT,
#endif
            NULL
};
IO *const analogoutputs[]
{

#if Vrev3V_EXISTS == true
        &Vrev3V,
#endif
            NULL
};
IO *const digitalinputs[]
{

#if Load_switched_Switch_EXISTS == true
        &Load_switched_Switch,
#endif
#if Main_Switch_EXISTS == true
            &Main_Switch,
#endif
#if DIP1_EXISTS == true
            &DIP1,
#endif
#if DIP2_EXISTS == true
            &DIP2,
#endif
#if DIP3_EXISTS == true
            &DIP3,
#endif
#if Temp_EXISTS == true
            &Temp,
#endif
#if DB01_EXISTS == true
            &DB01,
#endif
#if DB02_EXISTS == true
            &DB02,
#endif
#if DB03_EXISTS == true
            &DB03,
#endif
#if DB04_EXISTS == true
            &DB04,
#endif
            NULL
};
IO *const digitaloutputs[]
{

#if BU_C1_EXISTS == true
        &BU_C1,
#endif
#if BU_C2_EXISTS == true
            &BU_C2,
#endif
#if BU_C3_EXISTS == true
            &BU_C3,
#endif
#if BU_C4_EXISTS == true
            &BU_C4,
#endif
#if Charge_disconnect_EXISTS == true
            &Charge_disconnect,
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
            &Charge_Disconnect_Alarm,
#endif
#if GPO_Charge_EXISTS == true
            &GPO_Charge,
#endif
#if GPO_Load_EXISTS == true
            &GPO_Load,
#endif
#if GPO_Load_sw_EXISTS == true
            &GPO_Load_sw,
#endif
#if LED1_EXISTS == true
            &LED1,
#endif
#if LED2_EXISTS == true
            &LED2,
#endif
#if LED3_EXISTS == true
            &LED3,
#endif
#if LED4_EXISTS == true
            &LED4,
#endif
#if LED5_EXISTS == true
            &LED5,
#endif
#if Load_disconnect_EXISTS == true
            &Load_disconnect,
#endif
#if Load_Disconnect_Alarm_EXISTS == true
            &Load_Disconnect_Alarm,
#endif
#if Main_On_EXISTS == true
            &Main_On,
#endif
#if MR_Off_EXISTS == true
            &MR_Off,
#endif
#if MR_On_EXISTS == true
            &MR_On,
#endif
#if Sub_ON_EXISTS == true
            &Sub_ON,
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
            &VE_Bus_BMSChargeDisconnect,
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
            &VE_Bus_BMSLoadDisconnect,
#endif
#if GPO_1_EXISTS == true
            &GPO_1,
#endif
#if GPO_2_EXISTS == true
            &GPO_2,
#endif
#if GPO_3_EXISTS == true
            &GPO_3,
#endif
#if GPO_4_EXISTS == true
            &GPO_4,
#endif
#if DB05_EXISTS == true
            &DB05,
#endif
#if DB06_EXISTS == true
            &DB06,
#endif
#if DB07_EXISTS == true
            &DB07,
#endif
#if DB08_EXISTS == true
            &DB08,
#endif
            NULL
};
 */