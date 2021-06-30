#include <Arduino.h>
#include "main.h"
#include "setup.h"
#include <EEPROM.h>
#include "TaskManagerIO.h"
#include <climits>
#include "readsensor.h"
#include "processdata.h"
#include "stm32l0xx_ll_system.h"
#include "commandline.h"

// All Analog Inputs
struct Analogin analoginputs[] = {
    {AD_Shunt, AD_Shunt_GAIN, "AD_Shunt", "A", AD_Shunt_SCALE},
    {MP_C1, MP_C1_GAIN, "MP_C1", "V"},
    {MP_C2, MP_C2_GAIN, "MP_C2", "V"},
    {MP_C3, MP_C3_GAIN, "MP_C3", "V"},
    {MP_C4, MP_C4_GAIN, "MP_C4", "V"},
    {AD_Load_sw, AD_Load_sw_GAIN, "AD_Load_sw", "A"},
    {AD_Load, AD_Load_GAIN, "AD_Load", "A"},
    {AD_Charge, AD_Charge_GAIN, "AD_Charge", "A"},
    {MP_Load_sw_U, MP_Load_sw_U_GAIN, "MP_Load_sw_U", "V"},
    {MP_Load_U, MP_Load_U_GAIN, "MP_Load_U", "V"},
    {MP_Batt_U, MP_Batt_U_GAIN, "MP_Batt_U", "V"},
    {MP_Charge, MP_Charge_GAIN, "MP_Charge", "V"},
    {AD_Virtual_Gnd, AD_Virtual_Gnd_GAIN, "AD_Virtual_Gnd", "V"},
    {ATEMP, ATEMP_GAIN, "Temp_CPU", "°C"}};

// All Digital Inputs
struct Digitalin digitalinputs[] = {
    {GPI_4, "GPI_4", false, INPUT},
    {GPI_2, "GPI_2", true, INPUT_PULLUP},
    {GPI_3, "GPI_3", false, INPUT},
    {DB04, "DB04", false, INPUT},
    {DB03, "DB03", false, INPUT},
    {Temp, "Temp", false, INPUT_PULLDOWN},
    {GPI_1, "GPI_1", true, INPUT_PULLUP},
    {DB01, "DB01", false, INPUT},
    {DB02, "DB02", false, INPUT}};

// All Outputs
struct Output outputs[] = {
    {DB06, "DB06", LOW, OUTPUT},
    {BU_4, "BU_4", LOW, OUTPUT},
    {LED5, "LED5", LOW, OUTPUT},
    {LED4, "LED4", LOW, OUTPUT},
    {LED3, "LED3", LOW, OUTPUT},
    {LED2, "LED2", LOW, OUTPUT},
    {LED1, "LED1", LOW, OUTPUT},
    {DB05, "DB05", LOW, OUTPUT},
    {GPO_Charge, "GPO_Charge", LOW, OUTPUT},
    {GPO_Load, "GPO_Load ", LOW, OUTPUT},
    {MR_On, "MR_On", LOW, OUTPUT},
    {MR_Off, "MR_Off", LOW, OUTPUT},
    {BU_C1, "BU_C1", LOW, OUTPUT},
    {BU_C2, "BU_C2", LOW, OUTPUT},
    {BU_C3, "BU_C3", LOW, OUTPUT},
    {GPO_Load_sw, "GPO_Load_sw", LOW, OUTPUT},
    {GPO_1, "GPO_1", LOW, OUTPUT},
    {GPO_2, "GPO_2", LOW, OUTPUT},
    {DB07, "DB07", LOW, OUTPUT},
    {GPO_3, "GPO_3", LOW, OUTPUT},
    {GPO_4, "GPO_4", LOW, OUTPUT},
    {GPO_5, "GPO_5", LOW, OUTPUT},
    {GPO_6, "GPO_6", LOW, OUTPUT},
    {DB08, "DB08", LOW, OUTPUT},
    {Vrev3V, "Vrev3V"}};

// Number of Analog Inputs
const byte numberofanaloginputs = sizeof(analoginputs) / sizeof(analoginputs[0]);

