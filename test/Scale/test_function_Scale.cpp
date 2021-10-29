/**
 * @file test_functions_Scale.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Tests of the Module Scale
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Scale.h"
#include "unity.h"

void test_function_Scale(void) {
  TEST_ASSERT_EQUAL_FLOAT(123456.0,Scale::Scale(123456l,0.0,0.0));
  TEST_ASSERT_EQUAL_FLOAT(234567.0,Scale::Scale(234567l,1.0,0.0));
  TEST_ASSERT_EQUAL_FLOAT(172839.0,Scale::Scale(345678l,0.5,0.0));
  TEST_ASSERT_EQUAL_FLOAT(228000.0,Scale::Scale(456789l,0.5,-789.0));
}

void test_function_ScaleBack(void) {
  TEST_ASSERT_EQUAL_INT32(123456l,Scale::ScaleBack(123456.0,0.0,0.0));
  TEST_ASSERT_EQUAL_INT32(234567l,Scale::ScaleBack(234567.0,1.0,0.0));
  TEST_ASSERT_EQUAL_INT32(345678l,Scale::ScaleBack(172839.0,0.5,0.0));
  TEST_ASSERT_EQUAL_INT32(456789l,Scale::ScaleBack(228000.0,0.5,-789.0));
}

void process() {
  UNITY_BEGIN();
  RUN_TEST(test_function_Scale);
  RUN_TEST(test_function_ScaleBack);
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
