/**
 * @file ModBusSignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2022
 *
 */

#define MODBUS_DATA_VERSION 99

typedef enum
{
    Coil,            // 1 bit Read and write
    DiscreteInput,   // 1 bit Read only
    InputRegister,   // 16 bit Read only
    HoldingRegister, // 16 bit Read and write
    NoRegister
} RegisterType;

typedef enum
{
    None,
    Value,
    Raw,
    Max,
    Min
} AnalogSignalType;

/**
 * @brief list of all signals and there Max and Mins that will trigger final shut off
 *
 * @param SignalID          signal id of the Signal
 * @param RegisterType      The type of register
 * @param Datatype          The type of Data transmitted (float, int ...).
 * @param AnalogSignalType  Max, Min, raw, Value
 */
// clang-format off
//               SignalID       RegisterType    Datatype    AnalogSignalType
#define ModBusSignalsList \
    ModBusSignal(MP_C1,         InputRegister,  float,      Value) \
    ModBusSignal(MP_C1,         InputRegister,  float,      Max) \
    ModBusSignal(MP_C1,         InputRegister,  float,      Min) \
    ModBusSignal(MP_C2,         InputRegister,  float,      Value) \
    ModBusSignal(MP_C2,         InputRegister,  float,      Max) \
    ModBusSignal(MP_C2,         InputRegister,  float,      Min) \
    ModBusSignal(MP_C3,         InputRegister,  float,      Value) \
    ModBusSignal(MP_C3,         InputRegister,  float,      Max) \
    ModBusSignal(MP_C3,         InputRegister,  float,      Min) \
    ModBusSignal(MP_C4,         InputRegister,  float,      Value) \
    ModBusSignal(MP_C4,         InputRegister,  float,      Max) \
    ModBusSignal(MP_C4,         InputRegister,  float,      Min) \
    ModBusSignal(BU_C1,         DiscreteInput,  bool,       None) \
    ModBusSignal(BU_C2,         DiscreteInput,  bool,       None) \
    ModBusSignal(BU_C3,         DiscreteInput,  bool,       None) \
    ModBusSignal(BU_C4,         DiscreteInput,  bool,       None) \
    ModBusSignal(CPU_TEMP,      InputRegister,  float,      Value) \
    ModBusSignal(Temp_L,        InputRegister,  float,      Value) \
    ModBusSignal(Temp_L_sw,     InputRegister,  float,      Value) \
    ModBusSignal(Temp_C,        InputRegister,  float,      Value) \
    ModBusSignal(AD_Charge,     InputRegister,  float,      Value) \
    ModBusSignal(AD_Load,       InputRegister,  float,      Value) \
    ModBusSignal(AD_Load_sw,    InputRegister,  float,      Value) \
    ModBusSignal(AD_Shunt,      InputRegister,  float,      Value) \
    ModBusSignal(Alarm,         DiscreteInput,  bool,       None) \
    ModBusSignal(C_discon,      DiscreteInput,  bool,       None) \
    ModBusSignal(L_discon,      DiscreteInput,  bool,       None) \
    ModBusSignal(L_sw_discon,   DiscreteInput,  bool,       None)
// clang-format on