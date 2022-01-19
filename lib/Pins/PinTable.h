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
#define PinTableIdLength 17
#define PinTableDescriptionLength 30

typedef enum
{
  NotAPin,
  AnalogInputPin,
  AnalogOutputPin,
  DigitalInputPin,
  DigitalInputPullUpPin,
  DigitalInputPullDownPin,
  DigitalOutputPin,
  DigitalOutputOpenDrainPin,
  VrefIntExternPin,
  I2CTempPin
} PinTable_Type;

typedef struct
{
  char Name[PinTableIdLength + 1];
  int PinNo;
  PinTable_Type Type;
  char Description[PinTableDescriptionLength + 1];
  float Gain;
  float Offset;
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

typedef enum
{
  PinList NoPin
} PinTable_Id;
#undef Pin

extern const PinTableRecord PinTable[];
