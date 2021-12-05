/**
 * @file Mapping.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with the Mapping of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Mapping.h>
#include <MappingTable.h>
#include <PersistentStorage.h>

static MappingTableRecord DynMap[Mapping::MaxDynamicMappings];
static Pins::PinId ActMapping[NoSignal][MaxPinsPerSignal];
static unsigned int ActVariant = 1;

/**
 * @brief Clear the Actual Mapping Table
 *
 */
static void ClearActMapping()
{
  for (int i = 0; i < NoSignal; i++)
  {
    for (int j = 0; j < MaxPinsPerSignal; j++)
    {
      ActMapping[i][j] = NoPin;
    }
  }
};

/**
 * @brief Adding a Pin to a Signal in the Actual Mapping Table
 *
 * @param Signal      The Signal where to add the Pin
 * @param Pin         The Pin to add to the Signal
 * @return ErrorCode  Error Code telling about the success of the operation:
 *                      Ok              Success - the Pin has been added to the Signal
 *                      InvalidSignal   Invalid Signal
 *                      AlreadyMapped   Pin already mapped to the Signal
 *                      TooManyPins     Mapping Table Full - Already more than MaxPinsPerSignal
 *                                      mapped to the Signal.
 */
static Mapping::ErrorCode AddToActMapping(Signals::SignalId Signal, Pins::PinId Pin)
{
  if (Signal < NoSignal)
  {
    for (unsigned int n = 0; n < MaxPinsPerSignal; n++)
    {
      if (ActMapping[Signal][n] == Pin)
      {
        return Mapping::ErrorCode::AlreadyMapped;
      }
      if (ActMapping[Signal][n] == NoPin)
      {
        ActMapping[Signal][n] = Pin;
        return Mapping::ErrorCode::Ok;
      }
    }
    return Mapping::ErrorCode::TooManyPins;
  }
  return Mapping::ErrorCode::InvalidSignal;
};

/**
 * @brief Clear the Dynamic Mapping Table
 *
 */
static void ClearDynMap()
{
  for (int i = 0; i < Mapping::MaxDynamicMappings; i++)
  {
    DynMap[i].List = 0;
    DynMap[i].Signal = NoSignal;
    DynMap[i].Pin = NoPin;
  }
}

/**
 * @brief Load the Dynamic Mapping Table from Flash Memory
 *
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - the Dynamic Mapping Table has been loaded from Flash
 *                      ErrorLoadingDynamicMapping  Error - Could not load the Dynamic Mapping Table (the Dynamic
 *                                                  Mapping Table has been cleared)
 */
static Mapping::ErrorCode LoadDynMap()
{
  ClearDynMap();
  Store::read((char *)Mapping::DynMapName, sizeof(DynMap), (byte *)&DynMap);
  return Mapping::ErrorCode::Ok;
}

/**
 * @brief Save the Dynamic Mapping Table to Flash Memory
 *
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - the Dynamic Mapping Table has been stored into Flash
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
static Mapping::ErrorCode StoreDynMap()
{
  Store::write((char *)Mapping::DynMapName, sizeof(DynMap), (byte *)&DynMap);
  return Mapping::ErrorCode::Ok;
}

/**
 * @brief Rebuild the Actual Mapping Table for the given Variant
 *
 * @param Variant     The Variant to load:
 *                        0  Use the Dynamic Mapping Table
 *                      1-n  Use the predefined Mapping List <n>
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok              Success - the Actual Mapping Table has been rebuild
 *                      InvalidVariant  Invalid Variant (the Actual Mapping Table will not be changed)
 *                      InvalidSignal   Invalid Signal
 *                      AlreadyMapped   Pin already mapped to the Signal
 *                      TooManyPins     Mapping Table Full - Already more than MaxPinsPerSignal
 *                                      mapped to the Signal
 */
