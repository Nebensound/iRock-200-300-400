#include "ModBus.h"
#include <ArduinoModbus.h>
#include <TaskManagerIO.h>
#include <Cli.h>
#include "ModBusSignals.h"

RS485Class usedInterface = RS485Class(SerialLP1, Pins::Number(PinModBusTxD), Pins::Number(PinModBusDE), Pins::Number(NoPin));

template <typename T>
union convertUnion
{
    T f;
    uint16_t ui16[sizeof(T) / sizeof(uint16_t)];
    uint8_t ui8[sizeof(T) / sizeof(uint8_t)];
    byte b[sizeof(T) / sizeof(uint16_t)];
};

struct ModBusSignal
{
    Signals::SignalId id;
    RegisterType type;
    unsigned int length;
    AnalogSignalType signaltype;
    byte address;
};

#define ModBusSignal(SignalID, RegisterTYPE, DataTYPE, AnalogSignalType) \
    ModBus_##SignalID##_##AnalogSignalType,
typedef enum
{
    ModBus_Data_Version,
    ModBusSignalsList
        NoModBusSignal
} ModBusSignalID;
/* class ModBusData
{
public:
    uint16_t version;
    ModBusSignalsList
}; */
#undef ModBusSignal

#define ModBusSignal(SignalID, RegisterTYPE, DataTYPE, AnalogSignalTYPE) \
    {                                                                    \
        (Signals::SignalId)SignalID,                                     \
        (RegisterType)RegisterTYPE,                                      \
        max(sizeof(DataTYPE) / sizeof(uint16_t), (unsigned int)1),       \
        (AnalogSignalType)AnalogSignalTYPE,                              \
        (byte)0},
ModBusSignal ModBusSignals[] = {
    {(Signals::SignalId)NoSignal, InputRegister, 1, (AnalogSignalType)None, (byte)0},
    ModBusSignalsList};
#undef ModBusSignal

class ModBusHandler : public Executable
{
public:
    unsigned int numberOfCoils;
    unsigned int numberOfDiscreteInputs;
    unsigned int numberOfInputRegisters;
    unsigned int numberOfHoldingRegisters;

    ModBusHandler()
    {
        numberOfCoils = 0;
        numberOfDiscreteInputs = 0;
        numberOfInputRegisters = 0;
        numberOfHoldingRegisters = 0;
        for (size_t i = 0; i < sizeof(ModBusSignals) / sizeof(ModBusSignal); i++)
        {
            switch (ModBusSignals[i].type)
            {
            case Coil:
                ModBusSignals[i].address = numberOfCoils;
                numberOfCoils += ModBusSignals[i].length;
                break;
            case DiscreteInput:
                ModBusSignals[i].address = numberOfDiscreteInputs;
                numberOfDiscreteInputs += ModBusSignals[i].length;
                break;
            case InputRegister:
                ModBusSignals[i].address = numberOfInputRegisters;
                numberOfInputRegisters += ModBusSignals[i].length;
                break;
            case HoldingRegister:
                ModBusSignals[i].address = numberOfHoldingRegisters;
                numberOfHoldingRegisters += ModBusSignals[i].length;
                break;

            default:
                break;
            }
        }
    }

    void
    exec()
    {
        if (Signals::GetDigitalValue(ModBus_enable))
        {
            write();
            ModbusRTUServer.poll();
            for (size_t i = 0; i < sizeof(ModBusSignals) / sizeof(ModBusSignal); i++)
            {
                if (ModBusSignals[i].type == Coil || ModBusSignals[i].type == HoldingRegister)
                    read((ModBusSignalID)i);
            }
        }
    };

    void write()
    {
        for (size_t i = 0; i < sizeof(ModBusSignals) / sizeof(ModBusSignal); i++)
        {
            write((ModBusSignalID)i);
        }
    }

