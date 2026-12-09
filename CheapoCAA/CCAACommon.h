// ******************************************************************
// CheapoCAA global variables, constants, and functions
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAACOMMON_H
#define MY_CCAACOMMON_H

#include <Arduino.h>
#include "CCAADefines.h"
#include "CCAASetup.h"
#include "CCAARotator.h"

extern char        programName[];    // Program name
extern char        programVersion[];        // program version

class CCAASetup;
extern CCAASetup    *theSetup;                               // main setup class
class CCAARotator;
extern CCAARotator    *theRotator;

extern esp_reset_reason_t cheapocaaResetReason;

// Common error messages
const char rotatorNotReady[] = "Rotator is not ready.";
const char rotatorIsBusy[] = "Rotator is busy.";
const char invalidValue[] = "Invalid value: ";
const char fileSystemError[] = "File system error: ";
const char serializationError[] = "Serialization error: ";
const char deserializationError[] = "Deserialization error: ";

float roundFloat(float value, unsigned int decimalPlaces);

bool isValidValue(const String &str, unsigned int &value, unsigned int highRange = 0U, unsigned int lowRange = 0U);
bool isValidValue(const String &str, int &value, int highRange = 0, int lowRange = 0);
bool isValidValue(const String &str, float &value, float highRange = 0.0F, float lowRange = 0.0F);

#endif // MY_CCAACOMMON_H