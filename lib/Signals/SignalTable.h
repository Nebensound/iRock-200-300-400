/**
 * @file SignalTable.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#pragma once
#include <Arduino.h>

/* Some Global Parameters for Signals
*/
#define SignalTableIdLength 15
#define SignalTableUnitLength 4
#define SignalTableDescriptionLength 90

typedef enum {
  NotASignal,
  AnalogInput,
  AnalogOutput,
  DigitalInput,
  DigitalOutput,
  Switch,
  Button,
} SignalTable_Type;

typedef struct
{
  char Name[SignalTableIdLength + 1];
  SignalTable_Type Type;
  char Unit[SignalTableUnitLength + 1];
  char Description[SignalTableDescriptionLength + 1];
  int Gain;
  int Offset;
  int Precision;
  int InitValue;
  bool Calibration;
  bool Generic;
} SignalTableRecord;

#define Signal(SignalId, Type, Unit, Gain, Offset, Precision, InitValue, Calibration, Generic, Description) \
  SignalId,

#include "SignalList.h"

typedef enum { SignalList NoSignal } SignalTable_Id;
#undef Signal

extern const SignalTableRecord SignalTable[];
