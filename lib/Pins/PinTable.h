/**
 * @file PinTable.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#pragma once
#include <Arduino.h>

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
  int Gain;
  int Offset;
  int Precision;
  bool Inverted;
  bool Generic;
} PinTableRecord;

#define Pin(PinId, PinNo, Type, Gain, Offset, Precision, Inverted, Generic, Description) \
  PinId,

#include <PinList.h>

typedef enum { PinList NoPin } PinTable_Id;
#undef Pin

extern const PinTableRecord PinTable[];
