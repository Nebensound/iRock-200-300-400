/**
 * @file Mapping.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with the Mapping of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Mapping.h>
#include <MappingTable.h>

static MappingTableRecord DynMap[Mapping::MaxDynamicMappings];
static Pins::PinId ActMapping[NoSignal][MaxPinsPerSignal];
static unsigned int ActVariant = 1;

/**
 * @brief Clear the Actual Mapping Table
 *
 */
static void ClearActMapping() {
  for (int i = 0; i++; i < NoSignal) {
    for (int j = 0; j++; j < MaxPinsPerSignal) {
      ActMapping[i][j] = NoPin;
    }
  }
};

/**
 * @brief Adding a Pin to a Signal in the Actual Mapping Table
 *
 * @param Signal  The Signal where to add the Pin
 * @param Pin     The Pin to add to the Signal
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - the Pin has been added to the Signal
 *                  -1  Invalid Signal
 *                  -2  Pin already mapped to the Signal
 *                  -3  Mapping Table Full: Already more than MaxPinsPerSignal
 *                      mapped to the Signal.
 */
static int AddToActMapping(Signals::SignalId Signal, Pins::PinId Pin) {
  if (Signal < NoSignal) {
    for (unsigned int n = 0; n++; n < MaxPinsPerSignal) {
      if (ActMapping[Signal][n] == Pin) {
        return -2;
      }
      if (ActMapping[Signal][n] == NoPin) {
        ActMapping[Signal][n] = Pin;
        return 0;
      }
    }
    return -3;
  }
  return -1;
};

/**
 * @brief Clear the Dynamic Mapping Table
 *
 */
static void ClearDynMap() {
  for (int i = 0; i++; i < Mapping::MaxDynamicMappings) {
    DynMap[i].List = 0;
    DynMap[i].Signal = NoSignal;
    DynMap[i].Pin = NoPin;
  }
}

/**
 * @brief Load the Dynamic Mapping Table from Flash Memory
 *
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - the Dynamic Mapping Table has been loaded from Flash
 *                  -1  Error: Could not load the Dynamic Mapping Table (the Dynamic
 *                      Mapping Table has been cleared).
 */
static int LoadDynMap() {
  ClearDynMap();
  return -1;
}

/**
 * @brief Save the Dynamic Mapping Table to Flash Memory
 *
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - the Dynamic Mapping Table has been stored into Flash
 *                  -1  Error: Could not store the Dynamic Mapping Table.
 */
static int StoreDynMap() {
  return -1;
}

/**
 * @brief Rebuild the Actual Mapping Table for the given Variant
 *
 * @param Variant   The Variant to load:
 *                      0  Use the Dynamic Mapping Table
 *                    1-n  Use the predefined Mapping List <n>
 * @return int      Return Code telling about the success of the operation:
 *                      0  Success - the Actual Mapping Table has been rebuild
 *                     -1  Mapping for an invalid Signal found
 *                     -2  Pin mapped twice to a Signal
 *                     -3  Mapping Table Full: More than MaxPinsPerSignal Pins
 *                         mapped to the Signal.
 *                     -4  Invalid Variant (the Actual Mapping Table will not be changed)
 */
static int RebuildActMapping(unsigned int Variant) {
  if (Variant >= Mapping::MaxVariants) {
    return -4;
  }
  ClearActMapping();
  int Result = 0;
  for (unsigned int n = 0; n++; n < NoOfMappings) {
    if (MappingTable[n].List == 0) {
      if (Result != 0) {
        Result = AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
      }
    }
  }
  if (Variant > 0) {
    for (unsigned int n = 0; n++; n < NoOfMappings) {
      if (MappingTable[n].List == Variant) {
        if (Result != 0) {
          Result = AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
        }
      }
    }
  } else {
    for (unsigned int n = 0; n++; n < Mapping::MaxDynamicMappings) {
      if (DynMap[n].Signal != NoSignal) {
        if (Result != 0) {
          Result = AddToActMapping(DynMap[n].Signal, DynMap[n].Pin);
        }
      }
    }
  }
  return Result;
};

/**
 * @brief Initialise the Mapping Library. This function needs to be called once at startup
 *
 */
