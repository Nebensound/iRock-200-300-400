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
*                 A typical value is 5 or 10. 100 means no smoothing.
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
//       SignalName     SignalType        Unit  Gain    Offset  Init  Smooth  Interval  Cal     Generic Description
#define SignalList \
  Signal(MapVar,        MappingVariant,   "",   1.0,    0.0,    0,    10,     0,        false,  false,  "Variant of the Mapping Table to use") \
  Signal(CPU_TEMP,      CpuTemp,          "C",  1.0,    0.0,    0,    10,     1000,     true,   false,  "Temperature within the CPU") \
  Signal(VREF_3V,       AnalogRefOutput,  "V",  1.0,    0.0,    0,    10,     0,        false,  false,  "Internal reference voltage form the processor") \
  Signal(VREF_INT,      AnalogIntInput,   "V",  1.0,    0.0,    0,    10,     1000,     false,  false,  "Electric potential of the constant voltage source within the processor") \
  Signal(AD_Charge,     AnalogInput,      "A",  1.0,    0.0,    0,    10,     200,      true,   false,  "Current the battery is getting charged with") \
  Signal(AD_Load,       AnalogInput,      "A",  1.0,    0.0,    0,    10,     200,      true,   false,  "Current the battery is getting discharged with") \
  Signal(AD_Load_sw,    AnalogInput,      "A",  1.0,    0.0,    0,    10,     200,      true,   false,  "Current running to the switched load") \
  Signal(AD_Shunt,      AnalogDiffInput,  "A",  180.0,  0.0,    0,    3,      200,      true,   false,  "Sum of the current running in or out of the battery") \
  Signal(AD_VGnd,       AnalogInput,      "V",  1.0,    0.0,    0,    10,     200,      true,   false,  "Electric potential of virtual ground") \
  Signal(BU_C1,         DigitalOutput,    "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Output for balancing unit 1 - True means unit is working") \
  Signal(BU_C2,         DigitalOutput,    "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Output for balancing unit 2 - True means unit is working") \
  Signal(BU_C3,         DigitalOutput,    "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Output for balancing unit 3 - True means unit is working") \
  Signal(BU_C4,         DigitalOutput,    "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Output for balancing unit 4 - True means unit is working") \
  Signal(MP_C1,         AnalogInput,      "V",  1.0,    0.0,    0,    3,      10,       true,   false,  "Electric potential of the battery cell 1") \
  Signal(MP_C3,         AnalogInput,      "V",  1.0,    0.0,    0,    3,      10,       true,   false,  "Electric potential of the battery cell 3") \
  Signal(MP_C2,         AnalogInput,      "V",  1.0,    0.0,    0,    3,      10,       true,   false,  "Electric potential of the battery cell 2") \
  Signal(MP_C4,         AnalogInput,      "V",  1.0,    0.0,    0,    3,      10,       true,   false,  "Electric potential of the battery cell 4") \
  Signal(MP_Batt_U,     AnalogInput,      "V",  1.0,    0.0,    0,    10,     200,      true,   false,  "Electric potential of the battery pack") \
  Signal(MP_Charge_U,   AnalogInput,      "V",  1.0,    0.0,    0,    10,     200,      true,   false,  "Electric potential of the charger") \
  Signal(MP_Load_U,     AnalogInput,      "V",  1.0,    0.0,    0,    10,     200,      true,   false,  "Electric potential at the load") \
  Signal(MP_Load_sw_U,  AnalogInput,      "V",  1.0,    0.0,    0,    10,     200,      true,   false,  "Electric potential at the switched load") \
  Signal(LED1,          DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status LED 1 on PCB") \
  Signal(LED2,          DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status LED 2 on PCB") \
  Signal(LED3,          DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status LED 3 on PCB") \
  Signal(L_sw_Button,   Button,           "",   1.0,    0.0,    1,    10,     10,       false,  true,   "Button that changes status of Sub") \
  Signal(Main_Button,   Button,           "",   1.0,    0.0,    1,    10,     10,       false,  true,   "Button that changes status of Main Relay") \
  Signal(C_discon,      DigitalOutput,    "",   1.0,    0.0,    0,    10,     0,        false,  false,  "Disconnects the charger on the PCB - True means charger is disconnected") \
  Signal(L_discon,      DigitalOutput,    "",   1.0,    0.0,    0,    10,     0,        false,  false,  "Disconnects the load on the PCB - True means load is disconnected") \
  Signal(L_sw_discon,   DigitalOutput,    "",   1.0,    0.0,    0,    10,     0,        false,  false,  "Disconnects the switched load on the PCB -  True means switched load is disconnected") \
  Signal(L_On,          DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status of the main switch") \
  Signal(L_sw_On,       DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status of the main switch") \
  Signal(C_On,          DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status of the main switch") \
  Signal(Main_Relay,    DigitalRelay,     "",   1.0,    0.0,    1,    100,    50,       false,  false,  "Controling the main relay") \
  Signal(Main_On,       DigitalOutput,    "",   1.0,    0.0,    1,    10,     0,        false,  false,  "Status of the main relay") \
  Signal(Temp,          DigitalInput,     "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Temperature switch within the battery pack - True means temperature is ok") \
  Signal(Temp_L,        I2CTemp,          "C",  1.0,    0.0,    0,    100,    1000,     false,  false,  "Temperature sensor on PCB close to Load Terminals") \
  Signal(Temp_L_sw,     I2CTemp,          "C",  1.0,    0.0,    0,    100,    1000,     false,  false,  "Temperature sensor on PCB close to switched Load Terminals") \
  Signal(Temp_C,        I2CTemp,          "C",  1.0,    0.0,    0,    100,    1000,     false,  false,  "Temperature sensor on PCB close to Charging Terminals") \
  Signal(AWG_Test,      AnalogDiffInput,  "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Test Analog Diff Input") \
  Signal(Alarm,         DigitalOutput,    "",   1.0,    0.0,    0,    10,     0,        false,  true,   "Output true is for any alarm situation")

// Signal(L_sw_Switch,  Switch,           "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Button or switch that switches the switched load")
// Signal(L_Switch,     Switch,           "",   1.0,    0.0,    0,    10,     200,      false,  false,  "Button or switch that switches the load")
// Signal(L_Button,     Button,           "",   1.0,    0.0,    0,    10,     10,       false,  true,   "Button that changes status of Main")

// clang-format on