#pragma once
#include <Arduino.h>
#include "setup.h"
#include "general.h"

// signal name as string
#if AD_Charge_EXISTS == true
extern const char AD_ChargeName[];
#else
#pragma message("Signal AD_Charge is not defined for this borard, but marked as nesssesarry")
#endif
#if AD_Load_EXISTS == true
extern const char AD_LoadName[];
#else
#pragma message("Signal AD_Load is not defined for this borard, but marked as nesssesarry")
#endif
#if AD_Load_sw_EXISTS == true
extern const char AD_Load_swName[];
#else
#pragma message("Signal AD_Load_sw is not defined for this borard, but marked as nesssesarry")
#endif
#if AD_Shunt_EXISTS == true
extern const char AD_ShuntName[];
#else
#pragma message("Signal AD_Shunt is not defined for this borard, but marked as nesssesarry")
#endif
#if AD_Virtual_Gnd_EXISTS == true
extern const char AD_Virtual_GndName[];
#else
#pragma message("Signal AD_Virtual_Gnd is not defined for this borard, but marked as nesssesarry")
#endif
#if CPU_TEMP_EXISTS == true
extern const char CPU_TEMPName[];
#else
#pragma message("Signal CPU_TEMP is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_Batt_U_EXISTS == true
extern const char MP_Batt_UName[];
#else
#pragma message("Signal MP_Batt_U is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_C1_EXISTS == true
extern const char MP_C1Name[];
#else
#pragma message("Signal MP_C1 is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_C2_EXISTS == true
extern const char MP_C2Name[];
#else
#pragma message("Signal MP_C2 is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_C3_EXISTS == true
extern const char MP_C3Name[];
#else
#pragma message("Signal MP_C3 is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_C4_EXISTS == true
extern const char MP_C4Name[];
#else
#pragma message("Signal MP_C4 is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_Charge_EXISTS == true
extern const char MP_ChargeName[];
#else
#pragma message("Signal MP_Charge is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_Load_sw_U_EXISTS == true
extern const char MP_Load_sw_UName[];
#else
#pragma message("Signal MP_Load_sw_U is not defined for this borard, but marked as nesssesarry")
#endif
#if MP_Load_U_EXISTS == true
extern const char MP_Load_UName[];
#else
#pragma message("Signal MP_Load_U is not defined for this borard, but marked as nesssesarry")
#endif
#if VREF_INT_EXISTS == true
extern const char VREF_INTName[];
#else
#pragma message("Signal VREF_INT is not defined for this borard, but marked as nesssesarry")
#endif

#if Load_switched_Switch_EXISTS == true
extern const char Load_switched_SwitchName[];
#else
#pragma message("Signal Load_switched_Switch is not defined for this borard, but marked as nesssesarry")
#endif
#if Main_Switch_EXISTS == true
extern const char Main_SwitchName[];
#else
#pragma message("Signal Main_Switch is not defined for this borard, but marked as nesssesarry")
#endif
#if DIP1_EXISTS == true
extern const char DIP1Name[];
#else
#pragma message("Signal DIP1 is not defined for this borard, but marked as nesssesarry")
#endif
#if DIP2_EXISTS == true
extern const char DIP2Name[];
#else
#pragma message("Signal DIP2 is not defined for this borard, but marked as nesssesarry")
#endif
#if DIP3_EXISTS == true
extern const char DIP3Name[];
#else
#pragma message("Signal DIP3 is not defined for this borard, but marked as nesssesarry")
#endif
#if Temp_EXISTS == true
extern const char TempName[];
#else
#pragma message("Signal Temp is not defined for this borard, but marked as nesssesarry")
#endif
#if DB01_EXISTS == true
extern const char DB01Name[];
#else
#pragma message("Signal DB01 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB02_EXISTS == true
extern const char DB02Name[];
#else
#pragma message("Signal DB02 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB03_EXISTS == true
extern const char DB03Name[];
#else
#pragma message("Signal DB03 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB04_EXISTS == true
extern const char DB04Name[];
#else
#pragma message("Signal DB04 is not defined for this borard, but marked as nesssesarry")
#endif

