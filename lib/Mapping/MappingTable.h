/**
 * @file MappingTable.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Mappings of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#pragma once
#include <Arduino.h>
#include <Mapping.h>
#include <Pins.h>
#include <Signals.h>

/* Some Global Parameters for Pins
*/
#define MaxPinsPerSignal 5

typedef struct
{
  byte List;
  Signals::SignalId Signal;
  Pins::PinId Pin;
} MappingTableRecord;

#define MapPin(List, SignalId, PinId) \
  {List, SignalId, PinId},

#ifdef UNIT_TEST
#include <MappingListTest.h>
#else
#include <MappingList.h>
#endif

extern const MappingTableRecord MappingTable[];
extern const unsigned int NoOfAllMappings;
