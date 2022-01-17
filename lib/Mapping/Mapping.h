/**
 * @file Mapping.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Mapping Library mapping Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once

/* Some Global Parameters for Pins
 */
#define MaxPinsPerSignal 6

#include "Pins.h"
#include "Signals.h"

namespace Mapping
{
  const unsigned int MaxVariants = 8;
  const unsigned int MaxDynamicMappings = 30;
  const char DynMapName[] = "DynM";

  typedef enum
  {
    Ok,
    InvalidVariant,
    InvalidSignal,
    AlreadyMapped,
    TooManyPins,
    PinNotMapped,
    TooManyMappings,
    ErrorLoadingDynamicMapping,
    ErrorStoringDynamicMapping
  } ErrorCode;
  void Init();
  ErrorCode SwitchMap(unsigned int Variant);
  unsigned int ActualMap();
  Pins::PinId GetPin(Signals::SignalId Signal, unsigned int n);
  unsigned int NoOfPins(Signals::SignalId Signal);
  ErrorCode ClearSignal(Signals::SignalId Signal);
  ErrorCode RemovePin(Signals::SignalId Signal, Pins::PinId Pin);
  ErrorCode AddPin(Signals::SignalId Signal, Pins::PinId Pin);
  ErrorCode ClearMap(void);
  ErrorCode CopyMap(unsigned int Variant);
  unsigned int NoOfMappings(unsigned int Variant);
  Signals::SignalId MappedSignal(unsigned int Variant, unsigned int MappingNo);
  Pins::PinId MappedPin(unsigned int Variant, unsigned int MappingNo);
}