#if BU_C1_EXISTS == true
extern const char BU_C1Name[];
#else
#pragma message("Signal BU_C1 is not defined for this borard, but marked as nesssesarry")
#endif
#if BU_C2_EXISTS == true
extern const char BU_C2Name[];
#else
#pragma message("Signal BU_C2 is not defined for this borard, but marked as nesssesarry")
#endif
#if BU_C3_EXISTS == true
extern const char BU_C3Name[];
#else
#pragma message("Signal BU_C3 is not defined for this borard, but marked as nesssesarry")
#endif
#if BU_C4_EXISTS == true
extern const char BU_C4Name[];
#else
#pragma message("Signal BU_C4 is not defined for this borard, but marked as nesssesarry")
#endif
#if Charge_disconnect_EXISTS == true
extern const char Charge_disconnectName[];
#else
#pragma message("Signal Charge_disconnect is not defined for this borard, but marked as nesssesarry")
#endif
#if Charge_Disconnect_Alarm_EXISTS == true
extern const char Charge_Disconnect_AlarmName[];
#else
#pragma message("Signal Charge_Disconnect_Alarm is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_Charge_EXISTS == true
extern const char GPO_ChargeName[];
#else
#pragma message("Signal GPO_Charge is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_Load_EXISTS == true
extern const char GPO_LoadName[];
#else
#pragma message("Signal GPO_Load is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_Load_sw_EXISTS == true
extern const char GPO_Load_swName[];
#else
#pragma message("Signal GPO_Load_sw is not defined for this borard, but marked as nesssesarry")
#endif
#if LED1_EXISTS == true
extern const char LED1Name[];
#else
#pragma message("Signal LED1 is not defined for this borard, but marked as nesssesarry")
#endif
#if LED2_EXISTS == true
extern const char LED2Name[];
#else
#pragma message("Signal LED2 is not defined for this borard, but marked as nesssesarry")
#endif
#if LED3_EXISTS == true
extern const char LED3Name[];
#else
#pragma message("Signal LED3 is not defined for this borard, but marked as nesssesarry")
#endif
#if LED4_EXISTS == true
extern const char LED4Name[];
#else
#pragma message("Signal LED4 is not defined for this borard, but marked as nesssesarry")
#endif
#if LED5_EXISTS == true
extern const char LED5Name[];
#else
#pragma message("Signal LED5 is not defined for this borard, but marked as nesssesarry")
#endif
#if Load_disconnect_EXISTS == true
extern const char Load_disconnectName[];
#else
#pragma message("Signal Load_disconnect is not defined for this borard, but marked as nesssesarry")
#endif
#if Load_Disconnect_Alarm_EXISTS == true
extern const char Load_Disconnect_AlarmName[];
#else
#pragma message("Signal Load_Disconnect_Alarm is not defined for this borard, but marked as nesssesarry")
#endif
#if Main_On_EXISTS == true
extern const char Main_OnName[];
#else
#pragma message("Signal Main_On is not defined for this borard, but marked as nesssesarry")
#endif
#if MR_Off_EXISTS == true
extern const char MR_OffName[];
#else
#pragma message("Signal MR_Off is not defined for this borard, but marked as nesssesarry")
#endif
#if MR_On_EXISTS == true
extern const char MR_OnName[];
#else
#pragma message("Signal MR_On is not defined for this borard, but marked as nesssesarry")
#endif
#if Sub_ON_EXISTS == true
extern const char Sub_ONName[];
#else
#pragma message("Signal Sub_ON is not defined for this borard, but marked as nesssesarry")
#endif
#if VE_Bus_BMSChargeDisconnect_EXISTS == true
extern const char VE_Bus_BMSChargeDisconnectName[];
#else
#pragma message("Signal VE_Bus_BMSChargeDisconnect is not defined for this borard, but marked as nesssesarry")
#endif
#if VE_Bus_BMSLoadDisconnect_EXISTS == true
extern const char VE_Bus_BMSLoadDisconnectName[];
#else
#pragma message("Signal VE_Bus_BMSLoadDisconnect is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_1_EXISTS == true
extern const char GPO_1Name[];
#else
#pragma message("Signal GPO_1 is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_2_EXISTS == true
extern const char GPO_2Name[];
#else
#pragma message("Signal GPO_2 is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_3_EXISTS == true
extern const char GPO_3Name[];
#else
#pragma message("Signal GPO_3 is not defined for this borard, but marked as nesssesarry")
#endif
#if GPO_4_EXISTS == true
extern const char GPO_4Name[];
#else
#pragma message("Signal GPO_4 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB05_EXISTS == true
extern const char DB05Name[];
#else
#pragma message("Signal DB05 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB06_EXISTS == true
extern const char DB06Name[];
#else
#pragma message("Signal DB06 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB07_EXISTS == true
extern const char DB07Name[];
#else
#pragma message("Signal DB07 is not defined for this borard, but marked as nesssesarry")
#endif
#if DB08_EXISTS == true
extern const char DB08Name[];
#else
#pragma message("Signal DB08 is not defined for this borard, but marked as nesssesarry")
#endif