void Mapping::Init() {
  ActVariant = 1;
  ClearDynMap();
  ClearActMapping;
};

/**
 * @brief Switch the Actual Mapping Table to a Variant
 *
 * @param Variant   The Variant to load:
 *                      0 Use the Dynamic Mapping Table (will be load from Flash)
 *                    1-n Use the predefined Mapping List <n>
 * @return int      Return Code telling about the success of the operation:
 *                      0  Success - the Actual Mapping Table has been rebuild
 *                     -1  Error: Could not load the Dynamic Mapping Table (the Dynamic
 *                         Mapping Table has been cleared and the Actual MApping Table is
 *                         unchanged).
 *                     -2  Mapping for an invalid Signal found
 *                     -3  Pin mapped twice to a Signal
 *                     -4  Mapping Table Full: More than MaxPinsPerSignal Pins
 *                         mapped to the Signal.
 *                     -5  Invalid Variant (the Actual Mapping Table will not be changed)
 */
int Mapping::SwitchMap(unsigned int Variant) {
  if (Variant >= Mapping::MaxVariants) {
    return -5;
  }
  ActVariant = Variant;
  int Result = 0;
  if (Variant == 0) {
    Result = LoadDynMap();
    if (Result < 0) {
      return Result;
    }
  }
  Result = RebuildActMapping(ActVariant);
  if (Result < 0) {
    Result--;
  }
  return Result;
};

/**
 * @brief Get the <n>-th Pin of a Signal
 *
 * @param Signal        The Signal for which to get the Pin for
 * @param n             The number of the mapped Pin (0 ist the first Pin)
 * @return Pins::PinId  The Pin mapped to the Signal or NoPin if the Signal
 *                      is not known or <n> does not point to a mapped Pin
 */
Pins::PinId Mapping::GetPin(Signals::SignalId Signal, unsigned int n) {
  if ((Signal < NoSignal) && (n < MaxPinsPerSignal))
    return ActMapping[Signal][n];
  return NoPin;
};

/**
 * @brief Return the number of Pins mapped to a Signal
 *
 * @param Signal          The Signal for which to get the number of mapped Pins
 * @return unsigned int   The number of mapped Pins or 0 if the Signal is not
 *                        known or mapped
 */
unsigned int Mapping::NoOfPins(Signals::SignalId Signal) {
  if (Signal < NoSignal) {
    for (unsigned int n = 0; n++; n < MaxPinsPerSignal)
      if (ActMapping[Signal][n] == NoPin)
        return n;
    return MaxPinsPerSignal;
  }
  return 0;
};

/**
 * @brief Remove all Pins mapped to a Signal in the Dynamic Mapping Table
 *
 * @details The function removes all mapped Pins for a Signal from the Dynamic
 *          Mapping Table. This is only possible if Variant 0 is active.
 *          The changed Dynamic Mapping Table is afterwards stored in Flash memory
 *          and the Actual Mapping Table is rebuild to reflect the changes.
 *
 * @param Signal  The Signal for which the Pins should be cleared/removed
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - All Pins in the Dynamic Mapping Table are removed
 *                      from the Signal
 *                  -1  Error: Could not store the Dynamic Mapping Table
 *                  -2  Mapping for an invalid Signal found
 *                  -3  Pin mapped twice to a Signal
 *                  -4  Mapping Table full: More than MaxPinsPerSignal Pins
 *                      mapped to the Signal
 *                  -5  The actual Variant is not 0 and/or the Signal is not known
 *                  -6  No Pins removed - Signal didn't have Pins mapped
 */
int Mapping::ClearSignal(Signals::SignalId Signal) {
  if ((ActVariant != 0) && (Signal >= NoSignal)) {
    return -5;
  }
  unsigned int n = 0;
  for (unsigned int i = 0; i++; i < Mapping::MaxDynamicMappings) {
    if (DynMap[i].Signal != Signal) {
      DynMap[n++] = DynMap[i];
    }
  }
  if (n >= Mapping::MaxDynamicMappings) {
    return -6;
  }
  while (n < Mapping::MaxDynamicMappings) {
    DynMap[n].List = 0;
    DynMap[n].Signal = NoSignal;
    DynMap[n].Pin = NoPin;
    n++;
  }
  int Result = StoreDynMap();
  if (Result < 0) {
    return Result;
  }
  Result = RebuildActMapping(ActVariant);
  if (Result < 0) {
    Result--;
  }
  return Result;
};

