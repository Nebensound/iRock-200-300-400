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
#include "ArduinoJson.h"
#include "TaskManagerIO.h"
#include "IO.h"


#ifndef LED_BUILTIN
#define LED_BUILTIN 13
#endif

int counter = 0;

//
// A simple logging function that logs the time and the log line.
//
void logIt(const char* toLog) {
    Serial.print(millis());
    Serial.print(':');
    Serial.println(toLog);
}


//
// here we globally store the task ID of our repeating task, we need this to cancel it later.
//
int taskId;

//
// A task can either be a function that takes no parameters and returns void, a class that extends Executable or
// if you want to call with parameters either ExecWithParameter or ExecWith2Parameters
//
void twentySecondJob() {
    logIt("20 seconds one off task");
    logIt("stop 1 second task");
    taskManager.cancelTask(taskId);
    taskManager.scheduleOnce(10, [] {
        logIt("Ten more seconds done finished.");
    }, TIME_SECONDS);
}

void setup() {
  // Initialize Serial port
  Serial.begin(9600);
  // schedule a task to run at a fixed rate, every 1000 milliseconds.
  taskId = taskManager.scheduleFixedRate(1000, [] {
      logIt("Fixed rate, every second");
  });
  // schedule a task to run once in 20 seconds.
  taskManager.scheduleOnce(20, twentySecondJob, TIME_SECONDS);
  // schedule a task to be executed immediately as a taskManager task.
  taskManager.execute([] {
      logIt("To do as soon as possible");
  });

  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);

}

void loop() {
  taskManager.runLoop();
  

  while (!Serial) continue;

  // Allocate the JSON document
  //
  // Inside the brackets, 200 is the RAM allocated to this document.
  // Don't forget to change this value to match your requirement.
  // Use arduinojson.org/v6/assistant to compute the capacity.
  // StaticJsonDocument<200> doc;

  // StaticJsonObject allocates memory on the stack, it can be
  // replaced by DynamicJsonDocument which allocates in the heap.
  //
  DynamicJsonDocument  doc(200);

  // Add 1 to counter
  counter = counter + 1;

  // Add values in the document
  //
  doc["sensor"] = "Test";
  doc["time"] = 1351824120;
  doc["counter"] = counter;

  // Add an array.
  //
  JsonArray data = doc.createNestedArray("data");
  data.add(48.756080);
  data.add(2.302038);

  delay(2000);

  // Generate the minified JSON and send it to the Serial port.
  //
  serializeJson(doc, Serial);
  // The above line prints:
  // {"sensor":"gps","time":1351824120,"data":[48.756080,2.302038]}

  // Start a new line
  Serial.println();
  blink(100);
}