#if Vrev3V_EXISTS == true
extern const char Vrev3VName[];
#else
#pragma message("Signal Vrev3V is not defined for this borard, but marked as nesssesarry")
#endif
#if _EXISTS == true
extern const char Name[];
#else
#pragma message("Signal  is not defined for this borard, but marked as nesssesarry")
#endif

enum IOType : byte
{
    analoginput,
    digitalinput,
    digitaloutput,
    analogoutput
};

class IO
{
private:
    byte m_pin;                        // the pin the input or output is conectet to
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const char *m_name;                // the name of the input
    const char m_unit[4];              // the unit of the input e.g. V or °C
    struct Scale m_scale;              // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    struct Calibration *m_cal;          // values to calibrate the input after build via comandline
    struct Value m_rawvalue;           // contains the messured rawvalue
    struct Status *m_finalshutoff;      // struct taht contains the limits and the status for the final shutoff
    struct Status *m_chargedisconnect;  // struct taht contains the limits and the status to disconnect the charger
    struct Status *m_loaddisconnect;    // struct taht contains the limits and the status to disconnect all loads
    struct Status *m_loadswdisconnect;  // struct taht contains the limits and the status to disconnect the switched loads
    const byte m_iotype;               // the type of input/output
    const bool m_invert;               // is the value invertetd?
    bool m_button;                     // is this a button?
    byte m_physicaltype;               // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    const bool m_resetvaluedi;         // the value of the output after reset
    const unsigned int m_resetvaluean; // the value of the output after reset
public:
    IO(const IOType iotype,                               //
       const char *name,                                  //
       byte physicaltype,                                 //
       const char unit[4],                                //
       const int gain,                                    //
       struct Scale scale = SCALE(0, 0, 1, 1, DIGETS, 0), //
       const unsigned int resetvaluean = NULL);           // setup function
    IO(const IOType iotype,                               //
       const char *name,                                  //
       byte physicaltype,                                 //
       bool button,                                       //
       const bool resetvaluedi = NULL);                   // setup function
    ~IO();                                                //
    void setvalue(unsigned int newraw);                   // sets value
    void getvalue(unsigned int newraw);                   // sets value
    unsigned int rawv();                                  // raw voltage on input
    int comvalue();                                       // takes rawvalue to calculate compensatet raw value
    int scaledvalue();                                    // takes compensated rawvalue and applys scale
    int calvalue();                                       // takes scaled value to calcutate calibratet value
    String printvalue(bool printname = true);             // gives back value as String with or wthout name.
    void blink(unsigned int time);                        // methode to turn on output for given amount of time
    void toggel();                                        // methode to change walue of output
};