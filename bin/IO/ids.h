#ifndef IO_IDS_H
#define IO_IDS_H
#include "IO.h"

// human readabel ids for each IO
enum IOIDs : byte
{
#ifdef AD_Charge_EXISTS
    AD_ChargeID, // Current the battery is getting charged with
#endif
#ifdef AD_Load_EXISTS
    AD_LoadID, // Current the battery is getting discharged with
#endif
#ifdef AD_Load_sw_EXISTS
    AD_Load_swID, // Current running to the switched load
#endif
#ifdef AD_Shunt_EXISTS
    AD_ShuntID, // Sum of the current running in or out of the battery
#endif
#ifdef AD_Virtual_Gnd_EXISTS
    AD_Virtual_GndID, // Electric potential of virtual ground
#endif
#ifdef CPU_TEMP_EXISTS
    CPU_TEMPID, // Temperature within the CPU
#endif
#ifdef MP_Batt_U_EXISTS
    MP_Batt_UID, // Electric potential of the battery pack
#endif
#ifdef MP_C1_EXISTS
    MP_C1ID, // Electric potential of the battery cell 1
#endif
#ifdef MP_C2_EXISTS
    MP_C2ID, // Electric potential of the battery cell 2
#endif
#ifdef MP_C3_EXISTS
    MP_C3ID, // Electric potential of the battery cell 3
#endif
#ifdef MP_C4_EXISTS
    MP_C4ID, // Electric potential of the battery cell 4
#endif
#ifdef MP_Charge_EXISTS
    MP_ChargeID, // Electric potential of the charger
#endif
#ifdef MP_Load_sw_U_EXISTS
    MP_Load_sw_UID, // Electric potential at the switched load
#endif
#ifdef MP_Load_U_EXISTS
    MP_Load_UID, // Electric potential at the load
#endif
#ifdef VREF_INT_EXISTS
    VREF_INTID, // Electric potential of the content voltage source within the processor
#endif

#ifdef Load_switched_Switch_EXISTS
    Load_switched_SwitchID, // Button or switch that switches the switched load
#endif
#ifdef Main_Switch_EXISTS
    Main_SwitchID, // Button or switch that switches the load
#endif
#ifdef DIP1_EXISTS
    DIP1ID, // Input of the dip switch on the PCB
#endif
#ifdef DIP2_EXISTS
    DIP2ID, // Input of the dip switch on the PCB
#endif
#ifdef DIP3_EXISTS
    DIP3ID, // Input of the dip switch on the PCB
#endif
#ifdef Temp_EXISTS
    TempID, // Temperatur switch within the battery pack. True means termperature is ok
#endif
#ifdef DB01_EXISTS
    DB01ID, // Debug input pin
#endif
#ifdef DB02_EXISTS
    DB02ID, // Debug input pin
#endif
#ifdef DB03_EXISTS
    DB03ID, // Debug input pin
#endif
#ifdef DB04_EXISTS
    DB04ID, // Debug input pin
#endif

#ifdef BU_C1_EXISTS
    BU_C1ID, // Output for balancing unit. True means unit is working.
#endif
#ifdef BU_C2_EXISTS
    BU_C2ID, // Output for balancing unit. True means unit is working.
#endif
#ifdef BU_C3_EXISTS
    BU_C3ID, // Output for balancing unit. True means unit is working.
#endif
#ifdef BU_C4_EXISTS
    BU_C4ID, // Output for balancing unit. True means unit is working.
#endif
#ifdef Charge_disconnect_EXISTS
    Charge_disconnectID, // Disconnects the charger externaly. True means charger is disconnected.
#endif
#ifdef Charge_Disconnect_Alarm_EXISTS
    Charge_Disconnect_AlarmID, // Status of the charge disconnect alarm
#endif
#ifdef GPO_Charge_EXISTS
    GPO_ChargeID, // Disconnects the charger on the PCB. True means charger is disconnected.
#endif
#ifdef GPO_Load_EXISTS
    GPO_LoadID, // Disconnects the load on the PCB. True means load is disconnected.
#endif
#ifdef GPO_Load_sw_EXISTS
    GPO_Load_swID, // Disconnects the switched load on the PCB. True means switched load is disconnected.
#endif
#ifdef LED1_EXISTS
    LED1ID, // Status LED on PCB.
#endif
#ifdef LED2_EXISTS
    LED2ID, // Status LED on PCB.
#endif
#ifdef LED3_EXISTS
    LED3ID, // Status LED on PCB.
#endif
#ifdef LED4_EXISTS
    LED4ID, // Status LED on PCB.
#endif
#ifdef LED5_EXISTS
    LED5ID, // Status LED on PCB.
#endif
#ifdef Load_disconnect_EXISTS
    Load_disconnectID, // Disconnects the load externaly. True means load is disconnected.
#endif
#ifdef Load_Disconnect_Alarm_EXISTS
    Load_Disconnect_AlarmID, // Status of the load disconnect alarm
#endif
#ifdef Main_On_EXISTS
    Main_OnID, // Status of the main switch.
#endif
#ifdef MR_Off_EXISTS
    MR_OffID, // Turns the main relay of.
#endif
#ifdef MR_On_EXISTS
    MR_OnID, // Turns the main relay of.
#endif
#ifdef Sub_ON_EXISTS
    Sub_ONID, // Status of load switched.
#endif
#ifdef VE_Bus_BMSChargeDisconnect_EXISTS
    VE_Bus_BMSChargeDisconnectID, // Disconnects the charger externaly. True means charger is disconnected.
#endif
#ifdef VE_Bus_BMSLoadDisconnect_EXISTS
    VE_Bus_BMSLoadDisconnectID, // Disconnects the load externaly. True means load is disconnected.
#endif
#ifdef GPO_1_EXISTS
    GPO_1ID, // General Purpur output, individual programmable through DIP status.
#endif
#ifdef GPO_2_EXISTS
    GPO_2ID, // General Purpur output, individual programmable through DIP status.
#endif
#ifdef GPO_3_EXISTS
    GPO_3ID, // General Purpur output, individual programmable through DIP status.
#endif
#ifdef GPO_4_EXISTS
    GPO_4ID, // General Purpur output, individual programmable through DIP status.
#endif
#ifdef DB05_EXISTS
    DB05ID, // Debug output pin
#endif
#ifdef DB06_EXISTS
    DB06ID, // Debug output pin
#endif
#ifdef DB07_EXISTS
    DB07ID, // Debug output pin
#endif
#ifdef DB08_EXISTS
    DB08ID, // Debug output pin
#endif

#ifdef Vrev3V_EXISTS
    Vrev3VID, // Internal reference voltage form the processor.
#endif
    lastIOID
};

#endif // IO_IDS_H