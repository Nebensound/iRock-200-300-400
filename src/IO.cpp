#include "IO.h"
#include "pinout.h"
#include "Arduino.h"
#include "TaskManagerIO.h"

void readsensors()
{
  for (int i = 0; i < maxpins; i++)
  {
    if (pins[i].type == Input)
    {
      pins[i].rawvalue = digitalRead(pins[i].pin);
    }
    if (pins[i].type == AD_In)
    {
      pins[i].rawvalue = analogRead(pins[i].pin);
      if (pins[i].gain > 0)
      {
        pins[i].value = ((pins[i].rawvalue * 1000) / 4095) * pins[i].gain;
      }
      else if (pins[i].gain == 0)
      {
        pins[i].value = (pins[i].rawvalue * 1000) / 4095;
      }
      else
      {
        pins[i].value = ((pins[i].rawvalue * 1000) / 4095) / (0-pins[i].gain);
      }
      Serial.println(pins[i].value);
    }
  }
}

void processsensors()
{
  //Serial.println("prosess sensor");
}

void buttonspress()
{
  digitalWrite(pins[LED1].pin, !pins[DB01].rawvalue);
}

void setuphardware()
{
  for (int i = 0; i < maxpins; i++)
  {
    pins[i] = {none, 0, 0, 0, 0};
  }
  switch (hardware)
  {
  case Hardware1_0_0:
    pins[DB01] = {Output, PC13, 0};
    pins[GPO_3] = {Output, PC14, 0};
    pins[GPO_4] = {Output, PC15, 0};
    pins[DB01] = {Input, PH0, 0};
    pins[DB02] = {Input, PH1, 0};
    pins[MP_Load_sw_U] = {AD_In, PC0, -7};
    pins[MP_Load_U] = {AD_In, PC1, -7};
    pins[MP_Batt_U] = {AD_In, PC2, -7};
    pins[MP_Charge] = {AD_In, PC3, -7};
    pins[AD_Shunt] = {AD_In, PA0, 50};
    pins[MP_C1] = {AD_In, PA1, -2};
    pins[MP_C2] = {AD_In, PA2, -2};
    pins[MP_C3] = {AD_In, PA3, -2};
    pins[MP_C4] = {AD_In, PA4, -2};
    pins[AD_Load] = {AD_In, PA5, 10};
    pins[AD_Load_sw] = {AD_In, PA6, 10};
    pins[AD_Charge] = {AD_In, PA7, 10};
    pins[AD_VirtualGnd] = {AD_In, PC4, 0};
    pins[DB03] = {Input, PC5, 0};
    pins[Vrev3V] = {Ref_Out, PB0, 0};
    pins[DB04] = {Input, PB1, 0};
    pins[DB05] = {Output, PB2, 0};
    pins[BU_4] = {Output, PB10, 0};
    pins[LED5] = {Output, PB11, 0};
    pins[LED4] = {Output, PB12, 0};
    pins[LED3] = {Output, PB13, 0};
    pins[LED2] = {Output, PB14, 0};
    pins[LED1] = {Output, PB15, 0};
    pins[Temp] = {Input, PC6, 0};
    pins[GPO_5] = {Output, PC7, 0};
    pins[GPO_6] = {Output, PC8, 0};
    pins[GPI_1] = {Input, PC9, 0};
    pins[GPI_2] = {Input, PA8, 0};
    pins[GPI_3] = {Input, PA9, 0};
    pins[GPI_4] = {Input, PA10, 0};
    pins[USB_N] = {usb, PA11, 0};
    pins[USB_P] = {usb, PA12, 0};
    pins[SWDIO] = {SW, PA13, 0};
    pins[SWCLK] = {SW, PA14, 0};
    pins[DB06] = {Output, PA15, 0};
    pins[GPO_Load_sw] = {Output, PC10, 0};
    pins[GPO_1] = {Output, PC11, 0};
    pins[GPO_2] = {Output, PC12, 0};
    pins[DB08] = {Output, PD2, 0};
    pins[GPO_Charge] = {Output, PB3, 0};
    pins[GPO_Load] = {Output, PB4, 0};
    pins[MR_On] = {Output, PB5, 0};
    pins[MR_Off] = {Output, PB6, 0};
    pins[BU_C1] = {Output, PB7, 0};
    pins[BU_C2] = {Output, PB8, 0};
    pins[BU_C3] = {Output, PB9, 0};
    break;
  case nucleo:
    pins[DB01] = {Input, PC13, 0};
    pins[LED1] = {Output, PA5, 0};
    pins[MP_Load_U] = {AD_In, PC1, -7};
    break;

  default:
    break;
  }
  for (int i = 0; i < maxpins; i++)
  {
    if (pins[i].type != none)
    {
      switch (pins[i].type)
      {
      case Output:
        pinMode(pins[i].pin, OUTPUT);
        break;
      case Input:
      case Rese_Switch:
      case AD_In:
      case Ref_Out:
        pinMode(pins[i].pin, INPUT);
        break;
      case SW:
      case usb:
        break;
      default:
        break;
      }
    }
  }
}