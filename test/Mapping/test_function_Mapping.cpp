/**
 * @file test_functions_Mapping.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Test for the Mapping library
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Mapping.h"
#include "unity.h"

using namespace Mapping;

void test_function_Variant1(void) {
  Init();
  TEST_ASSERT_EQUAL_INT(0,SwitchMap(1));
  TEST_ASSERT_EQUAL_INT(1,NoOfPins(AD_Charge));
  TEST_ASSERT_EQUAL_STRING("PinPA0", Pins::Name(GetPin(AD_Charge, 0)));
}

void process() {
  UNITY_BEGIN();
  RUN_TEST(test_function_Variant1);
  UNITY_END();
}
#ifdef ARDUINO
#include <Arduino.h>
void setup() {
#ifdef LED1_EXISTS
  pinMode(LED1_PIN, LED1_TYPE);
#endif // LED1_EXISTS
  delay(2000);
  process();
}
void loop() {
#ifdef LED1_EXISTS
  digitalWrite(LED1_PIN, HIGH);
  delay(100);
  digitalWrite(LED1_PIN, LOW);
  delay(500);
#endif // LED1_EXISTS
}
#else
int main(int argc, char **argv) {
  process();
  return 0;
}
#endif