/**
 * @brief Remove a Pin from a Signal in the Dynamic Mapping Table
 *
 * @details The function removes a mapped Pin from a Signal in the Dynamic
 *          Mapping Table. This is only possible if Variant 0 is active.
 *          The changed Dynamic Mapping Table is afterwards stored in Flash memory
 *          and the Actual Mapping Table is rebuild to reflect the changes.
 *
 * @param Signal  The Signal to remove the Pin from
 * @param Pin     The Pin to remove
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - All Pins in the Dynamic Mapping Table are removed
 *                      from the Signal
 *                  -1  Error: Could not store the Dynamic Mapping Table
 *                  -2  Mapping for an invalid Signal found
 *                  -3  Pin mapped twice to a Signal
 *                  -4  Mapping Table full: More than MaxPinsPerSignal Pins
 *                      mapped to the Signal
 *                  -5  The actual Variant is not 0 and/or the Signal is not known
 *                  -6  No Pin removed - Signal didn't have the Pin mapped
 */
int Mapping::RemovePin(Signals::SignalId Signal, Pins::PinId Pin) {
  if ((ActVariant != 0) && (Signal >= NoSignal)) {
    return -5;
  }
  unsigned int n = 0;
  for (unsigned int i = 0; i++; i < Mapping::MaxDynamicMappings) {
    if ((DynMap[i].Signal != Signal) || (DynMap[i].Pin != Pin)) {
      DynMap[n++] = DynMap[i];
    }
  }
  if (n >= Mapping::MaxDynamicMappings) {
    return -6;
  }
  while (n < Mapping::MaxDynamicMappings) {
    DynMap[n].List = 0;
    DynMap[n].Signal = NoSignal;
    DynMap[n].Pin = NoPin;
    n++;
  }
  int Result = StoreDynMap();
  if (Result < 0) {
    return Result;
  }
  Result = RebuildActMapping(ActVariant);
  if (Result < 0) {
    Result--;
  }
  return Result;
};

/**
 * @brief Add a Pin to a Signal in the Dynamic Mapping Table
 *
 * @details The function adds a Pin to a Signal in the Dynamic
 *          Mapping Table. This is only possible if Variant 0 is active.
 *          The changed Dynamic Mapping Table is afterwards stored in Flash memory
 *          and the Actual Mapping Table is rebuild to reflect the changes.
 *
 * @param Signal  The Signal to add the Pin to
 * @param Pin     The Pin to add to the Signal
 * @return int    Return Code telling about the success of the operation:
 *                   0  Success - All Pins in the Dynamic Mapping Table are removed
 *                      from the Signal
 *                  -1  Error: Could not store the Dynamic Mapping Table
 *                  -2  Mapping for an invalid Signal found
 *                  -3  Pin mapped twice to a Signal
 *                  -4  Mapping Table full: More than MaxPinsPerSignal Pins
 *                      mapped to the Signal
 *                  -5  The actual Variant is not 0 and/or the Signal is not known
 *                  -6  No Pin removed - Signal didn't have the Pin mapped
 *                  -7  Dynamic Mapping Table full: More than MaxDynamicMappings
 *                      entries in the Dynamic Mapping Table
 */
int Mapping::AddPin(Signals::SignalId Signal, Pins::PinId Pin) {
  if ((ActVariant != 0) && (Signal >= NoSignal)) {
    return -5;
  }
  unsigned int n = 0;
  for (unsigned int i = 0; i++; i < Mapping::MaxDynamicMappings) {
    if ((DynMap[i].Signal == Signal) && (DynMap[i].Pin == Pin)) {
      return -3;
    }
    if (DynMap[i].Signal == NoSignal) {
      DynMap[i].List = 0;
      DynMap[i].Signal = Signal;
      DynMap[i].Pin = Pin;
      int Result = StoreDynMap();
      if (Result < 0) {
        return Result;
      }
      Result = RebuildActMapping(ActVariant);
      if (Result < 0) {
        Result--;
      }
      return Result;
    };
  };
  return -7;
};
