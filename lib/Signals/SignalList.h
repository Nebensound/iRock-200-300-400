/**
 * @file SignalList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Signals for iRock V2
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
* A signal is defined by the following parameters:
*
*	* SignalId	    Id of the Signal an enum (e.g. VREF_INT) which is the index
*                 into the SignalDefintion_Table
*	* Type			    Type of the Signal. One of the following values:
*					          * AnalogInput
*					          * AnalogOutput
*                   * DifferentialInput
*						        * DigitalInput
*						        * DigitalOutput
*						        * Switch
*                   * Button
*                   * MappingVariant
*	* Unit			    Name of the Unit measured (e.g. "A" for Ampere)
* * Gain          Factor to multiply the Analog Value with
*	* Offset        Offset to add to the Analog Value
*	* InitValue     Value at boot time (for digital Pins only 0 and 1 is allowed)
+ * Smooth        The level of smoothing of Analog Input Signals. Higher values
*                 reduce the smoothing, lower values increase it.
*                 A typical value is 5 or 10.
* * Interval      Defining the interval in milliseconds the Input Pin of a Signal
*                 are polled for new values. An interval of 0 means no polling
*                 and negative interval is interpreted as milliseconds polling
*                 but using interrupts if possible.
*	* Calibration	  Defines if the Signal needs calibration (true/false) can only
*					        be set for analog Signals
* * Generic       Defines if a Signal is a Generic Signal and allows Pins to be
*                 added to it at run-time. Only Output Signals allow dynamic
*                 addition of Pins at run-time. For other Signals the attribute
*                 is ignored and should be set to false.
*	* Description 	Description of the Signal
*
* Please define here the list of all Signals
*/
// clang-format off
#define SignalList \
  Signal(MapVar, MappingVariant, "", 0.0, 0.0, 0, 10, 0, false, false, "Variant of the Mapping Table to use") \
  Signal(CPU_TEMP, CpuTemp, "C", 0.0, 0.0, 0, 10, 1000, true, false, "Temperature within the CPU") \
  Signal(VREF_3V, AnalogRefOutput, "V", 0.0, 0.0, 0, 10, 0, false, false, "Internal reference voltage form the processor") \
  Signal(VREF_INT, AnalogIntInput, "V", 0.0, 0.0, 0, 10, 1000, false, false, "Electric potential of the constant voltage source within the processor") \
  Signal(AD_Charge, AnalogInput, "A", 0.0, 0.0, 0, 10, 200, true, false, "Current the battery is getting charged with") \
  Signal(AD_Load, AnalogInput, "A", 0.0, 0.0, 0, 10, 200, true, false, "Current the battery is getting discharged with") \
  Signal(AD_Load_sw, AnalogInput, "A", 0.0, 0.0, 0, 10, 200, true, false, "Current running to the switched load") \
  Signal(AD_Shunt, AnalogInput, "A", 0.0, 0.0, 0, 10, 200, true, false, "Sum of the current running in or out of the battery") \
  Signal(AD_VGnd, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of virtual ground") \
  Signal(BU_C1, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Output for balancing unit 1 - True means unit is working") \
  Signal(BU_C2, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Output for balancing unit 2 - True means unit is working") \
  Signal(BU_C3, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Output for balancing unit 3 - True means unit is working") \
  Signal(BU_C4, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Output for balancing unit 4 - True means unit is working") \
  Signal(C_discon, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the charger externally - True means charger is disconnected") \
  Signal(DB01, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 1") \
  Signal(DB02, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 2") \
  Signal(DB03, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 3") \
  Signal(DB04, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 4") \
  Signal(DB05, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 5") \
  Signal(DB06, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 6") \
  Signal(DB07, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 7") \
  Signal(DB08, DigitalInput, "", 0.0, 0.0, 0, 10, 100, false, true, "Debug input pin 8") \
  Signal(GPO_Charge, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the charger on the PCB - True means charger is disconnected") \
  Signal(GPO_Load, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the load on the PCB - True means load is disconnected") \
  Signal(GPO_Load_sw, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the switched load on the PCB -  True means switched load is disconnected") \
  Signal(LED1, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status LED 1 on PCB") \
  Signal(LED2, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status LED 2 on PCB") \
  Signal(LED3, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status LED 3 on PCB") \
  Signal(LED4, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status LED 4 on PCB") \
  Signal(LED5, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status LED 5 on PCB") \
  Signal(L_discon, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the load externally - True means load is disconnected") \
  Signal(L_Switch, Switch, "", 0.0, 0.0, 0, 10, 200, false, false, "Button or switch that switches the switched load") \
  Signal(Main_On, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Status of the main switch") \
  Signal(Main_Switch, Switch, "", 0.0, 0.0, 0, 10, 200, false, false, "Button or switch that switches the load") \
  Signal(MP_Batt_U, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the battery pack") \
  Signal(MP_C1, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the battery cell 1") \
  Signal(MP_C2, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the battery cell 2") \
  Signal(MP_C3, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the battery cell 3") \
  Signal(MP_C4, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the battery cell 4") \
  Signal(MP_Charge, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential of the charger") \
  Signal(MP_Load_sw_U, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential at the switched load") \
  Signal(MP_Load_U, AnalogInput, "V", 0.0, 0.0, 0, 10, 200, true, false, "Electric potential at the load") \
  Signal(Main_Relay, DigitalRelay, "", 0.0, 0.0, 1, 0, 50, false, false, "Controling the main relay") \
  Signal(Load_On, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Status of load switched") \
  Signal(Temp, DigitalInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Temperature switch within the battery pack - True means temperature is ok") \
  Signal(VE_CDiscon, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the charger externally - True means charger is disconnected") \
  Signal(VE_LDiscon, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, false, "Disconnects the load externally - True means load is disconnected") \
  Signal(AWG_Test, AnalogDiffInput, "", 0.0, 0.0, 0, 10, 200, false, false, "Test Analog Diff Input") \
  Signal(Main_Button, Button, "", 0.0, 0.0, 0, 10, 0, false, true, "Button that changes status of Main") \
  Signal(L_Button, Button, "", 0.0, 0.0, 0, 10, 0, false, true, "Button that changes status of Sub") \
  Signal(Alarm, DigitalOutput, "", 0.0, 0.0, 0, 10, 0, false, true, "Output true is for any alarm situation")
// clang-format on