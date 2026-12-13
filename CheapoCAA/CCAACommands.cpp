// ******************************************************************
// CheapoCAA Command processor
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#include <Arduino.h>
#include "FS.h"
#include <LittleFS.h>
#include <unordered_map>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAARotator.h"
#include "CCAACommon.h"
#include "CCAASetup.h"
#include "CCAAWebSrvr.h"
#include "CCAACommands.h"

// ******************************************************************
// CheapoCAA Command map
// ******************************************************************
std::unordered_map<std::string, CCAACommand> CCAACommands = {
  {"TMFL", {CCAA_CMD_TMFL, 0, CCAA_UNITS_NONE}},   // Filelist
  {"FW", {CCAA_CMD_FW, 1, CCAA_UNITS_NONE}},   // firmware version
  {"HP", {CCAA_CMD_HP, 0, CCAA_UNITS_NONE}},   // Heap size
  {"LFS", {CCAA_CMD_LFS, 0, CCAA_UNITS_NONE}},   // LittleFS remaining space
  {"UPT", {CCAA_CMD_UPT, 0, CCAA_UNITS_NONE}},   // Uptime in seconds
  {"LEDP", {CCAA_CMD_LEDP, 1, CCAA_UNITS_NONE}},   // Status LED GPIO pin
  {"STPP", {CCAA_CMD_STPP, 1, CCAA_UNITS_NONE}},   // STEP GPIO pin
  {"DIRP", {CCAA_CMD_DIRP, 1, CCAA_UNITS_NONE}},   // DIR GPIO pin
  {"SDLH", {CCAA_CMD_SDLH, 1, CCAA_UNITS_NONE}},    // DIR pin Low/High 0=Low, 1=High
  {"ENP", {CCAA_CMD_ENP, 1, CCAA_UNITS_NONE}},   // EN GPIO pin
  {"TXP", {CCAA_CMD_TXP, 1, CCAA_UNITS_NONE}},   // Hardware Serial TX GPIO pin
  {"RXP", {CCAA_CMD_RXP, 1, CCAA_UNITS_NONE}},   // Hardware Serial RX GPIO pin
  {"MTPP", {CCAA_CMD_MTPP, 1, CCAA_UNITS_NONE}},   // Motor Temperature Sensor GPIO pin
  {"MTP", {CCAA_CMD_MTP, 0, CCAA_UNITS_DEGREES_C}},   // Motor Temperature (degrees C)
  {"WIFI", {CCAA_CMD_WIFI, 0, CCAA_UNITS_NONE}},   // WIFI mode AP (Access Point) or STA (Station Mode)
  {"IP", {CCAA_CMD_IP, 0, CCAA_UNITS_NONE}},   // IP Address
  {"HN", {CCAA_CMD_HN, 0, CCAA_UNITS_NONE}},   // Host name
  {"RSTA", {CCAA_CMD_RSTA, 0, CCAA_UNITS_NONE}},   // Rotator Status (0 = Disabled, 1 = Enabled)
  {"DROE", {CCAA_CMD_DROE, 1, CCAA_UNITS_NONE}},   // Disable Rotator on Error (0 = No, 1 = Yes)
  {"RCUR", {CCAA_CMD_RCUR, 1, CCAA_UNITS_PERCENT}},   // Driver Run Current (0-100)
  {"HCUR", {CCAA_CMD_HCUR, 1, CCAA_UNITS_PERCENT}},   // Driver Hold Current (0-100)
  {"RSTR", {CCAA_CMD_RSTR, 0, CCAA_UNITS_NONE}},     // Rotator Steps per full rotation (Calculated)
  {"MSTS", {CCAA_CMD_MSTS, 1, CCAA_UNITS_NONE}},   // Motor Steps for one full rotation
  {"MGTC", {CCAA_CMD_MGTC, 1, CCAA_UNITS_NONE}},   // Motor Gear Teeth Count
  {"RGTC", {CCAA_CMD_RGTC, 1, CCAA_UNITS_NONE}},   // Rotator Gear Teeth Count
  {"RGR", {CCAA_CMD_RGR, 0, CCAA_UNITS_NONE}},   // Gear Ratio of stepper motor to rotator (Calculated)
  {"MCST", {CCAA_CMD_MCST, 1, CCAA_UNITS_NONE}},   // Micro Steps of the stepper motor
  {"RTMD", {CCAA_CMD_RTMD, 0, CCAA_UNITS_NONE}},   // Rotator Mode: 0=Normal, 1=Setup
  {"SADJ", {CCAA_CMD_SADJ, 1, CCAA_UNITS_NONE}},   // Rotator Step Adjustment in steps
  {"BKLS", {CCAA_CMD_BKLS, 1, CCAA_UNITS_NONE}},   // Backlash in steps
  {"RPOS", {CCAA_CMD_RPOS, 1, CCAA_UNITS_DEGREES}},   // Rotator Position in degrees
  {"RWP", {CCAA_CMD_RWP, 1, CCAA_UNITS_DEGREES}},   // Wrap position to prevent wire wrapping (0 to 360 degrees from HOME) 
  {"RHOM", {CCAA_CMD_RHOM, 0, CCAA_UNITS_NONE}},  // Home Rotator NOW - parameter does not matter (No getter)
  {"RMSP", {CCAA_CMD_RMSP, 1, CCAA_UNITS_NONE}},   // Rotator Micro Switch Pin
  {"RSPD", {CCAA_CMD_RSPD, 1, CCAA_UNITS_NONE}},   // Rotator Speed: High, Medium, Low (0-2)
  {"RACC", {CCAA_CMD_RACC, 1, CCAA_UNITS_NONE}},   // Rotator Acceleration: High, Medium, Low (0-2)
  {"RR", {CCAA_CMD_RR, 1, CCAA_UNITS_NONE}},   // Rotator Reverse (0 = Normal, 1 = Reverse)
  {"RGTP", {CCAA_CMD_RGTP, 0, CCAA_UNITS_NONE}},   // Rotator go to position (degrees)
  {"RRST", {CCAA_CMD_RRST, 0, CCAA_UNITS_NONE}},   // Rotator Raw Steps (Get for value, Set move to value position in Steps)
  {"RABP", {CCAA_CMD_RABP, 1, CCAA_UNITS_DEGREES}},   // Rotator Absolute Position (Get for value, Set move to value position in degrees)
  {"RMVG", {CCAA_CMD_RMVG, 0, CCAA_UNITS_NONE}},   // Rotator moving (0 = Not Moving, 1 = Moving)
  {"RHMT", {CCAA_CMD_RHMT, 1, CCAA_UNITS_NONE}},   // Rotator Home Type (0 = Zero, 1 = Offset, 2 = Determine)
  {"RHMD", {CCAA_CMD_RHMD, 1, CCAA_UNITS_NONE}},   // Rotator Home Direction (0 = Same as rotator, 1 = Opposite)
  {"RHOS", {CCAA_CMD_RHOS, 1, CCAA_UNITS_NONE}},   // Rotator Home Offset (in steps)
  {"RHOP", {CCAA_CMD_RHOP, 1, CCAA_UNITS_NONE}},   // Rotator Home on Power-up (0 = false, 1 = true)
  {"RHMG", {CCAA_CMD_RHMG, 0, CCAA_UNITS_NONE}},   // Rotator currently homing (0 = Not Homing, 1 = Homing)
  {"RACZ", {CCAA_CMD_RACZ, 1, CCAA_UNITS_DEGREES}},   // Rotator Active Zone in degrees
  {"RABO", {CCAA_CMD_RABO, 0, CCAA_UNITS_DEGREES}},   // Rotator Offset of Absolute Position versus Rotator Position in degrees
  {"RABM", {CCAA_CMD_RABM, 0, CCAA_UNITS_NONE}},   // Rotator Abort Move
  {"PWDH", {CCAA_CMD_PWDH, 1, CCAA_UNITS_NONE}},   // Password Hash
  {"LEDH", {CCAA_CMD_LEDH, 1, CCAA_UNITS_NONE}},   // Status LED High, if 44 then HIGH = 45 if 46 then HIGH = 47 (LOW is opposite)
  {"FWUP", {CCAA_CMD_FWUP, 0, CCAA_UNITS_NONE}},   // Firmware Update GET returns 49=yes 50=no POST initiates update PWD Hash required
  {"UURL", {CCAA_CMD_UURL, 1, CCAA_UNITS_NONE}},   // Update URL - points to the HTTP OTA update manifest.json
  {"TCPS", {CCAA_CMD_TCPS, 1, CCAA_UNITS_NONE}},   // TCP API Server State (0 = Off, 1 = On) - default On
  {"TCPP", {CCAA_CMD_TCPP, 1, CCAA_UNITS_NONE}},   // TCP API Server port (unsigned int) - default 58000
  {"ALPS", {CCAA_CMD_ALPS, 1, CCAA_UNITS_NONE}},   // ASCOM Alpaca Server State (0 = Off, 1 = On) - default Off
  {"ALPU", {CCAA_CMD_ALPU, 1, CCAA_UNITS_NONE}},   // ASCOM Alpaca Server UDP Discovery Port (unsigned int) - default 32227
  {"ALPP", {CCAA_CMD_ALPP, 1, CCAA_UNITS_NONE}},   // ASCOM Alpaca Server Port (unsigned int) - default 11111
  {"ALDI", {CCAA_CMD_ALDI, 0, CCAA_UNITS_NONE}}    // ASCOM Alpaca unique Device ID - string representation of the ESP32 MAC
};  

