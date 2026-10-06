// ******************************************************************
// CheapoCAA Common variables, constants, and functions
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#include <Arduino.h>
#include "CCAACommon.h"
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"


float roundFloat(float value, unsigned int decimalPlaces) {
  float multiplier = 10.0F;
  for (int i = 1; i < decimalPlaces; ++i) {
    multiplier *= 10.0F;
  }
  return roundf(value * multiplier) / multiplier;
}

bool isValidValue(const String &str, unsigned int &value, unsigned int highRange, unsigned int lowRange)
{
  String tempString = str;
  const char *testString;
  char *endOfString;
  unsigned long testValue;

  tempString.trim();
  testString = tempString.c_str();
  if ((tempString.length() == 0) || (testString[0] == '-')) {
    LOG_DEBUG("isValidValue", "UI: Bad: empty string or negative value");
    return false;
  }
  
  testValue = strtoul(testString, &endOfString, 10);
  LOG_DEBUG("isValidValue", "UI: str: " << str << " testValue: " << String(testValue));
  if (*endOfString == *testString)
  {
    LOG_DEBUG("isValidValue", "UI: Bad: pointers are the same");
    return false;
  }
  else if (*endOfString != '\0')
  {
    LOG_DEBUG("isValidValue", "UI: Bad: endOfString not \\0");
    return false;
  }

  if (highRange != lowRange)
  {
    if ((testValue > highRange) || (testValue < lowRange))
    {
      LOG_DEBUG("isValidValue", "UI: Value is out of range: " << String(testValue));
      return false;
    }
  }

  value = (unsigned int)testValue;
  LOG_DEBUG("isValidValue", "UI: Value is good: " << String(testValue));
  return true;
}

bool isValidValue(const String &str, int &value, int highRange, int lowRange)
{
  String tempString = str;
  const char *testString;
  char *endOfString;
  long testValue;

  tempString.trim();
  if (tempString.length() == 0) {
    LOG_DEBUG("isValidValue", "I: Bad: empty string");
    return false;
  }
  testString = tempString.c_str();
  testValue = strtol(testString, &endOfString, 10);
  LOG_DEBUG("isValidValue", "I: str: " << str << " testValue: " << String(testValue));
  if (*endOfString == *testString)
  {
    LOG_DEBUG("isValidValue", "I: Bad: pointers are the same");
    return false;
  }
  else if (*endOfString != '\0')
  {
    LOG_DEBUG("isValidValue", "I: Bad: endOfString not \\0");
    return false;
  }

  if (highRange != lowRange)
  {
    if ((testValue > highRange) || (testValue < lowRange))
    {
      LOG_DEBUG("isValidValue", "I: Value is out of range: " << String(testValue));
      return false;
    }
  }

  value = (int)testValue;
  LOG_DEBUG("isValidValue", "I: Value is good: " << String(testValue));
  return true;
}

bool isValidValue(const String &str, float &value, float highRange, float lowRange)
{
  String tempString = str;
  const char *testString;
  char *endOfString;
  float testValue;

  tempString.trim();
  testString = tempString.c_str();
  if (tempString.length() == 0) {
    LOG_DEBUG("isValidValue", "F: Bad: empty string");
    return false;
  }
  testValue = strtof(testString, &endOfString);
  LOG_DEBUG("isValidValue", "F: str: " << str << " testValue: " << String(testValue));
  if (*endOfString == *testString)
  {
    LOG_DEBUG("isValidValue", "F: Bad: pointers are the same");
    return false;
  }
  else if (*endOfString != '\0')
  {
    LOG_DEBUG("isValidValue", "F: Bad: endOfString not \\0");
    return false;
  }

  if (highRange != lowRange)
  {
    if ((testValue > highRange) || (testValue < lowRange))
    {
      LOG_DEBUG("isValidValue", "F: Value is out of range: " << String(testValue));
      return false;
    }
  }

  value = testValue;
  LOG_DEBUG("isValidValue", "F: Value is good: " << String(testValue));
  return true;
}