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
//struct AnalogOut analogoutputs [AnalogOutputNumbers::end];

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
    analoginputs[AD_Shunt] = {AD_Shunt_PIN, AD_Shunt_GAIN, "AD_Shunt", "A", SCALE(5 / 10 * powint(10, DIGETS), -200 * powint(10, DIGETS), 25 / 10 * powint(10, DIGETS), 200 * powint(10, DIGETS))};
    analoginputs[MP_C1] = {MP_C1_PIN, MP_C1_GAIN, "MP_C1", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_C2] = {MP_C2_PIN, MP_C2_GAIN, "MP_C2", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_C3] = {MP_C3_PIN, MP_C3_GAIN, "MP_C3", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_C4] = {MP_C4_PIN, MP_C4_GAIN, "MP_C4", "V", SCALE(0, 0, 1, 1)};
    analoginputs[AD_Load_sw] = {AD_Load_sw_PIN, AD_Load_sw_GAIN, "AD_Load_sw", "A", SCALE(0, 0, 1, 1)};
    analoginputs[AD_Load] = {AD_Load_PIN, AD_Load_GAIN, "AD_Load", "A", SCALE(0, 0, 1, 1)};
    analoginputs[AD_Charge] = {AD_Charge_PIN, AD_Charge_GAIN, "AD_Charge", "A", SCALE(0, 0, 1, 1)};
    analoginputs[MP_Load_sw_U] = {MP_Load_sw_U_PIN, MP_Load_sw_U_GAIN, "MP_Load_sw_U", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_Load_U] = {MP_Load_U_PIN, MP_Load_U_GAIN, "MP_Load_U", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_Batt_U] = {MP_Batt_U_PIN, MP_Batt_U_GAIN, "MP_Batt_U", "V", SCALE(0, 0, 1, 1)};
    analoginputs[MP_Charge] = {MP_Charge_PIN, MP_Charge_GAIN, "MP_Charge", "V", SCALE(0, 0, 1, 1)};
    analoginputs[AD_Virtual_Gnd] = {AD_Virtual_Gnd_PIN, AD_Virtual_Gnd_GAIN, "AD_Virtual_Gnd", "A", SCALE(0, 0, 1, 1)};
    // analoginputs[CPU_TEMP] = {ATEMP, 1, "CPU_TEMP", "°C", SCALE(TEMPSENSOR_CAL1_TEMP*powint(10,DIGETS),cputempcal1, TEMPSENSOR_CAL2_TEMP*powint(10,DIGETS), cputempcal2)};
    analoginputs[VREF_INT] = {AVREF, 1, "VREF_INT", "V", SCALE(0, 0, 1, 1)};
    // initialise digitalinputs
    digitalinputs[GPI_4] = {GPI_4_PIN, "GPI_4", false, INPUT};
    digitalinputs[GPI_2] = {GPI_2_PIN, "GPI_2", true, INPUT_PULLUP};
    digitalinputs[GPI_3] = {GPI_3_PIN, "GPI_3", false, INPUT};
    digitalinputs[DB04] = {DB04_PIN, "DB04", false, INPUT};
    digitalinputs[DB03] = {DB03_PIN, "DB03", false, INPUT};
    digitalinputs[Temp] = {Temp_PIN, "Temp", false, INPUT_PULLDOWN};
    digitalinputs[GPI_1] = {GPI_1_PIN, "GPI_1", true, INPUT_PULLUP};
    digitalinputs[DB01] = {DB01_PIN, "DB01", false, INPUT};
    digitalinputs[DB02] = {DB02_PIN, "DB02", false, INPUT};
    // initialise digitaloutputs
    digitaloutputs[DB06] = {DB06_PIN, "DB06", LOW, OUTPUT};
    digitaloutputs[BU_4] = {BU_4_PIN, "BU_4", LOW, OUTPUT};
    digitaloutputs[LED5] = {LED5_PIN, "LED5", LOW, OUTPUT};
    digitaloutputs[LED4] = {LED4_PIN, "LED4", LOW, OUTPUT};
    digitaloutputs[LED3] = {LED3_PIN, "LED3", LOW, OUTPUT};
    digitaloutputs[LED2] = {LED2_PIN, "LED2", LOW, OUTPUT};
    digitaloutputs[LED1] = {LED1_PIN, "LED1", HIGH, OUTPUT};
    digitaloutputs[DB05] = {DB05_PIN, "DB05", LOW, OUTPUT};
    digitaloutputs[GPO_Charge] = {GPO_Charge_PIN, "GPO_Charge", LOW, OUTPUT};
    digitaloutputs[GPO_Load] = {GPO_Load_PIN, "GPO_Load ", LOW, OUTPUT};
    digitaloutputs[MR_On] = {MR_On_PIN, "MR_On", LOW, OUTPUT};
    digitaloutputs[MR_Off] = {MR_Off_PIN, "MR_Off", LOW, OUTPUT};
    digitaloutputs[BU_C1] = {BU_C1_PIN, "BU_C1", LOW, OUTPUT};
    digitaloutputs[BU_C2] = {BU_C2_PIN, "BU_C2", LOW, OUTPUT};
    digitaloutputs[BU_C3] = {BU_C3_PIN, "BU_C3", LOW, OUTPUT};
    digitaloutputs[GPO_Load_sw] = {GPO_Load_sw_PIN, "GPO_Load_sw", LOW, OUTPUT};
    digitaloutputs[GPO_1] = {GPO_1_PIN, "GPO_1", LOW, OUTPUT};
    digitaloutputs[GPO_2] = {GPO_2_PIN, "GPO_2", LOW, OUTPUT};
    digitaloutputs[DB07] = {DB07_PIN, "DB07", LOW, OUTPUT};
    digitaloutputs[GPO_3] = {GPO_3_PIN, "GPO_3", LOW, OUTPUT};
    digitaloutputs[GPO_4] = {GPO_4_PIN, "GPO_4", LOW, OUTPUT};
    digitaloutputs[GPO_5] = {GPO_5_PIN, "GPO_5", LOW, OUTPUT};
    digitaloutputs[GPO_6] = {GPO_6_PIN, "GPO_6", LOW, OUTPUT};
    digitaloutputs[DB08] = {DB08_PIN, "DB08", LOW, OUTPUT};
    digitaloutputs[Vrev3V] = {Vrev3V_PIN, "Vrev3V"};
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
    pinMode(digitaloutputs[LED1].pin, digitaloutputs[LED1].type);
    digitaloutputs[LED1].blink(1000);
    Serial.println("Welcome to iRock!");
    taskManager.execute(setupcommandline);

    // Initialise IO
    LL_SYSCFG_VREFINT_EnableADC();
    analogReference(AR_DEFAULT);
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
            pinMode(digitaloutputs[i].pin, digitaloutputs[i].type);
            digitaloutputs[i].setvalue(digitaloutputs[i].reset);
            break;
        }
    }
    digitaloutputs[LED2].blink(1000);
    analogReadResolution(ANALOGRESULUTION);
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        pinMode(analoginputs[i].pin, INPUT_ANALOG);
    }
    digitaloutputs[LED3].blink(1000);
    for (byte i = 0; i < DigitalInputNumbersEnd; i++)
    {
        pinMode(digitalinputs[i].pin, digitalinputs[i].type);
    }
    digitaloutputs[LED4].blink(1000);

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
    digitaloutputs[LED5].blink(1000);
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
    Serial.println(analoginputs[CPU_TEMP].scale.lowref);
}

void serialEvent()
{
    taskManager.execute(setupcommandline);
}