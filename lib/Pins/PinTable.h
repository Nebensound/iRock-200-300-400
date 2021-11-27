/**
 * @file PinTable.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#pragma once
#include <Arduino.h>
#include <FixedPointsCommon.h>

/* Some Global Parameters for Pins
*/
#define PinTableIdLength 10
#define PinTableDescriptionLength 30

typedef enum {
  NotAPin,
  AnalogInputPin,
  AnalogOutputPin,
  DigitalInputPin,
  DigitalInputPullUpPin,
  DigitalInputPullDownPin,
  DigitalOutputPin,
  DigitalOutputOpenDrainPin,
  VrefIntExternPin
} PinTable_Type;

typedef struct
{
  char Name[PinTableIdLength + 1];
  int PinNo;
  PinTable_Type Type;
  char Description[PinTableDescriptionLength + 1];
  SQ15x16 Gain;
  SQ15x16 Offset;
  bool Inverted;
  bool Generic;
} PinTableRecord;

#define Pin(PinId, PinNo, Type, Gain, Offset, Inverted, Generic, Description) \
  PinId,

#ifdef UNIT_TEST
#include <PinListTest.h>
#else
#include <PinList.h>
#endif

typedef enum { PinList NoPin } PinTable_Id;
#undef Pin

extern const PinTableRecord PinTable[];
