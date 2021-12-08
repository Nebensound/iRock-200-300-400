/**
 * @file Utility.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Utility Functions
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Utility.h>

static SQ15x16 RoundSQ15x16(SQ15x16 Value, unsigned int Digits) {
  const unsigned int Pow10[] = {1, 10, 100, 1000, 10000};
  if (Digits > 4) return 0;
  SQ15x16 Val, Int, Frac;
  Val = (Value > 0) ? Value : - Value;
  Int = Val.getInteger();
  Frac = Val - Int;
Serial.println((float)Int, 6);
Serial.println((float)Frac, 6);
  Frac *= Pow10[Digits];
Serial.println((float)Frac, 6);
  Frac += 0.5;
Serial.println((float)Frac, 6);
  Frac = Frac.getInteger();
Serial.println((float)Frac, 6);
  Frac += (SQ15x16)0.1;
Serial.println((float)Frac, 6);
  Frac /= Pow10[Digits];
Serial.println((float)Frac, 6);
  Val = Int + Frac;
Serial.println((float)Val, 6);
  return (Value > 0) ? Val : - Val;
};

static int ToInt(const char *Str) {
  int Val = 0;
  while (isdigit(*Str)) {
    Val *= 10;
    Val += (*Str++)-'0';
  }
  return Val;
};

SQ15x16 Utility::ToSQ15x16(String Value) {
  const char *Val = Value.c_str();
  bool ValNeg = false;
  int ValInt = 0;
  SQ15x16 Result = 0;
  if (*Val == '+') {
    ValNeg = false;
    Val++;
  }
  else if (*Val == '-') {
    ValNeg = true;
    Val++;
  }
  ValInt = ToInt(Val);
  while (isdigit(*Val)) {
    Val++;
  }
  if (*Val == '.') {
    Val++;
    Result = ToInt(Val);
    while (isdigit(*Val)) {
      Val++;
      Result *= 0.1;
    }
  }
  Result += ValInt;
  return ValNeg ? -Result : Result;
};

static String ToStr(int32_t Value) {
  char Buf[15];
  char *p = Buf + 14;
  *p = 0;
  int Val = abs(Value);
  if (Val) {
    while (Val) {
      *--p = (Val % 10) + '0';
      Val /= 10;
    }
  } else {
    *--p = '0';
  }
  if (Value < 0) {
    *--p = '-';
  }
  String Result = p;
  return Result;
};

String Utility::FormatSQ15x16(SQ15x16 Value, unsigned int Digits) {
  SQ15x16 Val = RoundSQ15x16(Value, Digits);
  int n;
  n = Val.getInteger();
  String Result = ToStr(n);
  SQ15x16 Frac = Val - (SQ15x16)(n);
  Frac = (Frac < 0) ? -Frac : Frac;
  if ((Frac > 0) && (Digits > 0)) {
    Result += '.';
    while ((Frac > 0) && (Digits-- > 0)) {
      Frac *= 10;
      int Digit = Frac.getInteger();
      Frac -= Digit;
      Result += (char)(Digit + '0');
    }
  }
  return Result;
};
