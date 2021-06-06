/*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://www.arduino.cc/en/Main/Products

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  http://www.arduino.cc/en/Tutorial/Blink
*/
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "IO.h"
#include "pinout.h"
#include "commandline.h"
#include <EEPROM.h>

//
// here we globally store the task ID of our repeating task, we need this to cancel it later.
//
// int taskId;
//
// A task can either be a function that takes no parameters and returns void, a class that extends Executable or
// if you want to call with parameters either ExecWithParameter or ExecWith2Parameters
//
void setup()
{
  // define Harware Version
  hardware = EEPROM.get(0, hardware);
  // hardware = nucleo;
  if(hardware >= lastHardware || hardware < nucleo){
    hardware = nucleo;
    EEPROM.put(0, hardware);
  }
  // Initialize Serial port
  Serial.begin(9600);
  Serial.setTimeout(10000);
  taskManager.execute(setuphardware);
  // delay(2000);
  // Serial.println(EEPROM.get(0, hardware));
  // schedule a task to run at a fixed rate, every 1000 milliseconds.
  taskManager.scheduleFixedRate(10, readsensors);
  // read buttons
  taskManager.scheduleFixedRate(40, buttonspress);
  // read serial
  taskManager.scheduleFixedRate(500, commadline);
  // schedule a task to run once in 20 seconds.
  // taskManager.scheduleOnce(20, [], TIME_SECONDS);
  // schedule a task to be executed immediately as a taskManager task.
  /* taskManager.execute([] {
      //Serial.println("To do as soon as possible");
  }); */
}

void loop()
{
  // Just start the task Manager. Nothing else goes here.
  taskManager.runLoop();
}