// ******************************************************************
// CheapoCAA Command processor
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAACMDS_H
#define MY_CCAACMDS_H
#include <Arduino.h>
#include <map>
#include "CCAADefines.h"
#include "CCAAVars.h"

struct CCAACommand
{
    int number;
    uint8_t saveToConfig;
    std::string units;
};

struct cmdResponse
{
    String response;
    String units;
};

enum    cmdCaller
{
    LOADCONFIG = 0,
    WEBAPI,
    TCPAPI,
    MAXCMDCALLERS
};

extern std::map<std::string, CCAACommand> CCAACommands;

// Process CCAA get commands and return results
cmdResponse getCmdProcessor(const String &var);

// Process CCAA set commands
bool setCmdProcessor(const String &var, String newValue, cmdCaller caller);

#if defined(CCAA_ENABLE_CMDQUEUE) 
// Additional operations queue for keeping longer processes from impacting command responses

extern void clearCmdPostProcessQueue();
extern void runCmdPostProcessQueue();

#endif // CCAA_ENABLE_CMDQUEUE

#endif // MY_CCAACMDS_H