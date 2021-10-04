/**
 * @file Pins.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Pins.h"
using namespace Pins;

/**
 * @brief Get the name of a Pin
 *
 * @param Id            The Pin to get the name
 * @return const char*  A pointer to the name of the Pin, or the text "NoPin"
 *                      in Case of a problem.
 */
const char *Pins::Name(PinId Id) {
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Name;
  else
    return "NoPin";
};

/**
 * @brief Get a description of the Pin
 *
 * @param Id            The Pin to get the description
 * @return const char*  A pointer to the description of the Pin, or the text "Not a Pin"
 *                      in Case of a problem.
 */
const char *Pins::Description(PinId Id) {
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Description;
  else
    return "Not a Pin";
};

/**
 * @brief Get the PinType of a Pin
 *
 * @param Id        The Pin to get the PinType for
 * @return PinType  The PinType of the Pin
 */
PinType Pins::Type(PinId Id) {
  if ((Id >= 0) && (Id < NoPin))
    return PinTable[Id].Type;
  else
    return NotAPin;
};

/**
 * @brief Get the PinType of a Pin as text
 *
 * @param Id            The Pin to get the PinType as text for
 * @return const char*  The PinType of the Pin as a text
 */
const char *Pins::TypeName(PinId Id) {
  if ((Id >= 0) && (Id < NoPin))
    switch (PinTable[Id].Type) {
      case AnalogInputPin:
        return "AnalogInputPin";
      case AnalogOutputPin:
        return "AnalogOutputPin";
      case DigitalInputPin:
        return "DigitalInputPin";
      case DigitalInputPullUpPin:
        return "DigitalInputPullUpPin";
      case DigitalInputPullDownPin:
        return "DigitalInputPullDownPin";
      case DigitalOutputPin:
        return "DigitalOutputPin";
      case VrefIntExternPin:
        return "VrefIntExternPin";
      default:
        return "NotAPin";
    }
  else
    return "NotAPin";
};
