// ******************************************************************
// CheapoCAA global variables
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAAVARS_H
#define MY_CCAAVARS_H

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

// Common error messages
const char rotatorNotReady[] = "Rotator is not ready.";
const char rotatorIsBusy[] = "Rotator is busy.";
const char invalidValue[] = "Invalid value: ";
const char fileSystemError[] = "File system error: ";
const char serializationError[] = "Serialization error: ";
const char deserializationError[] = "Deserialization error: ";

#endif // MY_CCAAVARS_H