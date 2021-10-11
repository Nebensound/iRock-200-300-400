/**
 * @file Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Signals.h"
using namespace Signals;

/**
 * @brief Initialise the Signals Module
 *
 */
void Signals::Init() {
  return;
}

/**
 * @brief Get the name of a Signal
 *
 * @param Id            The Signal which name we want
 * @return const char*  The name of the Signal or "NoSignal" if
 *                      the Signal is not known
 */
const char *Signals::Name(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Name;
  else
    return "NoSignal";
};

/**
 * @brief Get a description of a Signal
 *
 * @param Id            The Signal which description we want
 * @return const char*  A description of the Signal or "Not a Signal"
 *                      if the Signal is not known
 */
const char *Signals::Description(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Description;
  else
    return "Not a Signal";
};

/**
 * @brief Get the Unit of a Signal
 *
 * @param Id            The Signal which unit we want
 * @return const char*  The Unit as text or an empty string
 *                      if the Signal is not known or has no unit
 */
const char *Signals::Unit(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Unit;
  else
    return "";
};

/**
 * @brief Get the SignalType of a Signal
 *
 * @param Id            The Signal which type we want
 * @return SignalType   The SignalType of the Signal or
 *                      NotASignal if the Signal is not known
 */
SignalType Signals::Type(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Type;
  else
    return NotASignal;
};

/**
 * @brief Get the Type of a Signal in text form
 *
 * @param Id            The Signal which type we want
 * @return const char*  A textual version of the SignalType
 *                      or "NotASignal" if the Signal is not known
 */
const char *Signals::TypeName(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    switch (SignalTable[Id].Type) {
      case AnalogInput:
        return "AnalogInput";
      case AnalogOutput:
        return "AnalogOutput";
      case DigitalInput:
        return "DigitalInput";
      case DigitalOutput:
        return "DigitalOutput";
      case Switch:
        return "Switch";
      case Button:
        return "Button";
      default:
        return "NotASignal";
    }
  else
    return "NotASignal";
};
