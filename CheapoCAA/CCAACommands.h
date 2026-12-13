// ******************************************************************
// CheapoCAA Command processor
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAACMDS_H
#define MY_CCAACMDS_H
#include <Arduino.h>
#include "CCAADefines.h"
#include "CCAACommon.h"

struct CCAACommand
{
    char *name;
    uint8_t number;
    uint8_t saveToConfig;
    const char *units;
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

// *************************************************************************************
// CheapoCAA Commands
// *************************************************************************************
enum CCAACommandNumbers
{
    CCAA_CMD_TMFL = 0,  // Filelist
    CCAA_CMD_FW,        // firmware version
    CCAA_CMD_HP,        // Heap size
    CCAA_CMD_LFS,       // LittleFS remaining space
    CCAA_CMD_UPT,       // Uptime
    CCAA_CMD_LEDP,      // Status LED GPIO pin
    CCAA_CMD_STPP,      // STEP GPIO pin
    CCAA_CMD_DIRP,      // DIR GPIO pin
    CCAA_CMD_SDLH,      // DIR pin state, 0 = Low, 1 = High
    CCAA_CMD_ENP,       // EN GPIO pin
    CCAA_CMD_TXP,       // Hardware Serial TX GPIO pin
    CCAA_CMD_RXP,       // Hardware Serial RX GPIO pin
    CCAA_CMD_MTPP,      // Motor Temperature Sensor GPIO pin
    CCAA_CMD_MTP,       // Motor Temperature (degrees C)
    CCAA_CMD_WIFI,      // WIFI mode AP (Access Point) or STA (Station Mode)
    CCAA_CMD_IP,        // IP Address
    CCAA_CMD_HN,        // Host name
    CCAA_CMD_RSTA,      // Rotator Status (0 = Disabled, 1 = Enabled)
    CCAA_CMD_DROE,      // Rotator Disable on Error (0 = No, 1 = Yes)
    CCAA_CMD_RCUR,      // Driver Run Current (0-100)
    CCAA_CMD_HCUR,      // Driver Hold Current (0-100)
    CCAA_CMD_RSTR,      // Rotator Steps per full rotation (Calculated)
    CCAA_CMD_MSTS,      // Motor Steps for one full rotation
    CCAA_CMD_MGTC,      // Motor Gear Teeth Count
    CCAA_CMD_RGTC,      // Rotator Gear Teeth Count
    CCAA_CMD_RGR,       // Gear Ratio of stepper motor to rotator
    CCAA_CMD_MCST,      // Micro Steps of the stepper motor
    CCAA_CMD_RTMD,      // Rotator Mode: 0=Normal, 1=Setup
    CCAA_CMD_SADJ,      // Rotator Step Adjustment in steps
    CCAA_CMD_BKLS,      // Backlash in steps
    CCAA_CMD_RPOS,      // Rotator Position in degrees
    CCAA_CMD_RWP,       // Wrap position to prevent wire wrapping (0 to 360degrees from HOME)
    CCAA_CMD_RHOM,      // Home Rotator NOW - parameter does not matter (No getter)
    CCAA_CMD_RMSP,      // Rotator Micro Switch Pin
    CCAA_CMD_RSPD,      // Rotator Speed: High, Medium, Low (0-2)
    CCAA_CMD_RACC,      // Rotator Acceleration: High, Medium, Low (0-2)
    CCAA_CMD_RR,        // Rotator Reverse (0 = Normal, 1 = Reverse)
    CCAA_CMD_RGTP,      // Rotator go to position (degrees)
    CCAA_CMD_RRST,      // Rotator Raw Steps (Get for value, Set move to value position in steps)
    CCAA_CMD_RABP,      // Rotator Absolute Position (Get for value, Set move to value position in degrees)
    CCAA_CMD_RMVG,      // Rotator moving (0 = Not Moving, 1 = Moving)
    CCAA_CMD_RHMT,      // Rotator Home Type (0 = Zero, 1 = Offset, 2 = Determine)
    CCAA_CMD_RHMD,      // Rotator Home Direction (0 = Same as rotator, 1 = Opposite)
    CCAA_CMD_RHOS,      // Rotator Home Offset (in steps)
    CCAA_CMD_RHOP,      // Rotator Home on Power-up (0 = false, 1 = true)
    CCAA_CMD_RHMG,      // Rotator currently homing (0 = Not Homing, 1 = Homing)
    CCAA_CMD_RACZ,      // Rotator Active Zone in degrees
    CCAA_CMD_RABO,      // Rotator Offset of Absolute Position versus Rotator Position in degrees
    CCAA_CMD_RABM,      // Rotator Abort Move
    CCAA_CMD_PWDH,      // Password Hash
    CCAA_CMD_LEDH,      // Status LED High, if 1 then HIGH = 1 if 0 then HIGH = 0 (LOW is opposite)
    CCAA_CMD_FWUP,      // Firmware Update GET returns 1=yes 0=no POST initiates update, PWD Hash required
    CCAA_CMD_UURL,      // Update URL - points to the HTTP OTA update manifest.json
    CCAA_CMD_TCPS,      // TCP API Server State (0 = Off, 1 = On) - default On
    CCAA_CMD_TCPP,      // TCP API Server port - default 58000
    CCAA_CMD_ALPS,      // ASCOM Alpaca Server State (0 = Off, 1 = On) - default Off
    CCAA_CMD_ALPU,      // ASCOM Alpaca Server UDP Discovery Port (unsigned int) - default 32227
    CCAA_CMD_ALPP,      // ASCOM Alpaca Server Port (unsigned int) - default 11111
    CCAA_CMD_ALDI,      // ASCOM Alpaca unique Device ID - string representation of the ESP32 MAC
    TOTAL_CCAA_COMMANDS // Total number of commands
};

// A CCAA command by text and length
CCAACommand *findCCAACommand(const char *str, size_t len);

// Get next CCAA command starting at lastKey. lastKey updated to key for command returned. 
CCAACommand *getNextCCAACommand(unsigned int &lastKey);

// Process CCAA get commands and return results
cmdResponse getCmdProcessor(const String &var);

// Process CCAA set commands
bool setCmdProcessor(const String &var, String newValue, cmdCaller caller);

#endif // MY_CCAACMDS_H