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

typedef enum
{
  NotASignal,
  AnalogIntInput,
  AnalogInput,
  AnalogDiffInput,
  AnalogOutput,
  AnalogRefOutput,
  DigitalInput,
  DigitalOutput,
  DigitalRelay,
  Switch,
  Button,
  CpuTemp,
  I2CTemp,
  MappingVariant
} SignalTable_Type;

typedef struct
{
  char Name[SignalTableIdLength + 1];
  SignalTable_Type Type;
  char Unit[SignalTableUnitLength + 1];
  char Description[SignalTableDescriptionLength + 1];
  float Gain;
  float Offset;
  int InitValue;
  int Smooth;
  long Interval;
  bool Calibration;
  bool Generic;
} SignalTableRecord;

#define Signal(SignalId, Type, Unit, Gain, Offset, InitValue, Smooth, Interval, Calibration, Generic, Description) \
  SignalId,

#include "SignalList.h"

typedef enum
{
  SignalList NoSignal
} SignalTable_Id;
#undef Signal

extern const SignalTableRecord SignalTable[];
