#include <Arduino.h>
#include "main.h"
#include "setup.h"
#include <EEPROM.h>
#include "TaskManagerIO.h"
#include <ExecWithParameter.h>
#include "readsensor.h"
#include "processdata.h"
#include "stm32l0xx_ll_system.h"
#include "commandline.h"
#include "stm32yyxx_ll_adc.h"

const String version="###DEVELOPERVERSION###";

int Calibration::calibrate(int value)
{
    return value * factor / powint(10, DIGETS) + offset;
}

int Scale::gradient()
{
    return (highist - lowist) / (highref - lowref);
}
int Scale::offset()
{
    return lowist - gradient() * lowref;
}
int Scale::calcscale(int value)
{
    return gradient() * value + offset();
}

bool Status::status(int value)
{
    bool status = true;
    if (value > limit.highOff && (limit.type == upper || limit.type == both))
    {
        status = true;
        errorcode = ValueHigh;
    }
    else if (value < limit.lowOff && (limit.type == lower || limit.type == both))
    {
        status = true;
        errorcode = ValueLOW;
    }
    else if (value < limit.highRecover && value > limit.lowRecover && limit.type == both)
    {
        status = false;
    }
    else if (value < limit.highRecover && limit.type == upper)
    {
        status = false;
    }
    else if (value > limit.lowRecover && limit.type == lower)
    {
        status = false;
    }
    else if (limit.type == none)
    {
        status = false;
    }
    else
    {
        status = laststatus;
    }
    laststatus = status;
    return status;
}

void Limits::setnolimit()
{
    type = none;
}
void Limits::setupperlimit(int newhighOff, int newhighRecover)
{
    type = upper;
    highOff = newhighOff;
    highRecover = newhighRecover;
}
void Limits::setlowerlimit(int newlowOff, int newlowRecover)
{
    type = upper;
    lowOff = newlowOff;
    lowRecover = newlowRecover;
}
void Limits::setlimit(int newhighOff, int newhighRecover, int newlowOff, int newlowRecover)
{
    type = both;
    highOff = newhighOff;
    highRecover = newhighRecover;
    lowOff = newlowOff;
    lowRecover = newlowRecover;
}

struct StatusLight Errors[4];

void AnalogIn::setvalue(unsigned int newraw)
{
    rawvalue.raw = newraw;
    if (rawv() < rawvalue.min)
    {
        rawvalue.min = rawv();
    }
    if (rawv() > rawvalue.max)
    {
        rawvalue.max = rawv();
    }
}
/*  #define __LL_ADC_CALC_TEMPERATURE(__VREFANALOG_VOLTAGE__,                           \
                                  __TEMPSENSOR_ADC_DATA__,                          \
                                  __ADC_RESOLUTION__)                               \
    ((((((int32_t)((__LL_ADC_CONVERT_DATA_RESOLUTION((__TEMPSENSOR_ADC_DATA__),     \
                                                     (__ADC_RESOLUTION__),          \
                                                     LL_ADC_RESOLUTION_12B) *       \
                    (__VREFANALOG_VOLTAGE__)) /                                     \
                   TEMPSENSOR_CAL_VREFANALOG) -                                     \
         (int32_t)*TEMPSENSOR_CAL1_ADDR)) *                                         \
       (int32_t)(TEMPSENSOR_CAL2_TEMP - TEMPSENSOR_CAL1_TEMP)) /                    \
      (int32_t)((int32_t)*TEMPSENSOR_CAL2_ADDR - (int32_t)*TEMPSENSOR_CAL1_ADDR)) + \
     TEMPSENSOR_CAL1_TEMP)  */
unsigned int AnalogIn::rawv()
{
    //__LL_ADC_CALC_TEMPERATURE(VRef, analogRead(ATEMP), LL_ADC_RESOLUTION_12B)
    return (rawvalue.raw * powint(10, DIGETS) * __LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION_12B) / 1000) / (powint(2, ANALOGRESULUTION) - 1);
}
void AnalogValue::reset(bool min, bool max)
{
    if (min)
    {
        min = UINT_MAX;
    }
    if (max)
    {
        max = 0;
    }
};

