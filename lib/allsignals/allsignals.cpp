/**
 * @file allsignals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief contains all definitions for the signals and includes the IO to do so.
 * @version 0.2
 * @date 23.09.2021
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#include "allsignals.h"
#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <IO.h>

volatile uint8_t allsignals_taskId;

/**
 * @brief Defines the struct with the fixed (stored only in flash) signal data.
 *
 */
struct SignaldataFixed
{
    SignaldataFixedDATA
};

/**
 * @brief Defines the struct with the flexible (stored in ram) signal data.
 *
 */
struct SignaldataFlex
{
    SignaldataFlexDATA
};

/**
 * @brief Array containing all fixed signal data indexed by SingnalID.
 *
 */
extern const SignaldataFixed signaldataFI[LastSignalID];

/**
 * @brief Array containing all flexible signal data indexed by IOID.
 *
 */
extern SignaldataFlex signaldataFL[LastIOID];

/**
 * Define signaldataFI in flash only
 */
const SignaldataFixed signaldataFI[LastSignalID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_NAME, VAR##_UNIT, VAR##_S_TYPE, VAR##_DES},
        REVEAL(ALL_SIGNALS)
#undef X
#undef STR
};

/**
 * Define signaldataFL in RAM
 */
SignaldataFlex signaldataFL[LastIOID];

/**
 * @brief Array that lists a SignalID for every IOID.
 *
 */
SignalID IOIDtoSignalID[LastIOID] = {
#define X(VAR) VAR##SignalID,
    ALL_IOS
#undef X
};

/**
 * @brief Get IOID from Signal ID.
 *
 * @param id Signal ID
 * @param index The IOID, if there is more than one ID associated to a Signal.
 * @return IOID - LastIOID on error
 */
static IOID getIOID(SignalID id, byte index = 0)
{
    IOID result[POSSIBLE_IOS_PER_SIGNAL];
    for (byte i = 0; i < POSSIBLE_IOS_PER_SIGNAL; i++)
    {
        result[i] = LastIOID;
    }

    for (byte i = 0, j = 0; i < LastIOID; i++)
    {
        if (IOIDtoSignalID[i] == id)
        {
            result[j] = (IOID)i;
            j++;
        }
        return result[index];
    }
    return LastIOID;
}

/**
 * @brief Initialize a signal.
 *
 * @param id SignalID
 * @return bool - false on error
 */
static bool AllsignalsInit(SignalID id)
{
    bool status = true;
    for (byte i = 0; i < POSSIBLE_IOS_PER_SIGNAL; i++)
    {
        IOID newid = getIOID(id, i);
        if (newid == LastIOID)
        {
            if (i == 0)
                return false;
            break;
        }
        else
        {
            switch (signaldataFI->m_stype)
            {
            case analogoutput:
            case digitaloutput:
                status = status && IO::init(newid);
                //io.write(signaldataFL.analog);
                break;
            case analoginput:
            case digitalinput:
                status = status && IO::init(newid);
                break;
            default:
                break;
            }
        }
    }
    return status;
}

/**
 * @brief Setup of the signals and IO. Serial may be set up prior to calling.
 *
 * @param print true if setup should be printed to serial.
 */
void Allsignals::setup(bool print)
{
    Serial.print(F("Welcome to iRock version ###DEVELOPERVERSION###"));
#if defined(IROCK_V1)
    Serial.println(F(" (HW: 1.0.0)"));
#elif defined(IROCK_V1_1)
    Serial.println(F(" (HW: 1.1.0)"));
#elif defined(IROCK_V2)
    Serial.println(F(" (HW: 2.0.0)"));
#else
    Serial.println("");
#endif

    // Initialise IO
#if defined(IROCK_V1) || defined(IROCK_V1_1) || defined(IROCK_V2)
    //LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
    analogReadResolution(12);
    //ADC_SAMPLINGTIME_INTERNAL;
    // ADC_SAMPLETIME_160CYCLES_5;
    //ADC_OVERSAMPLING_RATIO_16;
#endif // IROCK_V1 || IROCK_V1_1 || IROCK_V2
    for (SignalID i = (SignalID)0; i != LastSignalID; i = (SignalID)(i + 1))
    {
        bool status = AllsignalsInit(i);
        IOID ioid = getIOID(i);
        if (status)
        {
            Serial.print(F("Signal \""));
            Serial.print(signaldataFI[i].m_name);
            Serial.print(F("\" has been set up on IO \""));
            IO::printpin(ioid);
            Serial.println(F("\""));
        }
        else
        {
            Serial.print(F("There was a problem setting up Signal \""));
            Serial.print(signaldataFI[i].m_name);
            Serial.println(F("\"!"));
        }
    }

    /*     // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay + 1, readsensors);
//taskManager.scheduleOnce(delay * 2, processdata);
#ifdef LED1_EXISTS
    LED1.blink(delay);
#endif
#ifdef LED2_EXISTS
    LED2.blink(delay);
#endif
#ifdef LED3_EXISTS
    LED3.blink(delay);
#endif
#ifdef LED4_EXISTS
    LED4.blink(delay);
#endif
#ifdef LED5_EXISTS
    LED5.blink(delay);
#endif
    PRINTLN("All LED's blinked once!", print) */
    allsignals_taskId = taskManager.scheduleFixedRate(UPDATE_INTERVAL, Allsignals::update);
    Serial.println("Setup Hardware complete");
}

/**
 * @brief Get the Signal ID from IOID
 *
 * @param id IOID
 * @return SignalID
 */
static SignalID getSignalID(IOID id)
{
    return IOIDtoSignalID[id];
}

