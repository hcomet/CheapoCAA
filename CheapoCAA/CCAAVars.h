// ******************************************************************
// CheapoCAA global variables
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2025. All Rights Reserved.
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

#endif // MY_CCAAVARS_H