bool DigitalValue::plain()
{
    bool pinstate;
    switch (raw)
    {
    case LOW:
        pinstate = false;
        break;
    case HIGH:
        pinstate = true;
        break;
    default:
        break;
    }
    return pinstate;
};
void DigitalValue::setvalue(uint32_t newraw)
{
    last = plain();
    raw = newraw;
}

int AnalogIn::comvalue()
{
    if (gain > 0)
    {
        return rawv() * gain;
    }
    else if (gain < 0)
    {
        return rawv() / (-1 * gain);
    }
    else
    {
        return rawv();
    }
}
int AnalogIn::scaledvalue()
{
    return scale.calcscale(comvalue());
}
int AnalogIn::calvalue()
{
    return cal.calibrate(scaledvalue());
}
String AnalogIn::printvalue(bool printname)
{
    // Construct integer
    String valueassting = String(calvalue());
    String factor = String(powint(10, DIGETS));
    String number;
    if (valueassting.length() < DIGETS)
    {
        number = "0." + factor.substring(valueassting.length() + 1) + valueassting;
    }
    else
    {
        number = String(calvalue() / powint(10, DIGETS)) + "." + valueassting.substring(valueassting.length() - DIGETS);
    }

    // Add unit
    number = String(number + unit);

    // Add Name and return
    if (printname)
    {
        return String(name + ": " + number);
    }
    else
    {
        return String(number);
    }
}

String DigitalIn::printvalue(bool printname)
{
    String value;
    if (values.plain())
    {
        value = "true";
    }
    else
    {
        value = "false";
    }

    // Add Name and return
    if (printname)
    {
        return String(name + ": " + value);
    }
    else
    {
        return String(value);
    }
}

void DigitalOut::setvalue(bool newraw)
{
    digitalWrite(pin, newraw);
}
void DigitalOut::blink(unsigned int time)
{
    digitalWrite(pin, HIGH);
    auto task = new ExecWith2Parameters<uint32_t, uint32_t>(digitalWrite, pin, LOW);
    taskManager.scheduleOnce(time, task, TIME_MILLIS, true);
}
void DigitalOut::toggel()
{
    digitalWrite(pin, !digitalRead(pin));
}

// define empty analoginputs struct
struct AnalogIn analoginputs[AnalogInputNumbersEnd];

// define empty digitalinputs struct
struct DigitalIn digitalinputs[DigitalInputNumbersEnd];

// define empty analogoutputs struct
struct AnalogOut analogoutputs [AnalogOutputNumbersEnd];

// define empty digitaloutputs struct
struct DigitalOut digitaloutputs[DigitalOutputNumbersEnd];

/* // All Digital Inputs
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
 */
/* // All Outputs
struct Output outputs[] = {
    {DB06, "DB06", LOW, OUTPUT},
    {BU_C4, "BU_C4", LOW, OUTPUT},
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
    {Vrev3V, "Vrev3V"}}; */

// Command for Commandline
String command;

