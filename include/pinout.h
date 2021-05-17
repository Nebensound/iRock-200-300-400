#pragma once
#include "Arduino.h"

// Human readable Pin Types
enum pintype{Output, Input, Rese_Switch, AD_In, Ref_Out, SW};

// Human readabel Arguments for every signal
enum signals{DB07, GPO_3, GPO_4, DB01, DB02, MP_Load_sw_U, MP_Load_U, MP_Batt_U, MP_Charge, AD_Shunt, MP_C1, MP_C2, MP_C3, MP_C4, AD_Load, AD_Load_sw, AD_Charge, AD_VirtualGnd, DB03,Vrev3V, DB04, DB05, BU_4, LED5, LED4, LED3, LED2, LED1, Temp, GPO_5, GPO_6, GPI_1, GPI_2, GPI_3, GPI_4, USB_N, USB_P, SWDIO, SWCLK, DB06, GPO_Load_sw, GPO_1, GPO_2, DB08, GPO_Charge, GPO_Load , MR_On, MR_Off, BU_C1, BU_C2, BU_C3};


struct pin {
  int type;
  int pin;
  int gain;
};
struct pin pins[64];
int pins[DB07] = {Output, PC13, 0};