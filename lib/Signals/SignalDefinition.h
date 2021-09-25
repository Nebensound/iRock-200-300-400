/**
 * @file SignalsDefinition.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#pragma once
#include <Arduino.h>

/* Some Global Parameters for Signals
*/
#define NameLength 15
#define UnitLength 4
#define DescriptionLength 90

/*
* A signal is defined by the following parameters:
*
*	* Signal		Id of the Signal an enum (e.g. VREF_INT) which is the index
*					into the SignalDefintion_Table
*	* Type			Type of the Signal. One of the following values:
*						* AnalogInput
*						* AnalogOutput
*						* DigitalInput
*						* DigitalOutput
*						* Switch
*	* Unit			Name of the Unit measured (e.g. "A" for Ampere)
*	* Pin			Id of the Pin associated with the Signal. Signals may have
*					zero (no), one (normal) or multiple (only for outputs) Pins
*	* ScaleX1		Scaling Parameter for Analog Signals
*	* ScaleY1		Scaling Parameter for Analog Signals
*	* ScaleX2		Scaling Parameter for Analog Signals
*	* ScaleY2		Scaling Parameter for Analog Signals
*	* InitValue		Value at boot time (for digital Pins only 0 and 1 is allowed)
*	* Calibration	Defines if the Signal needs calibration (true/false) can only
*					be set for analog Signals
*	* Description 	Description of the Signal
*/
typedef enum
{
    AnalogInput,
    AnalogOutput,
    DigitalInput,
    DigitalOutput,
    Switch
} SignalDefinition_Type;
typedef byte SignalDefinition_PinId;
typedef struct
{
	char Name[NameLength];
	SignalDefinition_Type Type;
	char Unit[UnitLength];
	char Description[DescriptionLength];
	SignalDefinition_PinId Pin;
	int ScaleX1;
	int ScaleY1;
	int ScaleX2;
	int ScaleY2;
	int InitValue;
	bool Calibration;
} SignalDefinition;

#define Signal(SignalId,Type,Unit,Pin,ScaleX1,ScaleY1,ScaleX2,ScaleY2,InitValue,Calibration,Description) \
SignalId,

/*************************************************************************************************
*
* Please define here the list of all Signals
*/
#define SignalList \
Signal(AD_Charge,AnalogInput,"A",PA7,0,1,0,1,0,true,"Current the battery is getting charged with") \
Signal(AD_Load,AnalogInput,"A",PC4,0,1,0,1,0,true,"Current the battery is getting discharged with") \
Signal(AD_Load_sw,AnalogInput,"A",PC5,0,1,0,1,0,true,"Current running to the switched load")
/*
************************************************************************************************/

typedef enum { SignalList LastSignal } SignalDefinition_Id;
#undef Signal

extern const SignalDefinition SignalDefinition_Table[];