static Mapping::ErrorCode RebuildActMapping(unsigned int Variant)
{
  if (Variant >= Mapping::MaxVariants)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  ClearActMapping();
  Mapping::ErrorCode Result = Mapping::ErrorCode::Ok;
  for (unsigned int n = 0; n < NoOfAllMappings; n++)
  {
    if (MappingTable[n].List == 0)
    {
      if (Result == Mapping::ErrorCode::Ok)
      {
        Result = AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
      }
      else
      {
        AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
      }
    }
  }
  if (Variant > 0)
  {
    for (unsigned int n = 0; n < NoOfAllMappings; n++)
    {
      if (MappingTable[n].List == Variant)
      {
        if (Result == Mapping::ErrorCode::Ok)
        {
          Result = AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
        }
        else
        {
          AddToActMapping(MappingTable[n].Signal, MappingTable[n].Pin);
        }
      }
    }
  }
  else
  {
    for (unsigned int n = 0; n < Mapping::MaxDynamicMappings; n++)
    {
      if (DynMap[n].Signal != NoSignal)
      {
        if (Result == Mapping::ErrorCode::Ok)
        {
          Result = AddToActMapping(DynMap[n].Signal, DynMap[n].Pin);
        }
        else
        {
          AddToActMapping(DynMap[n].Signal, DynMap[n].Pin);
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
void Mapping::Init()
{
  ActVariant = 1;
  ClearDynMap();
  ClearActMapping();
};

/**
 * @brief Switch the Actual Mapping Table to a Variant
 *
 * @param Variant     The Variant to load:
 *                        0 Use the Dynamic Mapping Table (will be load from Flash)
 *                      1-n Use the predefined Mapping List <n>
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - the Actual Mapping Table has been rebuild
 *                      InvalidVariant              Invalid Variant (the Actual Mapping Table will not be changed)
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      ErrorLoadingDynamicMapping  Error - Could not load the Dynamic Mapping Table (the Dynamic
 *                                                  Mapping Table has been cleared and applied to the Actual Mapping)
 */
Mapping::ErrorCode Mapping::SwitchMap(unsigned int Variant)
{
  if (Variant >= Mapping::MaxVariants)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  ActVariant = Variant;
  Mapping::ErrorCode Result = Mapping::ErrorCode::Ok;
  if (Variant == 0)
  {
    Result = LoadDynMap();
  }
  if (Result != Mapping::ErrorCode::Ok)
  {
    Result = RebuildActMapping(ActVariant);
  }
  else
  {
    RebuildActMapping(ActVariant);
  }
  return Result;
};

/**
 * @brief Get the actual configured Mapping Variant
 *
 * @return unsigned int   The actual configured Mapping Variant (0 = Dynamic Mapping List)
 */
unsigned int Mapping::ActualMap()
{
  return ActVariant;
}

/**
 * @brief Get the <n>-th Pin of a Signal
 *
 * @param Signal        The Signal for which to get the Pin for
 * @param n             The number of the mapped Pin (0 ist the first Pin)
 * @return Pins::PinId  The Pin mapped to the Signal or NoPin if the Signal
 *                      is not known or <n> does not point to a mapped Pin
 */
Pins::PinId Mapping::GetPin(Signals::SignalId Signal, unsigned int n)
{
  if ((Signal < NoSignal) && (n < MaxPinsPerSignal))
  {
    return ActMapping[Signal][n];
  }
  return NoPin;
};

/**
 * @brief Return the number of Pins mapped to a Signal
 *
 * @param Signal          The Signal for which to get the number of mapped Pins
 * @return unsigned int   The number of mapped Pins or 0 if the Signal is not
 *                        known or mapped
 */
unsigned int Mapping::NoOfPins(Signals::SignalId Signal)
{
  if (Signal < NoSignal)
  {
    for (unsigned int n = 0; n < MaxPinsPerSignal; n++)
    {
      if (ActMapping[Signal][n] == NoPin)
        return n;
    }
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
 * @param Signal      The Signal for which the Pins should be cleared/removed
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - All Pins in the Dynamic Mapping Table are removed
 *                                                  from the Signal
 *                      InvalidVariant              The actual Variant is not 0
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      PinNotMapped                No Pins removed - Signal didn't have Pins mapped
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
Mapping::ErrorCode Mapping::ClearSignal(Signals::SignalId Signal)
{
  if (ActVariant != 0)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  if (Signal >= NoSignal)
  {
    return Mapping::ErrorCode::InvalidSignal;
  }
  unsigned int n = 0;
  for (unsigned int i = 0; i < Mapping::MaxDynamicMappings; i++)
  {
    if (DynMap[i].Signal != Signal)
    {
      DynMap[n++] = DynMap[i];
    }
  }
  if (n >= Mapping::MaxDynamicMappings)
  {
    return Mapping::ErrorCode::PinNotMapped;
  }
  while (n < Mapping::MaxDynamicMappings)
  {
    DynMap[n].List = 0;
    DynMap[n].Signal = NoSignal;
    DynMap[n].Pin = NoPin;
    n++;
  }
  Mapping::ErrorCode Result = StoreDynMap();
  if (Result == Mapping::ErrorCode::Ok)
  {
    Result = RebuildActMapping(ActVariant);
  }
  else
  {
    RebuildActMapping(ActVariant);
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
 * @param Signal      The Signal to remove the Pin from
 * @param Pin         The Pin to remove
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - Pin in the Dynamic Mapping Table is removed
 *                                                  from the Signal
 *                      InvalidVariant              The actual Variant is not 0
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      PinNotMapped                No Pins removed - Signal didn't have Pins mapped
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
Mapping::ErrorCode Mapping::RemovePin(Signals::SignalId Signal, Pins::PinId Pin)
{
  if (ActVariant != 0)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  if (Signal >= NoSignal)
  {
    return Mapping::ErrorCode::InvalidSignal;
  }
  unsigned int n = 0;
  for (unsigned int i = 0; i < Mapping::MaxDynamicMappings; i++)
  {
    if ((DynMap[i].Signal != Signal) || (DynMap[i].Pin != Pin))
    {
      DynMap[n++] = DynMap[i];
    }
  }
  if (n >= Mapping::MaxDynamicMappings)
  {
    return Mapping::ErrorCode::PinNotMapped;
  }
  while (n < Mapping::MaxDynamicMappings)
  {
    DynMap[n].List = 0;
    DynMap[n].Signal = NoSignal;
    DynMap[n].Pin = NoPin;
    n++;
  }
  Mapping::ErrorCode Result = StoreDynMap();
  if (Result == Mapping::ErrorCode::Ok)
  {
    Result = RebuildActMapping(ActVariant);
  }
  else
  {
    RebuildActMapping(ActVariant);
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
 * @param Signal      The Signal to add the Pin to
 * @param Pin         The Pin to add to the Signal
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - Pin added to the Dynamic Mapping Table for the Signal
 *                      InvalidVariant              The actual Variant is not 0
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      TooManyMappings             Dynamic Mapping Table full - More than MaxDynamicMappings
 *                                                  entries in the Dynamic Mapping Table
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
Mapping::ErrorCode Mapping::AddPin(Signals::SignalId Signal, Pins::PinId Pin)
{
  if (ActVariant != 0)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  if (Signal >= NoSignal)
  {
    return Mapping::ErrorCode::InvalidSignal;
  }
  for (unsigned int n = 0; n < MaxPinsPerSignal; n++)
  {
    if (ActMapping[Signal][n] == Pin)
    {
      return Mapping::ErrorCode::AlreadyMapped;
    }
  }
  for (unsigned int i = 0; i < Mapping::MaxDynamicMappings; i++)
  {
    if ((DynMap[i].Signal == Signal) && (DynMap[i].Pin == Pin))
    {
      return Mapping::ErrorCode::AlreadyMapped;
    }
    if (DynMap[i].Signal == NoSignal)
    {
      Mapping::ErrorCode Result = AddToActMapping(Signal, Pin);
      if (Result == Mapping::ErrorCode::Ok)
      {
        DynMap[i].List = 0;
        DynMap[i].Signal = Signal;
        DynMap[i].Pin = Pin;
        Result = StoreDynMap();
        if (Result == Mapping::ErrorCode::Ok)
        {
          Result = RebuildActMapping(ActVariant);
        }
        else
        {
          RebuildActMapping(ActVariant);
        }
      }
      return Result;
    }
  }
  return Mapping::ErrorCode::TooManyMappings;
};

/**
 * @brief Clear the complete Dynamic Mapping Table
 *
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - The Dynamic Mapping Table has been cleared
 *                      InvalidVariant              The actual Variant is not 0
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      TooManyMappings             Dynamic Mapping Table full - More than MaxDynamicMappings
 *                                                  entries in the Dynamic Mapping Table
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
Mapping::ErrorCode Mapping::ClearMap(void)
{
  if (ActVariant != 0)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  ClearDynMap();
  Mapping::ErrorCode Result = StoreDynMap();
  if (Result == Mapping::ErrorCode::Ok)
  {
    Result = RebuildActMapping(ActVariant);
  }
  else
  {
    RebuildActMapping(ActVariant);
  }
  return Result;
};

/**
 * @brief Copy a Variant into the Dynamic Mapping Table
 *
 * @param Variant     The Variant to copy into the Dynamic Mapping Table
 * @return ErrorCode  Return Code telling about the success of the operation:
 *                      Ok                          Success - The Dynamic Mapping Table has been cleared
 *                      InvalidVariant              The actual Variant is not 0 or the specifiec Variant to
 *                                                  copy from is invalid
 *                      InvalidSignal               Invalid Signal
 *                      AlreadyMapped               Pin already mapped to the Signal
 *                      TooManyPins                 Mapping Table Full - Already more than MaxPinsPerSignal
 *                                                  mapped to the Signal
 *                      TooManyMappings             Dynamic Mapping Table full - More than MaxDynamicMappings
 *                                                  entries in the Dynamic Mapping Table, there may be other
 *                                                  mappings for the Variant which are not copied, the partial
 *                                                  list of Dynamic Mappings will be activated
 *                      ErrorStoringDynamicMapping  Error - Could not store the Dynamic Mapping Table
 */
Mapping::ErrorCode Mapping::CopyMap(unsigned int Variant)
{
  if (ActVariant != 0)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  if (Variant >= Mapping::MaxVariants)
  {
    return Mapping::ErrorCode::InvalidVariant;
  }
  ClearDynMap();
  Mapping::ErrorCode Result = Mapping::ErrorCode::Ok;
  unsigned int n = 0;
  for (unsigned int i = 0; i < NoOfAllMappings; i++)
  {
    if (MappingTable[i].List == Variant)
    {
      DynMap[n++] = MappingTable[i];
    }
    if (n >= Mapping::MaxDynamicMappings)
    {
      Result = Mapping::ErrorCode::TooManyMappings;
      break;
    }
  }
  if (Result == Mapping::ErrorCode::Ok)
  {
    Result = StoreDynMap();
  }
  else
  {
    StoreDynMap();
  }
  if (Result == Mapping::ErrorCode::Ok)
  {
    Result = RebuildActMapping(ActVariant);
  }
  else
  {
    RebuildActMapping(ActVariant);
  }
  return Result;
};

/**
 * @brief Get the number of Mappings in a Variant
 *
 * @details If the Variant given is 0 the Dynamic Mapping Table is
 *          referenced, otherwise the hard-coded Variant from the
 *          main Mapping Table is referenced
 *
 * @param Variant   The Variant to report about (0 means Dynamic Mapping Table)
 * @return int      The number of Mappings for the referenced Variant or -1 in Case of an error
 */
unsigned int Mapping::NoOfMappings(unsigned int Variant)
{
  if (Variant >= Mapping::MaxVariants)
  {
    return -1;
  }
  unsigned int n = 0;
  if (Variant != 0)
  {
    for (unsigned int i = 0; i < NoOfAllMappings; i++)
    {
      if (MappingTable[i].List == Variant)
      {
        n++;
      }
    }
  }
  else
  {
    for (unsigned int i = 0; i < MaxDynamicMappings; i++)
    {
      if (DynMap[i].Signal != NoSignal)
      {
        n++;
      }
    }
  }
  return n;
};

/**
 * @brief Get the Signal of a Mapping in a Variant
 *
 * @details If the Variant given is 0 the Dynamic Mapping Table is
 *          referenced, otherwise the hard-coded Variant from the
 *          main Mapping Table is referenced
 *
 * @param Variant     The Variant to report about (0 means Dynamic Mapping Table)
 * @param MappingNo   The number of the Mapping in the Variant to report about
 * @return SignalId   The Signal mapped in the referenced Mapping or NoSignal in case of an error
 */
Signals::SignalId Mapping::MappedSignal(unsigned int Variant, unsigned int MappingNo)
{
  if (Variant >= Mapping::MaxVariants)
  {
    return NoSignal;
  }
  unsigned int n = 0;
  if (Variant != 0)
  {
    for (unsigned int i = 0; i < NoOfAllMappings; i++)
    {
      if (MappingTable[i].List == Variant)
      {
        if (n == MappingNo)
        {
          return MappingTable[i].Signal;
        }
        n++;
      }
    }
  }
  else
  {
    if (MappingNo < MaxDynamicMappings)
    {
      return DynMap[MappingNo].Signal;
    }
  }
  return NoSignal;
};

/**
 * @brief Get the Pin of a Mapping in a Variant
 *
 * @details If the Variant given is 0 the Dynamic Mapping Table is
 *          referenced, otherwise the hard-coded Variant from the
 *          main Mapping Table is referenced
 *
 * @param Variant     The Variant to report about (0 means Dynamic Mapping Table)
 * @param MappingNo   The number of the Mapping in the Variant to report about
 * @return SignalId   The Pin mapped in the referenced Mapping or NoPin in case of an error
 */
Pins::PinId Mapping::MappedPin(unsigned int Variant, unsigned int MappingNo)
{
  if (Variant >= Mapping::MaxVariants)
  {
    return NoPin;
  }
  unsigned int n = 0;
  if (Variant != 0)
  {
    for (unsigned int i = 0; i < NoOfAllMappings; i++)
    {
      if (MappingTable[i].List == Variant)
      {
        if (n == MappingNo)
        {
          return MappingTable[i].Pin;
        }
        n++;
      }
    }
  }
  else
  {
    if (MappingNo < MaxDynamicMappings)
    {
      return DynMap[MappingNo].Pin;
    }
  }
  return NoPin;
};