void setuphardware()
{
    unsigned int cputempcal1 = (int32_t)*TEMPSENSOR_CAL1_ADDR;
    cputempcal1 = (cputempcal1 * powint(10, DIGETS) * 3) / (powint(2, ANALOGRESULUTION) - 1);
    unsigned int cputempcal2 = (int32_t)*TEMPSENSOR_CAL2_ADDR;
    cputempcal2 = (cputempcal2 * powint(10, DIGETS) * 3) / (powint(2, ANALOGRESULUTION) - 1);
    // initialise analoginputs
    analoginputs[AD_Charge] = {AD_Charge_PIN, AD_Charge_GAIN, "AD_Charge", "A", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[AD_Load] = {AD_Load_PIN, AD_Load_GAIN, "AD_Load", "A", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[AD_Load_sw] = {AD_Load_sw_PIN, AD_Load_sw_GAIN, "AD_Load_sw", "A", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[AD_Shunt] = {AD_Shunt_PIN, AD_Shunt_GAIN, "AD_Shunt", "A", SCALE(5 / 10, -200, 25 / 10, 200, DIGETS)};
    analoginputs[AD_Virtual_Gnd] = {AD_Virtual_Gnd_PIN, AD_Virtual_Gnd_GAIN, "AD_Virtual Gnd", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[CPU_TEMP] = {CPU_TEMP_PIN, CPU_TEMP_GAIN, "CPU_TEMP", "°C", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_Batt_U] = {MP_Batt_U_PIN, MP_Batt_U_GAIN, "MP_Batt_U", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_C1] = {MP_C1_PIN, MP_C1_GAIN, "MP_C1", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_C2] = {MP_C2_PIN, MP_C2_GAIN, "MP_C2", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_C3] = {MP_C3_PIN, MP_C3_GAIN, "MP_C3", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_C4] = {MP_C4_PIN, MP_C4_GAIN, "MP_C4", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_Charge] = {MP_Charge_PIN, MP_Charge_GAIN, "MP_Charge", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_Load_sw_U] = {MP_Load_sw_U_PIN, MP_Load_sw_U_GAIN, "MP_Load_sw_U", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[MP_Load_U] = {MP_Load_U_PIN, MP_Load_U_GAIN, "MP_Load_U", "V", SCALE(0, 0, 1, 1, DIGETS)};
    analoginputs[VREF_INT] = {VREF_INT_PIN, VREF_INT_GAIN, "VREF_INT", "V", SCALE(0, 0, 1, 1, DIGETS)};
    // initialise digitalinputs
    digitalinputs[Load_switched_Switch] = {Load_switched_Switch_PIN, Load_switched_Switch_INVERT, "Load_switched_Switch", true, Load_switched_Switch_TYPE};
    digitalinputs[Main_Switch] = {Main_Switch_PIN, Main_Switch_INVERT, "Main_Switch", true, Main_Switch_TYPE};
    digitalinputs[DIP1] = {DIP1_PIN, DIP1_INVERT, "DIP1", false, DIP1_TYPE};
    digitalinputs[DIP2] = {DIP2_PIN, DIP2_INVERT, "DIP2", false, DIP2_TYPE};
    digitalinputs[DIP3] = {DIP3_PIN, DIP3_INVERT, "DIP3", false, DIP3_TYPE};
    digitalinputs[Temp] = {Temp_PIN, Temp_INVERT, "Temp", false, Temp_TYPE};
    digitalinputs[DB01] = {DB01_PIN, DB01_INVERT, "DB01", false, DB01_TYPE};
    digitalinputs[DB02] = {DB02_PIN, DB02_INVERT, "DB02", false, DB02_TYPE};
    digitalinputs[DB03] = {DB03_PIN, DB03_INVERT, "DB03", false, DB03_TYPE};
    digitalinputs[DB04] = {DB04_PIN, DB04_INVERT, "DB04", false, DB04_TYPE};
    // initialise analogoutputs
    analogoutputs[Vrev3V] = {Vrev3V_PIN, Vrev3V_GAIN, "+3V Vrev", "V", SCALE(0, 0, 1, 1, DIGETS)};
    // initialise digitaloutputs
    digitaloutputs[BU_C1] = {BU_C1_PIN, BU_C1_INVERT, "BU_C1", false, BU_C1_TYPE};
    digitaloutputs[BU_C2] = {BU_C2_PIN, BU_C2_INVERT, "BU_C2", false, BU_C2_TYPE};
    digitaloutputs[BU_C3] = {BU_C3_PIN, BU_C3_INVERT, "BU_C3", false, BU_C3_TYPE};
    digitaloutputs[BU_C4] = {BU_C4_PIN, BU_C4_INVERT, "BU_C4", false, BU_C4_TYPE};
    digitaloutputs[Charge_disconnect] = {Charge_disconnect_PIN, Charge_disconnect_INVERT, "Charge_disconnect", false, Charge_disconnect_TYPE};
    digitaloutputs[Charge_Disconnect_Alarm] = {Charge_Disconnect_Alarm_PIN, Charge_Disconnect_Alarm_INVERT, "Charge_Disconnect_Alarm", false, Charge_Disconnect_Alarm_TYPE};
    digitaloutputs[GPO_Charge] = {GPO_Charge_PIN, GPO_Charge_INVERT, "GPO_Charge", false, GPO_Charge_TYPE};
    digitaloutputs[GPO_Load] = {GPO_Load_PIN, GPO_Load_INVERT, "GPO_Load ", false, GPO_Load_TYPE};
    digitaloutputs[GPO_Load_sw] = {GPO_Load_sw_PIN, GPO_Load_sw_INVERT, "GPO_Load_sw", false, GPO_Load_sw_TYPE};
    digitaloutputs[LED1] = {LED1_PIN, LED1_INVERT, "LED1", false, LED1_TYPE};
    digitaloutputs[LED2] = {LED2_PIN, LED2_INVERT, "LED2", false, LED2_TYPE};
    digitaloutputs[LED3] = {LED3_PIN, LED3_INVERT, "LED3", false, LED3_TYPE};
    digitaloutputs[LED4] = {LED4_PIN, LED4_INVERT, "LED4", false, LED4_TYPE};
    digitaloutputs[LED5] = {LED5_PIN, LED5_INVERT, "LED5", false, LED5_TYPE};
    digitaloutputs[Load_disconnect] = {Load_disconnect_PIN, Load_disconnect_INVERT, "Load_disconnect", false, Load_disconnect_TYPE};
    digitaloutputs[Load_Disconnect_Alarm] = {Load_Disconnect_Alarm_PIN, Load_Disconnect_Alarm_INVERT, "Load_Disconnect_Alarm", false, Load_Disconnect_Alarm_TYPE};
    digitaloutputs[Main_On] = {Main_On_PIN, Main_On_INVERT, "Main_On", false, Main_On_TYPE};
    digitaloutputs[MR_Off] = {MR_Off_PIN, MR_Off_INVERT, "MR_Off", false, MR_Off_TYPE};
    digitaloutputs[MR_On] = {MR_On_PIN, MR_On_INVERT, "MR_On", false, MR_On_TYPE};
    digitaloutputs[Sub_ON] = {Sub_ON_PIN, Sub_ON_INVERT, "Sub_ON", false, Sub_ON_TYPE};
    digitaloutputs[VE_Bus_BMSChargeDisconnect] = {VE_Bus_BMSChargeDisconnect_PIN, VE_Bus_BMSChargeDisconnect_INVERT, "VE_Bus_BMSChargeDisconnect", false, VE_Bus_BMSChargeDisconnect_TYPE};
    digitaloutputs[VE_Bus_BMSLoadDisconnect] = {VE_Bus_BMSLoadDisconnect_PIN, VE_Bus_BMSLoadDisconnect_INVERT, "VE_Bus_BMSLoadDisconnect", false, VE_Bus_BMSLoadDisconnect_TYPE};
    digitaloutputs[GPO_1] = {GPO_1_PIN, GPO_1_INVERT, "GPO_1", false, GPO_1_TYPE};
    digitaloutputs[GPO_2] = {GPO_2_PIN, GPO_2_INVERT, "GPO_2", false, GPO_2_TYPE};
    digitaloutputs[GPO_3] = {GPO_3_PIN, GPO_3_INVERT, "GPO_3", false, GPO_3_TYPE};
    digitaloutputs[GPO_4] = {GPO_4_PIN, GPO_4_INVERT, "GPO_4", false, GPO_4_TYPE};
    digitaloutputs[DB05] = {DB05_PIN, DB05_INVERT, "DB05", false, DB05_TYPE};
    digitaloutputs[DB06] = {DB06_PIN, DB06_INVERT, "DB06", false, DB06_TYPE};
    digitaloutputs[DB07] = {DB07_PIN, DB07_INVERT, "DB07", false, DB07_TYPE};
    digitaloutputs[DB08] = {DB08_PIN, DB08_INVERT, "DB08", false, DB08_TYPE};
// Initialize Serial port
#if defined(IROCK_V1)
    Serial.begin(9600);
#elif defined(IROCK_V1_1)
    Serial.begin(115200);
#else
    Serial.begin(9600);
#endif // IROCK_V1
    Serial.setTimeout(5000);
    delay(2000);
    Serial.print("Welcome to iRock version ");
    Serial.println(version);
    taskManager.execute(setupcommandline);

    // Initialise IO
    LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
    for (byte i = 0; i < DigitalOutputNumbersEnd; i++)
    {

        pinMode(digitaloutputs[i].pin, digitaloutputs[i].type);
        digitaloutputs[i].setvalue(digitaloutputs[i].reset);
    }
    digitaloutputs[LED1].blink(1000);
    analogReadResolution(ANALOGRESULUTION);
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        pinMode(analoginputs[i].pin, INPUT_ANALOG);
    }
    digitaloutputs[LED2].blink(1000);
    for (byte i = 0; i < DigitalInputNumbersEnd; i++)
    {
        pinMode(digitalinputs[i].pin, digitalinputs[i].type);
    }
    digitaloutputs[LED3].blink(1000);
    for (byte i = 0; i < DigitalOutputNumbersEnd; i++)
    {
        switch (i)
        {
        case Vrev3V:
            switch (digitaloutputs[Vrev3V].pin)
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
            break;
        default:
            break;
        }
    }

    // Read Calibration from EPROM
    int eeAddress = 0;
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        analoginputs[i].cal.eeAddress = eeAddress;
        analoginputs[i].cal.offset = 0;
        EEPROM.put(eeAddress, analoginputs[i].cal.offset);
        eeAddress = eeAddress + sizeof(analoginputs[i].cal.offset);
        analoginputs[i].cal.factor = 1 * powint(10, DIGETS);
        EEPROM.put(eeAddress, analoginputs[i].cal.factor);
        eeAddress = eeAddress + sizeof(analoginputs[i].cal.factor);
    }
    eeAddress = 0;
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        analoginputs[i].cal.eeAddress = eeAddress;
        EEPROM.get(eeAddress, analoginputs[i].cal.offset);
        eeAddress = eeAddress + sizeof(analoginputs[i].cal.offset);
        EEPROM.get(eeAddress, analoginputs[i].cal.factor);
        eeAddress = eeAddress + sizeof(analoginputs[i].cal.factor);
    }
    digitaloutputs[LED4].blink(1000);
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        analoginputs[i].chargedisconnect.limit.setnolimit();
        analoginputs[i].loaddisconnect.limit.setnolimit();
        analoginputs[i].loadswdisconnect.limit.setnolimit();
        analoginputs[i].finalshutoff.limit.setnolimit();
    }
    analoginputs[MP_Charge].chargedisconnect.limit.setlowerlimit(11 * powint(10, DIGETS), analoginputs[MP_Batt_U].calvalue());
    analoginputs[AD_Shunt].finalshutoff.limit.setlimit(200 * powint(10, DIGETS), 160 * powint(10, DIGETS), -200 * powint(10, DIGETS), -160 * powint(10, DIGETS));
    analoginputs[AD_Shunt].chargedisconnect.limit.setupperlimit(200 * powint(10, DIGETS), 160 * powint(10, DIGETS));
    analoginputs[AD_Shunt].loaddisconnect.limit.setlowerlimit(-200 * powint(10, DIGETS), -160 * powint(10, DIGETS));
    analoginputs[AD_Shunt].loadswdisconnect.limit.setlowerlimit(-180 * powint(10, DIGETS), -160 * powint(10, DIGETS));
    byte batteryMPs[4] = {MP_C1, MP_C2, MP_C3, MP_C4};
    for (byte i = 0; i < 4; i++)
    {
        analoginputs[batteryMPs[i]].finalshutoff.limit.setlimit(4 * powint(10, DIGETS), 42 / 10 * powint(10, DIGETS), 26 / 10 * powint(10, DIGETS), 24 / 10 * powint(10, DIGETS));
        analoginputs[batteryMPs[i]].chargedisconnect.limit.setupperlimit(39 / 10 * powint(10, DIGETS), 35 / 10 * powint(10, DIGETS));
        analoginputs[batteryMPs[i]].loaddisconnect.limit.setlowerlimit(28 / 10 * powint(10, DIGETS), 32 / 10 * powint(10, DIGETS));
        analoginputs[batteryMPs[i]].loadswdisconnect.limit.setlowerlimit(29 / 10 * powint(10, DIGETS), 33 / 10 * powint(10, DIGETS));
    }
    analoginputs[AD_Load_sw].loaddisconnect.limit.setlowerlimit(-200 * powint(10, DIGETS), -160 * powint(10, DIGETS));
    analoginputs[AD_Load].loaddisconnect.limit.setlowerlimit(-50 * powint(10, DIGETS), -40 * powint(10, DIGETS));
    analoginputs[AD_Load].loaddisconnect.limit.setupperlimit(200 * powint(10, DIGETS), 160 * powint(10, DIGETS));

    // Start Run
    unsigned int delay = 1000;
    taskManager.scheduleOnce(delay, readsensors, TIME_MILLIS);
    taskManager.scheduleOnce(delay * 2, processdata, TIME_MILLIS);
}

void serialEvent()
{
    taskManager.execute(setupcommandline);
}