// Number of Digital Inputs
const byte numberofdigitalinputs = sizeof(digitalinputs) / sizeof(digitalinputs[0]);

// Number of All Inputs
const byte numberofinputs = numberofanaloginputs + numberofdigitalinputs;

// Number of Outputs
const byte numberofoutputs = sizeof(outputs) / sizeof(outputs[0]);

// Struct for Analog Values
struct AnalogValue analogvalues[numberofanaloginputs];

// Struct for Calibations
struct Calibration cals[numberofanaloginputs];

// Array for digital Values
struct DigitalValue digitalvalues[numberofdigitalinputs];

// Detailed Error Struct
struct Error finalshutoff;
struct Error chargedisconnect;
struct Error loaddisconnect;
struct Error loadswdisconnect;

// Systhem Error
byte error = none;

// Systhem Status
byte status = Bootup;

// Command for Commandline
String command;

void setuphardware()
{
    // Initialize Serial port
    Serial.begin(115200);
    Serial.setTimeout(5000);
    delay(2000);
    digitalWrite(LED1, HIGH);
    Serial.println("Welcome to iRock!");
    taskManager.execute(setupcommandline);

    // Initialise IO
    LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
    for (byte i = 0; i < numberofoutputs; i++)
    {
        if (outputs[i].pin != Vrev3V)
        {
            pinMode(outputs[i].pin, outputs[i].type);
            digitalWrite(outputs[i].pin, outputs[i].reset);
        }
        else
        {

            switch (outputs[i].pin)
            {
            case PB0:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB0);
                break;
            case PB1:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_PB1);
                break;
            default:
                HAL_SYSCFG_VREFINT_OutputSelect(SYSCFG_VREFINT_OUT_NONE);
                break;
            }
        }
    }
    digitalWrite(LED2, HIGH);
    analogReadResolution(ANALOGRESULUTION);
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        pinMode(analoginputs[i].pin, INPUT_ANALOG);
    }
    digitalWrite(LED3, HIGH);
    for (byte i = 0; i < numberofdigitalinputs; i++)
    {
        pinMode(digitalinputs[i].pin, digitalinputs[i].type);
    }
    digitalWrite(LED4, HIGH);

    // Read Calibration from EPROM
    calsinit();
    EEPROM.get(0, cals);
    digitalWrite(LED5, HIGH);

    // Turn off LEDS after given amout of time
    taskManager.scheduleOnce(
        1, []
        {
            digitalWrite(LED1, LOW);
            digitalWrite(LED2, LOW);
            digitalWrite(LED3, LOW);
            digitalWrite(LED4, LOW);
            digitalWrite(LED5, LOW);
        },
        TIME_SECONDS);

    // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay, readsensors, TIME_MILLIS);
    taskManager.scheduleOnce(delay * 2, processdata, TIME_MILLIS);
}

// Initialise calibrations
void calsinit()
{
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        cals[i].factor = 1;
        cals[i].offset = 0;
    }
    EEPROM.put(0, cals);
}

// Reset MinMax
void resetminmax()
{
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        analogvalues[i].min = UINT_MAX;
        analogvalues[i].max = 0;
    }
}

// Function used to produce the floats
int powint(int base, int exponent)
{
    int val = base;
    for (byte i = 0; i <= exponent; i++)
    {
        if (i == 0)
            val = 1;
        else
            val = val * base;
    }
    return val;
}

// tests on error
bool range(byte i, struct Limits limits, bool ist, byte type)
{
    if (analogvalues[i].com(i) > limits.highOff && (type == upper || type == both))
    {
        return true;
    }
    else if (analogvalues[i].com(i) < limits.lowOff && (type == lower || type == both))
    {
        return true;
    }
    else if (analogvalues[i].com(i) < limits.highRecover && analogvalues[i].com(i) > limits.lowRecover && type == both)
    {
        return false;
    }
    else if (analogvalues[i].com(i) < limits.highRecover && type == upper)
    {
        return false;
    }
    else if (analogvalues[i].com(i) > limits.lowRecover && type == lower)
    {
        return false;
    }
    else
    {
        return ist;
    }
}

void serialEvent()
{
    taskManager.execute(setupcommandline);
}