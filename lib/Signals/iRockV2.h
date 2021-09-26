/**
 * @file iRockV2.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Signals for iRock V2
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Arduino.h>

/*
* A signal is defined by the following parameters:
*
*	* SignalId	    Id of the Signal an enum (e.g. VREF_INT) which is the index
*					into the SignalDefintion_Table
*	* Type			Type of the Signal. One of the following values:
*						* AnalogInput
*						* AnalogOutput
*						* DigitalInput
*						* DigitalOutput
*						* Switch
*	* Unit			Name of the Unit measured (e.g. "A" for Ampere)
*	* Pin1			Id of the first Pin associated with the Signal or "NoPin".
*					Signals may have zero (no), one (normal) or multiple (only
*					for outputs) Pins
*   * PinType1		PinType of the first Pin
*   * Pin2			Id of the second Pin associated with the Signal or "NoPin".
*   * PinType2		PinType of the second Pin
*   * Pin3			Id of the third Pin associated with the Signal or "NoPin".
*   * PinType3		PinType of the third Pin
*   * Pin4			Id of the fourth Pin associated with the Signal or "NoPin".
*   * PinType4		PinType of the fourth Pin
*   * Pin5			Id of the fifth Pin associated with the Signal or "NoPin".
*   * PinType5		PinType of the fifth Pin
*	* ScaleX1		Scaling Parameter for Analog Signals
*	* ScaleY1		Scaling Parameter for Analog Signals
*	* ScaleX2		Scaling Parameter for Analog Signals
*	* ScaleY2		Scaling Parameter for Analog Signals
*	* InitValue		Value at boot time (for digital Pins only 0 and 1 is allowed)
*	* Calibration	Defines if the Signal needs calibration (true/false) can only
*					be set for analog Signals
*	* Description 	Description of the Signal
*
*
* Please define here the list of all Signals
*/
#define SignalList \
Signal(AD_Charge,AnalogInput,"A",PA7,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Current the battery is getting charged with") \
Signal(AD_Load,AnalogInput,"A",PC4,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Current the battery is getting discharged with") \
Signal(AD_Load_sw,AnalogInput,"A",PC5,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Current running to the switched load") \
Signal(AD_Shunt,AnalogInput,"A",PA2,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Sum of the current running in or out of the battery") \
Signal(AD_Virtual_Gnd,AnalogInput,"V",PA2,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of virtual ground") \
Signal(LED1,DigitalOutput,"",PB4,Output,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,false,"Status LED on PCB.") \
Signal(LED2,DigitalOutput,"",PB3,Output,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,false,"Status LED on PCB.") \
Signal(LED3,DigitalOutput,"",PD2,Output,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,false,"Status LED on PCB.") \
Signal(LED4,DigitalOutput,"",PC12,Output,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,false,"Status LED on PCB.") \
Signal(MP_Batt_U,AnalogInput,"V",PA4,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the battery pack") \
Signal(MP_C1,AnalogInput,"V",PC0,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the battery cell 1") \
Signal(MP_C2,AnalogInput,"V",PC1,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the battery cell 2") \
Signal(MP_C3,AnalogInput,"V",PC2,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the battery cell 3") \
Signal(MP_C4,AnalogInput,"V",PC3,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the battery cell 4") \
Signal(MP_Charge,AnalogInput,"V",PA3,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential of the charger") \
Signal(MP_Load_sw_U,AnalogInput,"V",PA6,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential at the switched load") \
Signal(MP_Load_U,AnalogInput,"V",PA5,InputAnalog,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,NoPin,NotUsed,0,1,0,1,0,true,"Electric potential at the load")