/**
 * @brief Read a value for a signal, here analog inputs and outputs.
 *
 * @param id Signal ID of the signal
 * @param type The value that should be read, e.g. MAX or RAW.
 * @param print true if printed to commandline
 * @return int
 */
int Allsignals::read(SignalID id, Analogvaluetype type, bool print)
{
    switch (signaldataFI[id].m_stype)
    {
    case analoginput:

    case digitalinput:
        /* code */
        break;
    case analogoutput:
    case digitaloutput:
        /* code */
        break;

    default:
        break;
    }
    //dev
    return 0;
}

/**
 * @brief Read a value for a signal, here digital inputs and outputs.
 *
 * @param id Signal ID of the signal
 * @param print true if printed to commandline
 * @return bool
 */
bool Allsignals::read(SignalID id, bool print)
{
    //dev
    return true;
}

/**
 * @brief Write a value for a signal, here analog. Take care that may only signals of type output are written to.
 *
 * @param id Signal ID of the signal, output only
 * @param value The analog RAW value that should be written to the analog output. Take care the RAW value may be scaled and correctted by the cal values.
 * @return bool - false on error
 */
bool Allsignals::write(SignalID id, unsigned int value)
{
    return false;
}

/**
 * @brief Write a value for a signal, here digital. Take care that may only signals of type output are written to.
 *
 * @param id Signal ID of the signal, output only
 * @param value The digital RAW value that should be written to the digital output.
 * @return bool - false on error
 */
bool Allsignals::write(SignalID id, bool value)
{
    bool status = true;
    for (byte i = 0; i < POSSIBLE_IOS_PER_SIGNAL; i++)
    {
        IOID newid = getIOID(id, i);
        if (newid == LastIOID)
        {
            if (i == 0)
                return false;
            break;
        }
        else
        {
            switch (signaldataFI[id].m_stype)
            {
            case analogoutput:
            case digitaloutput:
                status = status && IO::write(newid, value);
                break;
            case analoginput:
            case digitalinput:
                return false;
                break;
            default:
                break;
            }
        }
    }
    return status;
}

/**
 * @brief Gives back a struct with all the infos for a signal.
 *
 * @param id Signal ID of the signal
 * @return Signaldata
 */
//Signaldata Allsignals::info(SignalID id)
//{
//}

/**
 * @brief Returns the name of a signal.
 *
 * @param id Signal ID of the signal
 * @return name
 */
const char *name(SignalID id)
{
    return signaldataFI[id].m_name;
}

/**
 * @brief Returns the description of a signal.
 *
 * @param id Signal ID of the signal
 * @return description
 */
const char *description(SignalID id)
{
    return signaldataFI[id].m_description;
}

/**
 * @brief Returns the unit of a signal.
 *
 * @param id Signal ID of the signal
 * @return unit
 */
const char *unit(SignalID id)
{
    return signaldataFI[id].m_unit;
}

/**
 * @brief Returns the signaltype of a signal.
 *
 * @param id Signal ID of the signal
 * @return SignalType
 */
SignalType type(SignalID id)
{
    return signaldataFI[id].m_stype;
}

/**
 * @brief Reads the value of a digital signal.
 *
 * The function returns false if the signal is not a
 * digital signal.
 *
 * @param id Signal ID of the signal
 * @param last If set the last (previous) value of the
 *        digital signal is returned instead of the
 *        actual one
 * @return value or last (previouse value) or false in
 *         case of an error
 */
bool readDigital(SignalID id, bool last=false)
{
    switch (signaldataFI[id].m_stype)
    {
    case digitalinput:
    case digitaloutput:
        return false;
    default:
        return false;
    }
}

/**
 * @brief Switches the type of a digital input between button and switch.
 *        If only id is provided return chages to currend value.
 *
 * @param id Signal ID of the signal, digital input only
 * @param istbutton true if its a button
 * @return bool - false on error
 */
bool Allsignals::button(SignalID id, bool istbutton)
{
    return false;
}

/**
 * @brief Aswers if digital input is in switch or button mode.
 *        If additional boolean is provided sets status.
 *
 * @param id Signal ID of the signal, digital input only
 * @return bool
 */
bool Allsignals::button(SignalID id)
{
    //dev
    return true;
}

/**
 * @brief copy of write() for automation
 *
 * @param id SignalID of the Signal to write to. May be digital output.
 * @param value
 * @return bool
 */
void Allsignals::digitalwrite(SignalID id, bool value)
{
    write(id, value);
}

/**
 * @brief blink an led
 *
 * @param id signal id
 * @param time in ms
 * @param continues should the signal blink permanent
 * @return bool
 */
void Allsignals::blink(SignalID id, unsigned int time, bool continues)
{
    bool status;
    auto task_blink_on = new ExecWith2Parameters<SignalID, bool>(digitalwrite, id, true);
    auto task_blink_off = new ExecWith2Parameters<SignalID, bool>(digitalwrite, id, false);
    unsigned int double_time = time * 2;
    if (!continues)
    {
        taskManager.execute(task_blink_on, true);
        taskManager.scheduleOnce(time, task_blink_off, TIME_MILLIS, true);
    }
    else
    {
        taskManager.scheduleFixedRate(double_time, task_blink_on, TIME_MILLIS, true);
        taskManager.yieldForMicros(time * 1000);
        taskManager.scheduleFixedRate(double_time, task_blink_off, TIME_MILLIS, true);
    }
}

/**
 * @brief regular update of the class
 *
 */
void Allsignals::update()
{
    delay(10);
}