// ******************************************************************
// Process CCAA get commands and return results
cmdResponse getCmdProcessor(const String &var)
{
  cmdResponse newResponse;
  int command;

  newResponse.response = String();
  newResponse.units = String();

  // std::unordered_map<std::string, int>::const_iterator found = CCAACommands.find(var.c_str());

  if (CCAACommands.count(var.c_str()) == 0)
  {
    LOG_DEBUG("getCmdProcessor", "Command not found: " << var);
    return newResponse;
  }

  command = CCAACommands.at(var.c_str()).number;
  LOG_DEBUG("getCmdProcessor", "Get Command: " << var << " number " << command);

  switch (command)
  {
  case CCAA_CMD_TMFL:
  {
    File root = LittleFS.open("/");
    if (!root)
    {
      LOG_ERROR("getCmdProcessor", "Failed to open directory: /");
      return newResponse;
    }
    newResponse.response = String("");
    File file = root.openNextFile();
    while (file)
    {
      if (file.isDirectory())
      {
        LOG_DEBUG("getCmdProcessor", "FOLDER: " << file.path());
        newResponse.response += String("<h2>Directory: ") + String(file.path()) + String("</h2>");
      }
      else
      {
        LOG_DEBUG("getCmdProcessor", "--FILE: " << file.name() << " tSIZE: " << file.size());
        newResponse.response += String("<div class=\"filelist\"><fileItem1>") + String(file.name()) + String("</fileItem1><fileItem2>") + String(file.size()) + String("B</fileItem2><fileAction1>");
        newResponse.response += String(" <a href=\"./download?file=") + String(file.path()) + String("\" download=\"") + String(file.name()) + String("\">Download</a></fileAction1><fileAction2>");
        newResponse.response += String("<div class=\"danger\" onclick=\"deleteFile('") + String(file.path()) + String("')\" >Delete</div></fileAction2></div></li>");
      }
      file.close();
      file = root.openNextFile();
    }

    break;
  }
  
  case CCAA_CMD_FW:
  {
    newResponse.response = String(programVersion);

    break;
  }
  case CCAA_CMD_HP:
  {
    char buf[10] = ""; 
    sprintf(buf, "%'d", ESP.getFreeHeap());
    newResponse.response = String(buf);

    break;
  }
  case CCAA_CMD_LFS:
  {
    char buf[12] = ""; // buffer for bytes left in LittleFS partition
    sprintf(buf, "%'d", (LittleFS.totalBytes() - LittleFS.usedBytes()));
    newResponse.response = String(buf);

    break;
  }
  case CCAA_CMD_UPT:
  {
    char buf[16] = "";
    unsigned long upTime = millis();
    unsigned long hours = upTime/3600000;
    unsigned long mins = (upTime - (hours*3600000))/60000;
    unsigned long secs = (upTime - (hours*3600000)-(mins*60000))/1000;
    unsigned long msecs = upTime%1000;

    sprintf(buf, "%03d:%02d:%02d:%03d", hours, mins, secs, msecs);
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_LEDP:
  {
    newResponse.response = String(theSetup->getStatusLEDPin());

    break;
  }
  case CCAA_CMD_STPP:
  {
    newResponse.response = String(theRotator->getStepPin());

    break;
  }
  case CCAA_CMD_DIRP:
  {
    newResponse.response = String(theRotator->getDirPin());

    break;
  }
  case CCAA_CMD_SDLH:
  {
    newResponse.response = String(theRotator->getDirPinLowHigh());

    break;
  }
  case CCAA_CMD_ENP:
  {
    newResponse.response = String(theRotator->getEnPin());

    break;
  }
  case CCAA_CMD_TXP:
  {
    newResponse.response = String(theRotator->getTxPin());

    break;
  }
  case CCAA_CMD_RXP:
  {
    newResponse.response = String(theRotator->getRxPin());

    break;
  }
  case CCAA_CMD_MTPP:
  {
    newResponse.response = String(theRotator->getMotorTemperaturePin());

    break;
  }
  case CCAA_CMD_MTP:
  {
    char buf[8] = "";
    sprintf(buf, "%3.1f", roundFloat(theRotator->getMotorTemperature(), 1));
    newResponse.response = String(buf);

    break;
  }
  case CCAA_CMD_WIFI:
  {
    if (theSetup->getInWiFiAPMode())
      newResponse.response = String("AP");
    else
      newResponse.response = String("STA");
    break;
  }
  case CCAA_CMD_IP:
  {
    newResponse.response = String(theSetup->getIPAddress());
    break;
  }
  case CCAA_CMD_HN:
  {
    newResponse.response = String(theSetup->getWiFiHostname());
    break;
  }
  case CCAA_CMD_RSTA:
  {
    newResponse.response = String(theRotator->getRotatorEnabled());
    break;
  }
  case CCAA_CMD_DROE:
  {
    newResponse.response = String(theRotator->getRotatorDisableOnStatusError());
    break;
  }
  case CCAA_CMD_RCUR:
  {
    newResponse.response = String(theRotator->getDriverRunCurrent());
    break;
  }
  case CCAA_CMD_HCUR:
  {
    newResponse.response = String(theRotator->getDriverHoldCurrent());
    break;
  }
  case CCAA_CMD_RSTR:
  {
    newResponse.response = String(theRotator->getRotatorStepsPerRotation());
    break;
  }
  case CCAA_CMD_MSTS:
  {
    newResponse.response = String(theRotator->getMotorStepsPerRotation());
    break;
  }
  case CCAA_CMD_MGTC:
  {
    newResponse.response = String(theRotator->getMotorGearTeethCount());
    break;
  }
  case CCAA_CMD_RGTC:
  {
    newResponse.response = String(theRotator->getRotatorGearTeethCount());
    break;
  }
  case CCAA_CMD_RGR:
  {
    newResponse.response = String(theRotator->getGearRatio());
    break;
  }
  case CCAA_CMD_MCST:
  {
    newResponse.response = String(theRotator->getMicroSteps());
    break;
  }
  case CCAA_CMD_RTMD:
  {
    newResponse.response = String((int)theRotator->getRotatorMode());
    break;
  }
  case CCAA_CMD_SADJ:
  {
    newResponse.response = String(theRotator->getRotatorStepAdjustment());
    break;
  }
  case CCAA_CMD_BKLS:
  {
    newResponse.response = String(theRotator->getBacklash());
    break;
  }
  case CCAA_CMD_RPOS:
  {
    char buf[8] = "";
    sprintf(buf, "%3.2f", roundFloat(theRotator->getRotatorPosition(), 2));
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_RWP:
  {
    char buf[8] = "";
    sprintf(buf, "%3.2f", roundFloat(theRotator->getRotatorWrapPosition(), 2));
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_RMSP:
  {
    newResponse.response = String(theRotator->getMsPin());
    break;
  }
  case CCAA_CMD_RSPD:
  {
    newResponse.response = String(theRotator->getRotatorSpeed());
    break;
  }
  case CCAA_CMD_RACC:
  {
    newResponse.response = String(theRotator->getRotatorAcceleration());
    break;
  }
  case CCAA_CMD_RR:
  {
    newResponse.response = String(theRotator->getRotatorReverse());
    break;
  }
  case CCAA_CMD_RGTP:
  {
    newResponse.response = String(theRotator->getMoveToPosition());
    break;
  }
  case CCAA_CMD_RRST:
  {
    newResponse.response = String(theRotator->getRotatorRawStepsPosition());
    break;
  }
  case CCAA_CMD_RABP:
  {
    char buf[8] = "";
    sprintf(buf, "%3.2f", roundFloat(theRotator->getRotatorAbsolutePosition(), 2));
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_RMVG:
  {
    newResponse.response = String(theRotator->getRotatorMoving() ? "1" : "0");
    break;
  }
  case CCAA_CMD_RHMT:
  {
    newResponse.response = String(theRotator->getRotatorHomeType());
    break;
  }
  case CCAA_CMD_RHMD:
  {
    newResponse.response = String(theRotator->getRotatorHomingDirection());
    break;
  }
  case CCAA_CMD_RHOS:
  {
    newResponse.response = String(theRotator->getRotatorHomeOffset());
    break;
  }
  case CCAA_CMD_RHOP:
  {
    newResponse.response = String(theRotator->getRotatorHomeOnPowerUp() ? "1" : "0");
    break;
  }
  case CCAA_CMD_RHMG:
  {
    // Return if the rotator is currently homing
    newResponse.response = String(theRotator->getRotatorHoming() ? "1" : "0");
    break;
  }
  case CCAA_CMD_RACZ:
  {
    char buf[8] = "";
    sprintf(buf, "%3.2f", roundFloat(theRotator->getRotatorActiveZone(), 2));
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_RABO:
  {
    char buf[8] = "";
    sprintf(buf, "%4.2f", roundFloat(theRotator->getRotatorAbsoluteOffset(), 2));
    newResponse.response = String(buf);
    break;
  }
  case CCAA_CMD_PWDH:
  {
    newResponse.response = String(theSetup->getPasswordHash());
    break;
  }
  case CCAA_CMD_LEDH:
  {
    newResponse.response = String(theSetup->getStatusLEDHigh());
    break;
  }
  case CCAA_CMD_FWUP:
  {
    newResponse.response = String(httpFirmwareUpdateAvailable());
    break;
  }
  case CCAA_CMD_UURL:
  {
    newResponse.response = String(theSetup->getHttpOTAURL());
    break;
  }
  case CCAA_CMD_TCPS:
  {
    int state = theSetup->getTcpApiServerState();
    newResponse.response = String(state);
    break;
  }
  case CCAA_CMD_TCPP:
  {
    newResponse.response = String(theSetup->getTcpApiPort());
    break;
  }
  case CCAA_CMD_ALPS:
  {
    int state = theSetup->getAlpacaServerState();
    newResponse.response = String(state);
    break;
  }
  case CCAA_CMD_ALPU:
  {
    newResponse.response = String(theSetup->getAlpacaUdpPort());
    break;
  }
  case CCAA_CMD_ALPP:
  {
    newResponse.response = String(theSetup->getAlpacaTcpPort());
    break;
  }
  case CCAA_CMD_ALDI:
  {
    newResponse.response = String(theSetup->getDeviceId());
    break;
  }
  default:
    LOG_ALERT("getCmdProcessor", "GET function not supported for: " << var);
    return newResponse;
    break;
  }

  newResponse.units = String(CCAACommands.at(var.c_str()).units.c_str());
  return newResponse;
}

//************************************************************************************************
// Process CCAA set commands
//************************************************************************************************
bool setCmdProcessor(const String &var, String newValue, cmdCaller caller)
{
  uint8_t command;
  CCAACommand setCommand;

  if ((caller < 0) || ( caller >= MAXCMDCALLERS))
  {
    LOG_DEBUG("setCmdProcessor", "Invalid SET command caller: " << caller);
    return false;
  }

  if (CCAACommands.count(var.c_str()) == 0)
  {
    LOG_DEBUG("setCmdProcessor", "Command not found: " << var);
    return false;
  }

  LOG_DEBUG("setCmdProcessor", "SET Command: " << var << "  Value: " << newValue);

  setCommand = CCAACommands.at(var.c_str());
  command = setCommand.number;
  LOG_DEBUG("setCmdProcessor", "SET Command: " << var << " maps to " << command);

  if ((caller == LOADCONFIG) && (setCommand.saveToConfig == 0 ))
  {
    LOG_DEBUG("setCmdProcessor", "Command cannot be loaded from config file: " << var);
    return false;
  }

  switch (command)
  {
  case CCAA_CMD_LEDP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theSetup->setStatusLEDPin(pin);
    break;
  }
  case CCAA_CMD_STPP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setStepPin(pin);
    break;
  }
  case CCAA_CMD_DIRP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setDirPin(pin);
    break;
  }
  case CCAA_CMD_SDLH:
  {
    int lowHigh = 0;

    if (!isValidValue(newValue, lowHigh, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setDirPinLowHigh(lowHigh);
    break;
  }
  case CCAA_CMD_ENP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setEnPin(pin);
    break;
  }
  case CCAA_CMD_TXP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setTxPin(pin);
    break;
  }
  case CCAA_CMD_RXP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRxPin(pin);
    break;
  }
  case CCAA_CMD_MTPP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setMotorTemperaturePin(pin);
    break;
  }
  case CCAA_CMD_DROE:
  {
    int setting = 0;

    if (!isValidValue(newValue, setting, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setDisableOnStatusError(setting);
    break;    
  }
  case CCAA_CMD_RCUR:
  {
    int percent = 0;

    if (!isValidValue(newValue, percent, 100, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setDriverRunCurrent(percent);
    break;
  }
  case CCAA_CMD_HCUR:
  {
    int percent = 0;

    if (!isValidValue(newValue, percent, 100, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setDriverHoldCurrent(percent);
    break;
  }
  case CCAA_CMD_MSTS:
  {
    unsigned int steps = 0;

    if (!isValidValue(newValue, steps))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setMotorStepsPerRotation(steps);
    break;
  }
  case CCAA_CMD_MGTC:
  {
    unsigned int teeth = 0;

    if (!isValidValue(newValue, teeth))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setMotorGearTeethCount(teeth);
    break;
  }
  case CCAA_CMD_RGTC:
  {
    unsigned int teeth = 0;

    if (!isValidValue(newValue, teeth))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorGearTeethCount(teeth);
    break;
  }
  case CCAA_CMD_MCST:
  {
    int steps = 0;

    if (!isValidValue(newValue, steps, 256, 1))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    if ((steps == 16) || (steps == 8) || (steps == 4) || (steps == 2) || (steps == 1) 
        || (steps == 32) || (steps == 64) || (steps == 128)  || (steps == 256))
    { 
      theRotator->setMicroSteps(steps);
    } else {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    break;
  }
  case CCAA_CMD_RTMD:
  {
    int mode = 0;

    if (!isValidValue(newValue, mode, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorMode((CCAA_ROTATOR_MODE)mode);
    break;
  }
  case CCAA_CMD_SADJ:
  {
    int steps = 0;

    if (!isValidValue(newValue, steps))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorStepAdjustment(steps);
    break;
  }
  case CCAA_CMD_BKLS:
  {
    int steps = 0;

    if (!isValidValue(newValue, steps))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorBacklash(steps);
    break;
  }
  case CCAA_CMD_RPOS:
  {
    float degrees = 0;

    if (!isValidValue(newValue, degrees, 360.0F, -360.0F))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorPosition(degrees);
    break;
  }
  case CCAA_CMD_RWP:
  {
    float newWrapPosition = 0.0F;

    if (!isValidValue(newValue, newWrapPosition, CCAA_ROTATOR_MAX_POSITION, CCAA_ROTATOR_MIN_POSITION))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorWrapPosition(newWrapPosition);
    break;
  }
  case CCAA_CMD_RHOM:
  {
    theRotator->setRotatorHome();
    break;
  }
  case CCAA_CMD_RMSP:
  {
    int pin = 0;

    if (!isValidValue(newValue, pin, MAXIMUM_GPIO_PIN_NUMBER, CCAA_DISABLE_GPIO_PIN))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setMsPin(pin);
    break;
  }
  case CCAA_CMD_RSPD:
  {
    int speed = 0;

    if (!isValidValue(newValue, speed, 2, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorSpeed(speed);
    break;
  }
  case CCAA_CMD_RACC:
  {
    int acceleration = 0;

    if (!isValidValue(newValue, acceleration, 2, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorAcceleration(acceleration);
    break;
  }
  case CCAA_CMD_RR:
  {
    int reverse = 0;

    if (!isValidValue(newValue, reverse, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorReverse(reverse);
    break;
  }
  case CCAA_CMD_RGTP:
  {
    float position = 0;

    if (!isValidValue(newValue, position, CCAA_ROTATOR_MAX_POSITION, -1.0F*CCAA_ROTATOR_MAX_POSITION))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setMoveToPosition(position);
    theSetup->setConfigUpdated();  // Set config updated although move to position is not save to config
    break;
  }
  case CCAA_CMD_RRST:
  {
    unsigned int steps = 0;
    if (!isValidValue(newValue, steps))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorRawStepsPosition((long)steps);
    break;
  }
  case CCAA_CMD_RABP:
  {
    float position = 0;
    if (!isValidValue(newValue, position, CCAA_ROTATOR_MAX_POSITION, CCAA_ROTATOR_MIN_POSITION))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorAbsolutePosition(position);
    theSetup->setConfigUpdated();  // Set config updated although absolute position is not saved to config
    break;
  }
  case CCAA_CMD_RHMT:
  {
    int homeType = 0;
    if (!isValidValue(newValue, homeType, CCAA_ROTATOR_HOME_DETERMINE_OFFSET, CCAA_ROTATOR_HOME_TO_ZERO))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorHomeType((CCAA_ROTATOR_HOME_TYPE)homeType);
    break;
  }
  case CCAA_CMD_RHMD:
  {
    int homeDirection = 0;
    if (!isValidValue(newValue, homeDirection, ROTATOR_REVERSE_REVERSE, ROTATOR_REVERSE_NORMAL))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << homeDirection);
      return false;
    }
    theRotator->setRotatorHomingDirection(homeDirection);
    break;
  }
  case CCAA_CMD_RHOS:
  {
    if (caller != LOADCONFIG) {
      return false;
    }
    else 
    {
      unsigned int homeOffset = 0;
      if (!isValidValue(newValue, homeOffset))
      {
        LOG_ERROR("setCmdProcessor", invalidValue << newValue);
        return false;
      }
      theRotator->setRotatorHomeOffset((long)homeOffset);
    }
    break;
  }
  case CCAA_CMD_RHOP:
  {
    int homeOnPowerUp = 0;
    if (!isValidValue(newValue, homeOnPowerUp, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorHomeOnPowerUp((bool)homeOnPowerUp);
    break;
  }
  case CCAA_CMD_RACZ:
  {
    float activeZone = 0.0F;
    if (!isValidValue(newValue, activeZone, CCAA_ROTATOR_MAX_ACTIVE_ZONE, CCAA_ROTATOR_MIN_ACTIVE_ZONE))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theRotator->setRotatorActiveZone(activeZone);
    break;
  }
  case CCAA_CMD_RABM:
  {
    // Abort any current rotator move
    theRotator->rotatorAbortMove();
    break;
  }
  case CCAA_CMD_PWDH:
  {
    // Not allowed via TCPAPI for security reasons
    if (caller == TCPAPI) {
      return false;
    }
    theSetup->setPasswordHash(newValue);
    break;
  }
  case CCAA_CMD_LEDH:
  {
    int ledHigh = 0;
    if (!isValidValue(newValue, ledHigh, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theSetup->setStatusLEDHigh(ledHigh);
    break;
  }
  case CCAA_CMD_UURL:
  {
    // => Check - uncomment before release
    // if (caller != LOADCONFIG) {
    //   return false;
    // }
    theSetup->setHttpOTAURL(newValue);
    break;
  }
  case CCAA_CMD_TCPS:
  {
    int tcpApiServerState = 0;

    if(!isValidValue(newValue, tcpApiServerState, 1, 0))
    {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }

    theSetup->setTcpApiServerState((bool)tcpApiServerState, (caller != LOADCONFIG));
    break;
  }
  case CCAA_CMD_TCPP:
  {
    unsigned int port = 0;
    if (!isValidValue(newValue, port, 65535U, 1U)) {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    if (!theSetup->setTcpApiPort(port, (caller != LOADCONFIG))) {
      return false;
    }
    break;
  }
  case CCAA_CMD_ALPS:
  {
    int alpacaServerState = 0;
    if (!isValidValue(newValue, alpacaServerState, 1, 0)) {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    theSetup->setAlpacaServerState((bool)alpacaServerState, (caller != LOADCONFIG));
    break;
  }
  case CCAA_CMD_ALPU:
  {
    unsigned int port = 0;
    if (!isValidValue(newValue, port, 65535U, 1U)) {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    if (!theSetup->setAlpacaUdpPort(port, (caller != LOADCONFIG))) {
      return false;
    }
    break;
  }
  case CCAA_CMD_ALPP:
  {
    unsigned int port = 0;
    if (!isValidValue(newValue, port, 65535U, 1U)) {
      LOG_ERROR("setCmdProcessor", invalidValue << newValue);
      return false;
    }
    if (!theSetup->setAlpacaTcpPort(port, (caller != LOADCONFIG))) {
      return false;
    }
    break;
  }
  // Commands that have values in the configuration file but cannot be set 
  case CCAA_CMD_FW:      // Set FW not supported but stored in the CCAAConfig file for versioning 
  {
    if (caller == LOADCONFIG)
    { 
      return true;
    }
  }
  default:
  {
    LOG_ALERT("setCmdProcessor", "SET function not supported for: " << var);
    return false;
    break;
  }
  }

  if ((caller != LOADCONFIG) && (CCAACommands.at(var.c_str()).saveToConfig))
  {
    theSetup->setConfigUpdated();
  };
  return true;
}

