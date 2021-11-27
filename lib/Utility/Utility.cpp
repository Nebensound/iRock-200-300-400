/**
 * @file Utility.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Utility Functions
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Utility.h>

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

String Utility::FormatSQ15x16(SQ15x16 Value, int Digits) {
  int n;
  n = Value.getInteger();
  String Result = ToStr(n);
  SQ15x16 Frac = Value - (SQ15x16)(n);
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
