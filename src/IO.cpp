#include "IO.h"
#include "pinout.h"
#include "Arduino.h"
#include "TaskManagerIO.h"

struct Value values[maxpins];
struct Calibration cals[maxpins];

void readsensors()
{
  for (byte i = 0; i < maxpins; i++)
  {
    cals[i].factor = 1;
    cals[i].offset = 0;
    if (pins[i].type == Input)
    {
      values[i].raw = digitalRead(pins[i].pin);
      values[i].com = values[i].raw;
    }
    if (pins[i].type == AD_In)
    {
      values[i].raw = analogRead(pins[i].pin);
      if (pins[i].gain > 0)
      {
        values[i].com = ((((values[i].raw * powint(10, DIGETS) * 3) / (powint(2, 12) - 1))) / pins[i].gain) * cals[i].factor + cals[i].offset;
      }
      else if (pins[i].gain == 0)
      {
        values[i].com = ((values[i].raw * powint(10, DIGETS) * 3) / (powint(2, 12) - 1)) * cals[i].factor + cals[i].offset;
      }
      else
      {
        values[i].com = ((((values[i].raw * powint(10, DIGETS) * 3) / (powint(2, 12) - 1))) * (-1 * pins[i].gain)) * cals[i].factor + cals[i].offset;
      }
    }
  }
}

void processsensors()
{
  //Serial.println("prosess sensor");
}

void buttonspress()
{
  digitalWrite(pins[LED1].pin, !values[DB01].raw);
}

void setuphardware()
{
  switch (hardware)
  {
  case V1:
    for (byte i = 0; i < maxpins; i++)
    {
      //structe pin {name, type, pin, gain}
      pins[i] = {"", none, 0, 0};
    }
    pins[DB07] = {"DB07", Output, PC13, 0};
    pins[GPO_3] = {"GPO_3", Output, PC14, 0};
    pins[GPO_4] = {"GPO_4", Output, PC15, 0};
    pins[DB01] = {"DB01", Input, PH0, 0};
    pins[DB02] = {"DB02", Input, PH1, 0};
    pins[MP_Load_sw_U] = {"MP_Load_sw_U", AD_In, PC0, -7};
    pins[MP_Load_U] = {"MP_Load_U", AD_In, PC1, -7};
    pins[MP_Batt_U] = {"MP_Batt_U", AD_In, PC2, -7};
    pins[MP_Charge] = {"MP_Charge", AD_In, PC3, -7};
    pins[AD_Shunt] = {"AD_Shunt", AD_In, PA0, 50};
    // pins[MP_C1] = {"MP_C1", AD_In, PA1, -2};
    // pins[MP_C2] = {"MP_C2", AD_In, PA2, -2};
    // pins[MP_C3] = {"MP_C3", AD_In, PA3, -2};
    // pins[MP_C4] = {"MP_C4", AD_In, PA4, -2};
    // pins[AD_Load] = {"AD_Load_sw", AD_In, PA5, 10};
    // pins[AD_Load_sw] = {"AD_Load", AD_In, PA6, 10};
    // pins[AD_Charge] = {"AD_Charge", AD_In, PA7, 10};
    /* pins[AD_VirtualGnd] = {"AD_VirtualGnd", AD_In, PC4, 0};
    pins[DB03] = {"DB03", Input, PC5, 0};
    pins[Vrev3V] = {"Vrev3V", Ref_Out, PB0, 0};
    pins[DB04] = {"DB04", Input, PB1, 0};
    pins[DB05] = {"DB05", Output, PB2, 0};
    pins[BU_4] = {"BU_4", Output, PB10, 0};
    pins[LED5] = {"LED5", Output, PB11, 0};
    pins[LED4] = {"LED4", Output, PB12, 0};
    pins[LED3] = {"LED3", Output, PB13, 0};
    pins[LED2] = {"LED2", Output, PB14, 0};
    pins[LED1] = {"LED1", Output, PB15, 0};
    pins[Temp] = {"Temp", Input, PC6, 0};
    pins[GPO_5] = {"GPO_5", Output, PC7, 0};
    pins[GPO_6] = {"GPO_6", Output, PC8, 0};
    pins[GPI_1] = {"GPI_1", Input, PC9, 0};
    pins[GPI_2] = {"GPI_2", Input, PA8, 0};
    // pins[GPI_3] = {"GPI_3", Input, PA9, 0};
    // pins[GPI_4] = {"GPI_4", Input, PA10, 0};
    pins[USB_N] = {"USB_N", usb, PA11, 0};
    pins[USB_P] = {"USB_P", usb, PA12, 0};
    pins[SWDIO] = {"SWDIO", SW, PA13, 0};
    pins[SWCLK] = {"SWCLK", SW, PA14, 0};
    pins[DB06] = {"DB06", Output, PA15, 0};
    pins[GPO_Load_sw] = {"GPO_Load_sw", Output, PC10, 0};
    pins[GPO_1] = {"GPO_1", Output, PC11, 0};
    pins[GPO_2] = {"GPO_2", Output, PC12, 0};
    pins[DB08] = {"DB08", Output, PD2, 0};
    pins[GPO_Charge] = {"GPO_Charge", Output, PB3, 0};
    pins[GPO_Load] = {"GPO_Load ", Output, PB4, 0};
    pins[MR_On] = {"MR_On", Output, PB5, 0};
    pins[MR_Off] = {"MR_Off", Output, PB6, 0};
    pins[BU_C1] = {"BU_C1", Output, PB7, 0};
    pins[BU_C2] = {"BU_C2", Output, PB8, 0};
    pins[BU_C3] = {"BU_C3", Output, PB9, 0}; */
    break;
  case nucleo:
    for (byte i = 0; i < maxpins; i++)
    {
      //structe pin {name, type, pin, gain}
      pins[i] = {"", none, 0, 0};
    }
    pins[DB01] = {"DB01", Input, PC13, 0};
    pins[LED1] = {"LED1", Output, PA5, 0};
    pins[MP_Load_U] = {"MP_Load_U", AD_In, PC1, -7};
    break;
  default:
    Serial.println("ERROR");
    break;
  }
  for (byte i = 0; i < maxpins; i++)
  {
    if (pins[i].type != none)
    {
      switch (pins[i].type)
      {
      case Output:
        pinMode(pins[i].pin, OUTPUT);
        break;
      case Input:
      case AD_In:
        pinMode(pins[i].pin, INPUT);
        break;
      case Rese_Switch:

      case Ref_Out:
      case SW:
      case usb:
        break;
      default:
        break;
      }
    }
  }
}