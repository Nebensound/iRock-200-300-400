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
#define PinNameLength 6
#define NoPin 0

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
typedef enum
{
	NotUsed,
    InputAnalog,
    OutputAnalog,
    Input,
    Output,
    InputPullDown,
	InputPullUp,
	VRefIntExtern
} SignalDefinition_PinType;
typedef struct
{
	char Name[NameLength];
	SignalDefinition_Type Type;
	char Unit[UnitLength];
	char Description[DescriptionLength];
	SignalDefinition_PinId Pin1;
	SignalDefinition_PinType PinType1;
	char PinName1[PinNameLength];
	SignalDefinition_PinId Pin2;
	SignalDefinition_PinType PinType2;
	char PinName2[PinNameLength];
	SignalDefinition_PinId Pin3;
	SignalDefinition_PinType PinType3;
	char PinName3[PinNameLength];
	SignalDefinition_PinId Pin4;
	SignalDefinition_PinType PinType4;
	char PinName4[PinNameLength];
	SignalDefinition_PinId Pin5;
	SignalDefinition_PinType PinType5;
	char PinName5[PinNameLength];
	int ScaleX1;
	int ScaleY1;
	int ScaleX2;
	int ScaleY2;
	int InitValue;
	bool Calibration;
} SignalDefinition;

#define Signal(SignalId,Type,Unit,Pin1,PinType1,Pin2,PinType2,Pin3,PinType3,Pin4,PinType4,Pin5,PinType5,ScaleX1,ScaleY1,ScaleX2,ScaleY2,InitValue,Calibration,Description) \
SignalId,

#include "iRockV2.h"

typedef enum { SignalList LastSignal } SignalDefinition_Id;
#undef Signal

extern const SignalDefinition SignalDefinition_Table[];