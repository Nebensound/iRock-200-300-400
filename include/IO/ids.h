#ifndef IO_IDS_H
#define IO_IDS_H
#include "IO.h"

// human readabel ids for each IO
enum IOIDs : byte
{
#if AD_Charge_EXISTS == true
    AD_ChargeID, // Current the battery is getting charged with
#endif
#if AD_Load_EXISTS == true
    AD_LoadID, // Current the battery is getting discharged with
#endif
#if AD_Load_sw_EXISTS == true
    AD_Load_swID, // Current running to the switched load
#endif
#if AD_Shunt_EXISTS == true
    AD_ShuntID, // Sum of the current running in or out of the battery
#endif
#if AD_Virtual_Gnd_EXISTS == true
    AD_Virtual_GndID, // Electric potential of virtual ground
#endif
#if CPU_TEMP_EXISTS == true
    CPU_TEMPID, // Temperature within the CPU
#endif
#if MP_Batt_U_EXISTS == true
    MP_Batt_UID, // Electric potential of the battery pack
#endif
#if MP_C1_EXISTS == true
    MP_C1ID, // Electric potential of the battery cell 1
#endif
#if MP_C2_EXISTS == true
    MP_C2ID, // Electric potential of the battery cell 2
#endif
#if MP_C3_EXISTS == true
    MP_C3ID, // Electric potential of the battery cell 3
#endif
#if MP_C4_EXISTS == true
    MP_C4ID, // Electric potential of the battery cell 4
#endif
#if MP_Charge_EXISTS == true
    MP_ChargeID, // Electric potential of the charger
#endif
#if MP_Load_sw_U_EXISTS == true
    MP_Load_sw_UID, // Electric potential at the switched load
#endif
#if MP_Load_U_EXISTS == true
    MP_Load_UID, // Electric potential at the load
#endif
#if VREF_INT_EXISTS == true
    VREF_INTID, // Electric potential of the content voltage source within the processor
#endif

#if Load_switched_Switch_EXISTS == true
    Load_switched_SwitchID, // Button or switch that switches the switched load
#endif
#if Main_Switch_EXISTS == true
    Main_SwitchID, // Button or switch that switches the load
#endif
#if DIP1_EXISTS == true
    DIP1ID, // Input of the dip switch on the PCB
#endif
#if DIP2_EXISTS == true
    DIP2ID, // Input of the dip switch on the PCB
#endif
#if DIP3_EXISTS == true
    DIP3ID, // Input of the dip switch on the PCB
#endif
#if Temp_EXISTS == true
    TempID, // Temperatur switch within the battery pack. True means termperature is ok
#endif
#if DB01_EXISTS == true
    DB01ID, // Debug input pin
#endif
#if DB02_EXISTS == true
    DB02ID, // Debug input pin
#endif
#if DB03_EXISTS == true
    DB03ID, // Debug input pin
#endif
#if DB04_EXISTS == true
    DB04ID, // Debug input pin
#endif

#if BU_C1_EXISTS == true
    BU_C1ID, // Output for balancing unit. True means unit is working.
#endif
#if BU_C2_EXISTS == true
    BU_C2ID, // Output for balancing unit. True means unit is working.
#endif
#if BU_C3_EXISTS == true
    BU_C3ID, // Output for balancing unit. True means unit is working.
#endif
#if BU_C4_EXISTS == true
    BU_C4ID, // Output for balancing unit. True means unit is working.
#endif
#if Charge_disconnect_EXISTS == true
    Charge_disconnectID, // Disconnects the charger externaly. True means charger is disconnected.
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
    Charge_Disconnect_AlarmID, // Status of the charge disconnect alarm
#endif
#if GPO_Charge_EXISTS == true
    GPO_ChargeID, // Disconnects the charger on the PCB. True means charger is disconnected.
#endif
#if GPO_Load_EXISTS == true
    GPO_LoadID, // Disconnects the load on the PCB. True means load is disconnected.
#endif
#if GPO_Load_sw_EXISTS == true
    GPO_Load_swID, // Disconnects the switched load on the PCB. True means switched load is disconnected.
#endif
#if LED1_EXISTS == true
    LED1ID, // Status LED on PCB.
#endif
#if LED2_EXISTS == true
    LED2ID, // Status LED on PCB.
#endif
#if LED3_EXISTS == true
    LED3ID, // Status LED on PCB.
#endif
#if LED4_EXISTS == true
    LED4ID, // Status LED on PCB.
#endif
#if LED5_EXISTS == true
    LED5ID, // Status LED on PCB.
#endif
#if Load_disconnect_EXISTS == true
    Load_disconnectID, // Disconnects the load externaly. True means load is disconnected.
#endif
#if Load_Disconnect_Alarm_EXISTS == true
    Load_Disconnect_AlarmID, // Status of the load disconnect alarm
#endif
#if Main_On_EXISTS == true
    Main_OnID, // Status of the main switch.
#endif
#if MR_Off_EXISTS == true
    MR_OffID, // Turns the main relay of.
#endif
#if MR_On_EXISTS == true
    MR_OnID, // Turns the main relay of.
#endif
#if Sub_ON_EXISTS == true
    Sub_ONID, // Status of load switched.
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
    VE_Bus_BMSChargeDisconnectID, // Disconnects the charger externaly. True means charger is disconnected.
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
    VE_Bus_BMSLoadDisconnectID, // Disconnects the load externaly. True means load is disconnected.
#endif
#if GPO_1_EXISTS == true
    GPO_1ID, // General Purpur output, individual programmable through DIP status.
#endif
#if GPO_2_EXISTS == true
    GPO_2ID, // General Purpur output, individual programmable through DIP status.
#endif
#if GPO_3_EXISTS == true
    GPO_3ID, // General Purpur output, individual programmable through DIP status.
#endif
#if GPO_4_EXISTS == true
    GPO_4ID, // General Purpur output, individual programmable through DIP status.
#endif
#if DB05_EXISTS == true
    DB05ID, // Debug output pin
#endif
#if DB06_EXISTS == true
    DB06ID, // Debug output pin
#endif
#if DB07_EXISTS == true
    DB07ID, // Debug output pin
#endif
#if DB08_EXISTS == true
    DB08ID, // Debug output pin
#endif

#if Vrev3V_EXISTS == true
    Vrev3VID, // Internal reference voltage form the processor.
#endif
    lastIOID
};

// Array of all IOs
//extern IO *ios[lastIOID];

#endif // IO_IDS_H