    void write(ModBusSignalID id)
    {
        if (id == ModBus_Data_Version)
        {
            ModbusRTUServer.inputRegisterWrite(0, MODBUS_DATA_VERSION);
        }
        else
        {
            switch (ModBusSignals[id].type)
            {
            case Coil:
            case DiscreteInput:
            {
                uint8_t value = Signals::GetDigitalValue(ModBusSignals[id].id);
                if (ModBusSignals[id].type == Coil)
                    ModbusRTUServer.coilWrite(ModBusSignals[id].address, value);

                if (ModBusSignals[id].type == DiscreteInput)
                    ModbusRTUServer.discreteInputWrite(ModBusSignals[id].address, value);
            }
            break;
            case HoldingRegister:
            case InputRegister:
            {
                convertUnion<decltype(Signals::GetAnalogValue(ModBusSignals[id].id))> value;
                switch (ModBusSignals[id].signaltype)
                {
                case Raw:
                    value.f == Signals::GetAnalogRaw(ModBusSignals[id].id);
                    break;
                case Min:
                    value.f == Signals::GetAnalogMin(ModBusSignals[id].id);
                    break;
                case Max:
                    value.f == Signals::GetAnalogMax(ModBusSignals[id].id);
                    break;
                case Value:
                    value.f == Signals::GetAnalogValue(ModBusSignals[id].id);
                    break;

                default:
                    break;
                }
                if (ModBusSignals[id].type == HoldingRegister)
                {
                    for (size_t i = 0; i < sizeof(value) / sizeof(uint16_t); i++)
                    {
                        ModbusRTUServer.holdingRegisterWrite(ModBusSignals[id].address, value.ui16[i]);
                    }
                }
                if (ModBusSignals[id].type == InputRegister)
                    ModbusRTUServer.writeInputRegisters(ModBusSignals[id].address, value.ui16, sizeof(value) / sizeof(uint16_t));
            }
            break;
            default:
                break;
            }
        }
    }

    void read(ModBusSignalID id)
    {
        if (id == ModBus_Data_Version)
        {
            Cli::printInfo("Modbus Data Version " + String(ModbusRTUServer.inputRegisterRead(0)) + " is used!");
        }
        else
        {
            switch (ModBusSignals[id].type)
            {
            case Coil:
            {
                int value = ModbusRTUServer.coilRead(ModBusSignals[id].address);
                Signals::SetDigitalValue(ModBusSignals[id].id, (bool)value);
            }
            break;
            case DiscreteInput:
            {
                int value = ModbusRTUServer.discreteInputRead(ModBusSignals[id].address);
                Signals::SetDigitalValue(ModBusSignals[id].id, (bool)value);
            }
            break;
            case HoldingRegister:
            {
                convertUnion<decltype(Signals::GetAnalogValue(ModBusSignals[id].id))> value;
                for (size_t i = 0; i < sizeof(value) / sizeof(uint16_t); i++)
                {
                    value.ui16[i] = (uint16_t)ModbusRTUServer.holdingRegisterRead(ModBusSignals[i].address + i);
                }
                Signals::SetAnalogValue(ModBusSignals[id].id, value.f);
            }
            break;
            case InputRegister:
            {
                convertUnion<decltype(Signals::GetAnalogValue(ModBusSignals[id].id))> value;
                for (size_t i = 0; i < sizeof(value) / sizeof(uint16_t); i++)
                {
                    value.ui16[i] = (uint16_t)ModbusRTUServer.inputRegisterRead(ModBusSignals[i].address + i);
                }
                Signals::SetAnalogValue(ModBusSignals[id].id, value.f);
            }
            break;
            default:
                break;
            }
        }
        for (size_t i = 0; i < sizeof(ModBusSignals) / sizeof(ModBusSignal); i++)
        {
        }
    }

protected:
};
static ModBusHandler *ModBusTask = new ModBusHandler();

void ModBus::setup(unsigned int interval, int id)
{
    Signals::SetDigitalValue(ModBus_enable, true);
    SerialLP1.begin(9600);
    while (!SerialLP1)
        ;
    if (!ModbusRTUServer.begin(usedInterface, id, 9600))
    {
        Cli::printError("Failed to start Modbus RTU Server!");
        while (1)
            ;
    }

    ModbusRTUServer.configureCoils(0x00, ModBusTask->numberOfCoils);
    ModbusRTUServer.configureDiscreteInputs(0x00, ModBusTask->numberOfDiscreteInputs);
    ModbusRTUServer.configureInputRegisters(0x00, ModBusTask->numberOfInputRegisters);
    ModbusRTUServer.configureHoldingRegisters(0x00, ModBusTask->numberOfHoldingRegisters);
    ModBusTask->write();
    taskManager.scheduleFixedRate(interval, ModBusTask, TIME_MILLIS, true);
}