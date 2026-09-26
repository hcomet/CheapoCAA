// ******************************************************************
// CheapoCAA Web Server and TCP API 
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

#include <Arduino.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <WebAuthentication.h>
#include <Update.h>
#include "FS.h"
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <map>
//#include <esp_task_wdt.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAASetup.h"
#include "CCAAWebSrvr.h"
#include "CCAACommands.h"
#ifdef CCAA_ENABLE_HTTP_OTA
#include "CCAAesp32FOTA.hpp"
#endif

// **** Alpaca start

const char * ALPACA_CHEAPOCAA_DRIVER_VERSION = "0.1";
const char * ALPACA_DRIVER_INFO = "CheapoCAA - DIY astrophotography camera rotator. Copyright: 2026 \u00A9 HComet.";
const char * ALPACA_API_BLANK = "";
const char * ALPACA_API_URL = "/api/v1/rotator/0/";
const char * ALPACA_API_DECIMAL = "\"Value\":%d,";
const char * ALPACA_API_FLOAT = "\"Value\":%.4f,";
const char * ALPACA_API_BOOL = "\"Value\":%s,";
const char * ALPACA_API_STRING = "\"Value\":\"%s\",";
const char * ALPACA_API_DEVICESTATE = 
              "\"Value\":[{\"Name\":\"IsMoving\",\"Value\":%s},{\"Name\":\"MechanicalPosition\",\"Value\":%.4f},{\"Name\":\"Position\",\"Value\":%.4f}],";
const char * ALPACA_MANAGEMENT_API_DESCRIPTION = "\"Value\":{\"ServerName\":\"%s.local\",\"Manufacturer\":\"github.com/hcomet/CheapoCAA\","
                                                "\"ManufacturerVersion\":\"%s\",\"Location\":\"Canada\"}";
const char * ALPACA_MANAGEMENT_API_APIVERSIONS = "\"Value\":[%d]"; // Only one version so far
const char * ALPACA_MANAGEMENT_API_CONFIGUREDDEVICES =
              "\"Value\":[{\"DeviceName\":\"%s\",\"DeviceType\":\"Rotator\",\"DeviceNumber\":0,\"UniqueID\":\"%s\"}]";
bool alpacaConnected = false;
int alpacaServerTxNumber = 0;

/* ANSI-C code produced by gperf version 3.1 */
/* Command-line: gperf -t -n --output-file=alpacaCmd.cpp ascom_alpaca_api_commands_gperf.txt  */
/* Computed positions: -k'1,7,9' */

#if !((' ' == 32) && ('!' == 33) && ('"' == 34) && ('#' == 35) \
      && ('%' == 37) && ('&' == 38) && ('\'' == 39) && ('(' == 40) \
      && (')' == 41) && ('*' == 42) && ('+' == 43) && (',' == 44) \
      && ('-' == 45) && ('.' == 46) && ('/' == 47) && ('0' == 48) \
      && ('1' == 49) && ('2' == 50) && ('3' == 51) && ('4' == 52) \
      && ('5' == 53) && ('6' == 54) && ('7' == 55) && ('8' == 56) \
      && ('9' == 57) && (':' == 58) && (';' == 59) && ('<' == 60) \
      && ('=' == 61) && ('>' == 62) && ('?' == 63) && ('A' == 65) \
      && ('B' == 66) && ('C' == 67) && ('D' == 68) && ('E' == 69) \
      && ('F' == 70) && ('G' == 71) && ('H' == 72) && ('I' == 73) \
      && ('J' == 74) && ('K' == 75) && ('L' == 76) && ('M' == 77) \
      && ('N' == 78) && ('O' == 79) && ('P' == 80) && ('Q' == 81) \
      && ('R' == 82) && ('S' == 83) && ('T' == 84) && ('U' == 85) \
      && ('V' == 86) && ('W' == 87) && ('X' == 88) && ('Y' == 89) \
      && ('Z' == 90) && ('[' == 91) && ('\\' == 92) && (']' == 93) \
      && ('^' == 94) && ('_' == 95) && ('a' == 97) && ('b' == 98) \
      && ('c' == 99) && ('d' == 100) && ('e' == 101) && ('f' == 102) \
      && ('g' == 103) && ('h' == 104) && ('i' == 105) && ('j' == 106) \
      && ('k' == 107) && ('l' == 108) && ('m' == 109) && ('n' == 110) \
      && ('o' == 111) && ('p' == 112) && ('q' == 113) && ('r' == 114) \
      && ('s' == 115) && ('t' == 116) && ('u' == 117) && ('v' == 118) \
      && ('w' == 119) && ('x' == 120) && ('y' == 121) && ('z' == 122) \
      && ('{' == 123) && ('|' == 124) && ('}' == 125) && ('~' == 126))
/* The character set is not based on ISO-646.  */
#error "gperf generated tables don't work with this execution character set. Please report a bug to <bug-gperf@gnu.org>."
#endif

enum alpacaCommand {
ALPACA_CMD_CONFIGUREDDEVICES = 0,
ALPACA_CMD_DESCRIPTION,
ALPACA_CMD_APIVERSIONS,
ALPACA_CMD_ACTION,
ALPACA_CMD_COMMANDBLIND,
ALPACA_CMD_COMMANDBOOL,
ALPACA_CMD_COMMANDSTRING,
ALPACA_CMD_CONNECT,
ALPACA_CMD_CONNECTED,
ALPACA_CMD_CONNECTING,
ALPACA_CMD_DEVICESTATE,
ALPACA_CMD_DISCONNECT,
ALPACA_CMD_DRIVERINFO,
ALPACA_CMD_DRIVERVERSION,
ALPACA_CMD_INTERFACEVERSION,
ALPACA_CMD_NAME,
ALPACA_CMD_SUPPORTEDACTIONS,
ALPACA_CMD_CANREVERSE,
ALPACA_CMD_ISMOVING,
ALPACA_CMD_MECHANICALPOSITION,
ALPACA_CMD_POSITION,
ALPACA_CMD_REVERSE,
ALPACA_CMD_STEPSIZE,
ALPACA_CMD_TARGETPOSITION,
ALPACA_CMD_HALT,
ALPACA_CMD_MOVE,
ALPACA_CMD_MOVEABSOLUTE,
ALPACA_CMD_MOVEMECHANICAL,
ALPACA_CMD_SYNC
};

struct alpacaCmdMap { char * name;  // Alpaca command name
                      int number;   // Mapped command index number
                      int canGet;   // GET allowed
                      int canPut;   // Put allowed
                    };

#define TOTAL_KEYWORDS 29
#define MIN_WORD_LENGTH 4
#define MAX_WORD_LENGTH 18
#define MIN_HASH_VALUE 0
#define MAX_HASH_VALUE 60
/* maximum key range = 61, duplicates = 0 */

#ifdef __GNUC__
__inline
#else
#ifdef __cplusplus
inline
#endif
#endif
static unsigned int
hash (register const char *str, register size_t len)
{
  static unsigned char asso_values[] =
    {
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61,  0,  6,  5,
       5, 20, 30, 61,  1,  5,  3, 61, 25,  3,
      23, 20, 13,  5, 25, 13, 15,  0, 28, 30,
      61, 61, 61,  3, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61, 61, 61, 61,
      61, 61, 61, 61, 61, 61, 61
    };
  register unsigned int hval = 0;

  switch (len)
    {
      default:
        hval += asso_values[(unsigned char)str[8]];
      /*FALLTHROUGH*/
      case 8:
      case 7:
        hval += asso_values[(unsigned char)str[6]+1];
      /*FALLTHROUGH*/
      case 6:
      case 5:
      case 4:
      case 3:
      case 2:
      case 1:
        hval += asso_values[(unsigned char)str[0]];
        break;
    }
  return hval;
}

alpacaCmdMap *
findAlpacaCommand (register const char *str, register size_t len)
{
  static alpacaCmdMap wordlist[] =
    {
      {"action", ALPACA_CMD_ACTION, 0, 1},
      {"halt", ALPACA_CMD_HALT, 0, 1},
      {""},
      {"move", ALPACA_CMD_MOVE, 0, 1},
      {""},
      {"connect", ALPACA_CMD_CONNECT, 0, 1},
      {"mechanicalposition", ALPACA_CMD_MECHANICALPOSITION, 1, 0},
      {""},
      {"movemechanical", ALPACA_CMD_MOVEMECHANICAL, 0, 1},
      {""},
      {"connected", ALPACA_CMD_CONNECTED, 1, 1},
      {""}, {""},
      {"sync", ALPACA_CMD_SYNC, 0, 1},
      {""},
      {"description", ALPACA_CMD_DESCRIPTION, 1, 0}, 
      {"stepsize", ALPACA_CMD_STEPSIZE, 1, 0},
      {""},
      {"supportedactions", ALPACA_CMD_SUPPORTEDACTIONS, 1, 0}, // Currently no supported actions
      {""},
      {"devicestate", ALPACA_CMD_DEVICESTATE, 1, 0},
      {""}, {""},
      {"name", ALPACA_CMD_NAME, 1, 0},
      {""},
      {"ismoving", ALPACA_CMD_ISMOVING, 1, 0},
      {"position", ALPACA_CMD_POSITION, 1, 0},
      {""},
      {"connecting", ALPACA_CMD_CONNECTING, 1, 0},  
      {""},
      {"disconnect", ALPACA_CMD_DISCONNECT, 0, 1},
      {"interfaceversion", ALPACA_CMD_INTERFACEVERSION, 1, 0},
      {""},
      {"targetposition", ALPACA_CMD_TARGETPOSITION, 1, 0},
      {""},
      {"apiversions", ALPACA_CMD_APIVERSIONS, 1, 0}, 
      {""}, {""},
      {"driverinfo", ALPACA_CMD_DRIVERINFO, 1, 0},
      {""},
      {"commandstring", ALPACA_CMD_COMMANDSTRING, 0, 1},
      {""}, {""},
      {"moveabsolute", ALPACA_CMD_MOVEABSOLUTE, 0, 1},
      {""},
      {"commandbool", ALPACA_CMD_COMMANDBOOL, 0, 1},
      {""}, {""},
      {"canreverse", ALPACA_CMD_CANREVERSE, 1, 0},
      {""},
      {"commandblind", ALPACA_CMD_COMMANDBLIND, 0, 1},
      {""}, {""},
      {"configureddevices", ALPACA_CMD_CONFIGUREDDEVICES, 1, 0},
      {""},
      {"reverse", ALPACA_CMD_REVERSE, 1, 1},
      {""}, {""}, {""}, {""},
      {"driverversion", ALPACA_CMD_DRIVERVERSION, 1, 0}
    };

  if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
    {
      register unsigned int key = hash (str, len);

      if (key <= MAX_HASH_VALUE)
        {
          register const char *s = wordlist[key].name;

          if (*str == *s && !strcmp (str + 1, s + 1))
            return &wordlist[key];
        }
    }
  return nullptr;
}

bool isValidID(String str) {
    if (str.length() == 0) return false;
    
    // Check for negative
    if (str.charAt(0) == '-') return false; 

    for (int i = 0; i < str.length(); i++) {
        if (!isDigit(str.charAt(i))) {
            return false;
        }
    }
    return true;
}

bool isValidFloat(const String &str, float &value, float highRange = 0.0, float lowRange = 0.0) {
  String tempString = str;
  const char * testString;
  char * endOfString;
  float testValue;

  tempString.trim();
  testString = tempString.c_str();
  testValue = strtof(testString, &endOfString);
  LOG_DEBUG("isValidFloat", "str: " << str << " testValue: " << String(testValue));
  if (*endOfString == *testString ) {
    LOG_DEBUG("isValidFloat", "Bad: pointers are the same");
    return false;
  } else if (*endOfString != '\0') {
    LOG_DEBUG("isValidFloat", "Bad: endOfString not \\0");
    return false;
  }

  value = testValue;
  if (highRange != lowRange) {
    if ((testValue > highRange) || (testValue < lowRange)) {
      LOG_DEBUG("isValidFloat", "Value is out of range: " << String(testValue));
      return false;
    }
  }

  LOG_DEBUG("isValidFloat", "Value is good: " << String(testValue));
  return true;
}

void processAlpacaGetCommand(AsyncWebServerRequest *request, bool management = false) {
  String apiURL = request->url();
  int lastSlash = request->url().lastIndexOf("/");
  String getCommand = request->url().substring(lastSlash+1);
  int numberOfParams = request->params();
  String clientId = "";
  String clientTxId = "";
  String response = "";
  alpacaCmdMap * mappedGetCommand = findAlpacaCommand(getCommand.c_str(), getCommand.length());
  char respBuffer[256] = "";

  LOG_DEBUG("processAlpacaGetCommand","Possible GET command: " << getCommand);

  if (!management && !apiURL.substring(0,lastSlash+1).equals(ALPACA_API_URL)) {
    LOG_DEBUG("processAlpacaGetCommand", "Bad API URL: " << apiURL.substring(0,lastSlash+1) );
    request->send(400, "text/plain", "Bad API URL");
    return;
  }
  
  alpacaServerTxNumber++;

  if (mappedGetCommand == nullptr) {
    LOG_DEBUG("processAlpacaGetCommand", "Bad command: " << getCommand );
    request->send(400, "text/plain", "Bad command");
    return;
  }
  LOG_DEBUG("processAlpacaGetCommand","GET command found: " << mappedGetCommand->name << " with mapID: " << mappedGetCommand->number
            << " on URL: " << apiURL << " Parameter count: " << numberOfParams);

  if (!(bool)mappedGetCommand->canGet) {
    LOG_DEBUG("processAlpacaGetCommand", "Not a GET command: " << getCommand );
    request->send(400, "text/plain", "Not a GET command");
    return;
  }

  LOG_DEBUG("processAlpacaGetCommand", "Alpaca API Command: " << getCommand << " with: " << numberOfParams << " Parameters.");

  // If not a Management API call get Client parameters
  if (!management) {
    for (int i = 0; i < numberOfParams; i++) {
      LOG_DEBUG("processAlpacaGetCommand", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
      if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID"))) {
        clientTxId = request->getParam(i)->value();
        if (isValidID(clientTxId)) {
          response = String("\"ClientTransactionID\":") + clientTxId + String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber);
        } else {
          LOG_DEBUG("processAlpacaGetCommand", "Invalid ClientTransactionID: " << request->getParam("ClientTransactionID")->value() );
          request->send(400, "text/plain", "Invalid ClientTransactionID");
          return;
        } 
      } else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID"))) {
        clientId = request->getParam(i)->value();
      }
    }
  }

  if (!management && clientTxId.equals("")) {
    LOG_DEBUG("processAlpacaGetCommand", "Missing ClientTransactionID: " << getCommand );
    request->send(400, "text/plain", "Missing ClientTransactionID");
    return;
  }

  // Process Command

  switch (mappedGetCommand->number)
  {
    case ALPACA_CMD_CONFIGUREDDEVICES:
    {
      // Management response starts empty
      sprintf(respBuffer, ALPACA_MANAGEMENT_API_CONFIGUREDDEVICES, theSetup->getWiFiHostname(), theSetup->getDeviceId());
      break;
    }
    case ALPACA_CMD_DESCRIPTION:
    {
      if (management) {
        sprintf(respBuffer, ALPACA_MANAGEMENT_API_DESCRIPTION, theSetup->getWiFiHostname(), programVersion);
      } else {
        sprintf(respBuffer, ALPACA_API_STRING, ALPACA_DRIVER_INFO);
      }
      break;
    }
    case ALPACA_CMD_APIVERSIONS:
    {
      // Management only entry no comma
      sprintf(respBuffer, ALPACA_MANAGEMENT_API_APIVERSIONS, 1);  // Only version 1
      break;
    }
    case ALPACA_CMD_CONNECTED:
    {
      sprintf(respBuffer, ALPACA_API_BOOL, alpacaConnected ? "true": "false");
      break;
    }
    case ALPACA_CMD_CONNECTING:
    {
      // Always reply false since connect/disconnect are instantaneous
      sprintf(respBuffer, ALPACA_API_BOOL, "false");
      break;
    }
    case ALPACA_CMD_DEVICESTATE:
    {
      sprintf(respBuffer, ALPACA_API_DEVICESTATE, theRotator->getRotatorMoving() ? "true": "false", 
              theRotator->getRotatorAbsolutePosition(), theRotator->getRotatorPosition());
      break;
    }

    case ALPACA_CMD_DRIVERINFO:
    {
      sprintf(respBuffer, ALPACA_API_STRING, ALPACA_DRIVER_INFO);
      break;
    }
    case ALPACA_CMD_DRIVERVERSION:
    {
      sprintf(respBuffer, ALPACA_API_STRING, ALPACA_CHEAPOCAA_DRIVER_VERSION);
      break;
    }
    case ALPACA_CMD_INTERFACEVERSION:
    {
      sprintf(respBuffer, ALPACA_API_DECIMAL, 4);
      break;
    }
    case ALPACA_CMD_NAME:
    {
      sprintf(respBuffer, ALPACA_API_STRING, theSetup->getWiFiHostname());
      break;
    }
    case ALPACA_CMD_SUPPORTEDACTIONS:
    {
      strncpy(respBuffer, "\"Value\":[],", sizeof(respBuffer));
      break;
    }
    case ALPACA_CMD_CANREVERSE:
    {
      sprintf(respBuffer, ALPACA_API_BOOL, "true");
      break;
    }
    case ALPACA_CMD_ISMOVING:
    {
      sprintf(respBuffer, ALPACA_API_BOOL, theRotator->getRotatorMoving() ? "true": "false");
      break;
    }
    case ALPACA_CMD_MECHANICALPOSITION:
    {
      sprintf(respBuffer, ALPACA_API_FLOAT, theRotator->getRotatorAbsolutePosition());
      break;
    }
    case ALPACA_CMD_POSITION:
    {
      sprintf(respBuffer, ALPACA_API_FLOAT, theRotator->getRotatorPosition());
      break;
    }
    case ALPACA_CMD_REVERSE:
    {
      sprintf(respBuffer, ALPACA_API_BOOL, (bool)theRotator->getRotatorReverse() ? "true": "false");
      break;
    }
    case ALPACA_CMD_STEPSIZE:
    {
      sprintf(respBuffer, ALPACA_API_FLOAT, 360.0F/(float)theRotator->getRotatorStepsPerRotation());
      break;
    }
    case ALPACA_CMD_TARGETPOSITION:
    {
      sprintf(respBuffer, ALPACA_API_FLOAT, theRotator->getMoveToPosition());
      break;
    }
    default:
    {
      LOG_DEBUG("processAlpacaGetCommand", "Command not supported: " << getCommand );
      request->send(400, "text/plain", "Command not supported");
      return;
    }
  }

  // Add no error...
  response = String("{") + String(respBuffer) + response + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");

  LOG_DEBUG("processAlpacaGetCommand", "Response: " << response );

  request->send(200, "application/json", response);

}

void processAlpacaPutCommand(AsyncWebServerRequest *request) {
  String apiURL = request->url();
  int lastSlash = request->url().lastIndexOf("/");
  String putCommand = request->url().substring(lastSlash+1);
  int numberOfParams = request->args();
  String clientId = "";
  String clientTxId = "";
  String response = "";
  String errorNumber = "0";
  String errorMessage = "";
  alpacaCmdMap * mappedGetCommand = findAlpacaCommand(putCommand.c_str(), putCommand.length());

  LOG_DEBUG("processAlpacaPutCommand","Possible PUT command: " << putCommand);

  if (!apiURL.substring(0,lastSlash+1).equals(ALPACA_API_URL)) {
    LOG_DEBUG("processAlpacaPutCommand", "Bad API URL: " << apiURL.substring(0,lastSlash+1) );
    request->send(400, "text/plain", "Bad API URL");
    return;
  }
  
  alpacaServerTxNumber++;

  if (mappedGetCommand == nullptr) {
    LOG_DEBUG("processAlpacaPutCommand", "Bad command: " << putCommand );
    request->send(400, "text/plain", "Bad command");
    return;
  }
  LOG_DEBUG("processAlpacaPutCommand","GET command found: " << mappedGetCommand->name << " with mapID: " << mappedGetCommand->number
            << " on URL: " << apiURL << " Parameter count: " << numberOfParams);

  if (!(bool)mappedGetCommand->canPut) {
    LOG_DEBUG("processAlpacaPutCommand", "Not a PUT command: " << putCommand );
    request->send(400, "text/plain", "Not a PUT command");
    return;
  }

  LOG_DEBUG("processAlpacaPutCommand", "Alpaca API Command: " << putCommand << " with: " << numberOfParams << " Parameters.");

  
  for (int i = 0; i < numberOfParams; i++) {
    LOG_DEBUG("processAlpacaPutCommand", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
    if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID"))) {
      clientTxId = request->getParam(i)->value();
      if (isValidID(clientTxId)) {
        response = String("\"ClientTransactionID\":") + clientTxId + String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber);
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Invalid ClientTransactionID: " << clientTxId );
        request->send(400, "text/plain", "Invalid ClientTransactionID");
        return;
      } 
    } else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID"))) {
      clientId = request->getParam(i)->value();
    }
  }

  if (clientTxId.length() == 0) {
    LOG_DEBUG("processAlpacaPutCommand", "Missing ClientTransactionID: " << putCommand );
    request->send(400, "text/plain", "Missing ClientTransactionID");
    return;
  }

  // Process Command

  switch (mappedGetCommand->number)
  {
    case ALPACA_CMD_ACTION:
    case ALPACA_CMD_COMMANDBLIND:
    case ALPACA_CMD_COMMANDBOOL:
    case ALPACA_CMD_COMMANDSTRING:
    {
      LOG_DEBUG("processAlpacaPutCommand", "Unsupported command: " << putCommand);
      request->send(400, "text/plain", "Unsupported command");
      return;
      break;
    }
    case ALPACA_CMD_CONNECT:
    {
      alpacaConnected = true;
      break;
    }
    case ALPACA_CMD_CONNECTED:
    {
      if (request->hasParam("Connected", true)) {
        String value = request->getParam("Connected", true)->value();
        if (value.equals("True")) {
          alpacaConnected = true;
        } else if (value.equals("False")) {
          alpacaConnected = false;
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          request->send(400, "text/plain", "Bad parameter");
          return;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Connected - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      break;
    }
    case ALPACA_CMD_DISCONNECT:
    {
      alpacaConnected = false;
      break;
    }
    case ALPACA_CMD_REVERSE:
    {
      bool allOk = true;
      if (request->hasParam("Reverse", true)) {
        String value = request->getParam("Reverse", true)->value();
        if (value.equals("True")) {
          allOk = setCmdProcessor("RR","1", TCPAPI);
        } else if (value.equals("False")) {
          allOk = setCmdProcessor("RR","0", TCPAPI);
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          request->send(400, "text/plain", "Bad parameter");
          return;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Connected - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      if (!allOk) {
        request->send(500, "text/plain", "Reverse failure");
        return;
      }
      break;
    }
    case ALPACA_CMD_HALT:
    {
      if (!setCmdProcessor("RABM","0", TCPAPI)) {
        request->send(500, "text/plain", "Halt failure");
        return;
      }
      break;
    }
    case ALPACA_CMD_MOVE:
    {
      // use RABP, Move value plus current absolute position
      float moveAmount = 0.0F;
      bool allOk = true;
      if (request->hasParam("Position", true)) {
        String value = request->getParam("Position", true)->value();
        if (isValidFloat(value, moveAmount, 360.0F, -360.0F)) {
          if (moveAmount != 0.0F) {
            float currentPosition = theRotator->getRotatorAbsolutePosition();
            allOk = setCmdProcessor("RABP", String(moveAmount + currentPosition), TCPAPI);
          }
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          errorNumber = String("1025");
          errorMessage = String("Invalid parameter value: ") + value;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      if (!allOk) {
        request->send(500, "text/plain", "Move failure");
        return;
      }
      break;
    }
    case ALPACA_CMD_MOVEABSOLUTE:
    {
      // Same as RGTP (goto relative position)
      float moveAmount = 0.0F;
      bool allOk = true;
      if (request->hasParam("Position", true)) {
        String value = request->getParam("Position", true)->value();
        if (isValidFloat(value, moveAmount, 360.0F, -360.0F)) {
          allOk = setCmdProcessor("RGTP", value, TCPAPI);
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          errorNumber = String("1025");
          errorMessage = String("Invalid parameter value: ") + value;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      if (!allOk) {
        request->send(500, "text/plain", "MoveAbsolute failure");
        return;
      }
      break;
    }
    case ALPACA_CMD_MOVEMECHANICAL:
    {
      // Same as RABP (goto absolute position)
      float moveAmount = 0.0F;
      bool allOk = true;
      if (request->hasParam("Position", true)) {
        String value = request->getParam("Position", true)->value();
        if (isValidFloat(value, moveAmount, 360.0F, -360.0F)) {
          allOk = setCmdProcessor("RABP", value, TCPAPI);
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          errorNumber = String("1025");
          errorMessage = String("Invalid parameter value: ") + value;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      if (!allOk) {
        request->send(500, "text/plain", "MoveAbsolute failure");
        return;
      }
      break;
    }
    case ALPACA_CMD_SYNC:
    {
      // Same as RPOS (set position)
      float syncPosition = 0.0F;
      bool allOk = true;
      if (request->hasParam("Position", true)) {
        String value = request->getParam("Position", true)->value();
        if (isValidFloat(value, syncPosition, 360.0F, -360.0F)) {
          allOk = setCmdProcessor("RPOS", value, TCPAPI);
        } else {
          LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
          errorNumber = String("1025");
          errorMessage = String("Invalid parameter value: ") + value;
        }
      } else {
        LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
        request->send(400, "text/plain", "Missing parameter");
        return;
      }
      if (!allOk) {
        request->send(500, "text/plain", "Sync failure");
        return;
      }
      break;
    }
    default:
    {
      LOG_DEBUG("processAlpacaPutCommand", "Command not supported: " << putCommand );
      request->send(400, "text/plain", "Command not supported");
      return;
    }
  }

  // Add no error...
  response = String("{") + response + String(",\"ErrorNumber\":") + errorNumber + String(",\"ErrorMessage\":\"") +
              errorMessage + String("\"}");

  LOG_DEBUG("processAlpacaPutCommand", "Response: " << response );

  request->send(200, "application/json", response);

}

// **** Alpaca end


size_t content_len;
// Webserver and eventsource for messaging
AsyncWebServer * CCAAWebServer;
AsyncEventSource * CCAAEvents;
AsyncUDP * CCAAUDPServer;

AsyncWebServer * alpacaServer;

// Web based Firmware update 
#ifdef CCAA_ENABLE_HTTP_OTA
esp32FOTA * CCAAFota;
#endif
bool updateFirmwareNow = false;
char newFirmwareVersion[16] = "";

// TCP API service
AsyncServer * CCAATCPServer;

AsyncAuthenticationMiddleware * basicAuth;
const char* http_username = CCAA_DEFAULT_WEB_ID;
const char* http_password = CCAA_DEFAULT_WEB_PASSWORD;
String digestHash = generateDigestHash(http_username, http_password, "CheapoCAA");

const char* filelist = "%TMFL%";

const char* reboot =
"<head><title>reboot</title>"
"</head><body><h1>Reboot Device</h1></body>";

// Manual OTA Update support
// Print progress for manual OTA Update
void printProgress(size_t prg, size_t sz) {
    LOG_ALERT("OTA Update", "OTA progress: " << ((prg*100)/content_len));
}

// Manual OTA update handler
void handleDoOTAUpdate(AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) 
{
    
  if (!index){
    LOG_ALERT("handleDoOTAUpdate","Firmware Update");
    content_len = request->contentLength();
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
      Update.printError(Serial);
    }
  }

  if (Update.write(data, len) != len) {
    Update.printError(Serial);
  }

  if (final) {
    AsyncWebServerResponse *response = request->beginResponse(302, "text/plain", "Please wait while the device reboots");
    response->addHeader("Refresh", "20");  
    response->addHeader("Location", "/config");
    request->send(response);
    if (!Update.end(true)){
      Update.printError(Serial);
    } else {
      LOG_ALERT("handleDoOTAUpdate","Update complete");
      Serial.flush();
      ESP.restart();
    }
  }
}

// Handler for Web HTTP OTA update
#ifdef CCAA_ENABLE_HTTP_OTA
String handleDoHtmlFOTAUpdate(AsyncWebServerRequest *request )
{
  String response;
  // Set for update to happen out of band if Password matches
  const AsyncWebParameter* p = request->getParam("password", true);
  if (p->value().equals(String(theSetup->getPasswordHash()))) 
  {
    updateFirmwareNow = true;
    response = String("Update scheduled.");
    LOG_DEBUG("handleDoHtmlFOTAUpdate", "HTTP OTA Update scheduled.");
  } else {
    response = String("Password wrong.");
    LOG_DEBUG("handleDoHtmlFOTAUpdate", "HTTP OTA Failure: Wrong Password.");
  }

  return response;
}
#endif // CCAA_ENABLE_HTTP_OTA

// Page not found
void notFound(AsyncWebServerRequest *request) {

  request->send(404, "text/plain", "Not found");
}

// File upload handler
void handleDoFileUpload(AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) 
{
    class   file;
    const char* mode;
  

  if (!index){
    LOG_DEBUG("handleDoFileUpload","Upload file name: " << filename );
    LOG_DEBUG("handleDoFileUpload","Upload file size: " << request->contentLength() );
    LOG_DEBUG("handleDoFileUpload","Upload index: " << index );
    LOG_DEBUG("handleDoFileUpload","Upload len: " << len );
    LOG_DEBUG("handleDoFileUpload","Upload final: " << final );
    content_len = request->contentLength();
    LOG_DEBUG("handleDoFileUpload","Start file: ");

    mode = FILE_WRITE;
  } else {
    mode = FILE_APPEND;
  }

  File file = LittleFS.open("/" + filename, mode);
  if(!file){
    LOG_ERROR("handleDoFileUpload", "Failed to open file for writing: " << "/" + filename);
    return ;
  } 

  for (int i = 0; i < len; i++) {
    
    if ( file.write( (char) data[i] ) == 0) {
      LOG_ERROR("handleDoFileUpload", "Failed to write character to file");
      file.close();
      return;
    }

  }

  file.close();

  if (final) {
    AsyncWebServerResponse *response = request->beginResponse(200, "text/plain");
    response->addHeader("Server", "ESP Async Web Server");
    request->send(response);

    LOG_DEBUG("handleDoFileUpload","End file." );
  }
}



// File download processor
void processDownload(AsyncWebServerRequest *request ) {
  const AsyncWebParameter* p = request->getParam("file");

  LOG_DEBUG("processDownload", "p.name: " << p->name().c_str());
  LOG_DEBUG("processDownload", "p.value: " << p->value().c_str());
  request->send(LittleFS, p->value().c_str(), String(), true);
  
}

// File deletion processor
void processDelete(AsyncWebServerRequest *request ) {
  const AsyncWebParameter* p = request->getParam("file");

  LOG_DEBUG("processDelete", "p.name: " << p->name().c_str());
  LOG_DEBUG("processDelete", "p.value: " << p->value().c_str());

  LittleFS.remove(p->value().c_str());
}

String htmlEscape(const char* inputString) {
  String escapeString = String(inputString);

  escapeString.replace( "&", "&amp;");
  escapeString.replace( "%", "&percnt;");
  escapeString.replace( "\"", "&quot;");
  escapeString.replace( "'", "&#39;");
  escapeString.replace( "<", "&lt;");
  escapeString.replace( ">", "&gt;");
  escapeString.replace( "@", "&commat;");

  return escapeString;
}

String processor(const String &var) {
  String response = String();
  cmdResponse getResponse;
  int command;

  if (CCAACommands.count(var.c_str()) == 0)
  {
    LOG_DEBUG("processor", "Command not found: " << var);
    return response;
  }

  command = CCAACommands.at(var.c_str()).number;
  
  getResponse = getCmdProcessor( var );

  LOG_DEBUG("processor", "Process Command: " << var << " number " << command);

  switch (command)
  {
    case CCAA_CMD_TMFL: 
    {
      response = getResponse.response.c_str();
      break;
    }
    // => Check
    /* Check  -  Special mode values
    case CDC_CMD_DCM:
    case CDC_CMD_DCTM:
    case CDC_CMD_SPM: 
    case CDC_CMD_WS:
    case CDC_CMD_CPM0:
    case CDC_CMD_CPM1:
    case CDC_CMD_CPM2:
    case CDC_CMD_CPM3:
    case CDC_CMD_CPM4:
    case CDC_CMD_CPM5:
    {
      JsonDocument doc;
      
      String values = getResponse.units;
      int unitValue = getResponse.response.toInt();

      DeserializationError error = deserializeJson(doc, values);

      if (error) {
        LOG_ERROR("processor", "Deserialization error: " << error.c_str());
      } else {
        JsonArray unitText;
        if (command == CDC_CMD_WS)
        {
          unitText = doc["Source"];
        }
        else
        {
          unitText = doc["Mode"];
        }
        response = String( unitText[ unitValue ].as<const char*>());
      }

      break;
    }
    
    case CDC_CMD_WICON:
      {
        if (theSetup->getInWiFiAPMode()){
          response = String("/WiFiAPmode.png");
        } else  {
          response = getResponse.response.c_str();
        }
      }
      break;
*/ // Check
    default:
      response = htmlEscape(getResponse.response.c_str());
      response += getResponse.units;
      break;

  }

  return response;
}

String processClientRequest(uint8_t *data, size_t len) {
  String response = "";
  JsonDocument requestJson;

  DeserializationError err = deserializeJson(requestJson, data);
  if (err) {
    LOG_ERROR("processClientRequest", "Deserialization error: " << err.c_str());
    response = String("{\"RESULT\":-2}");
    return response;
  } 
  
  if (requestJson["GET"]) {
    JsonDocument responseJson;
    char responseBuffer[256] = "";
    String  getCommand = String(requestJson["GET"].as<String>());
    cmdResponse getResponse;

    getResponse = getCmdProcessor( getCommand );

    if (getResponse.response != String()) {
      responseJson[getCommand] = getResponse.response;
      responseJson["UNITS"] = getResponse.units;

      LOG_DEBUG("processClientRequest", "response: <"<< getResponse.response.length() << ">: " << getResponse.response);
      LOG_DEBUG("processClientRequest", "response: <"<< getResponse.units.length() << ">: " << getResponse.units);
      LOG_DEBUG("processClientRequest", "responseJson[\"" << getCommand << "\"]: "  << responseJson[getCommand].as<String>());
      LOG_DEBUG("processClientRequest", "responseJson[\"UNITS\"]: "  << responseJson["UNITS"].as<String>());
    
    } else {
      // Command not found
      responseJson["RESULT"] = -2;
    }

    if (serializeJson(responseJson, responseBuffer) == 0) {
      LOG_ERROR("processClientRequest", "Failed to serialize GET request for: " << getCommand);
      response = String("{\"RESULT\":-1}");
    } else {
      response = String(responseBuffer);
    }

    LOG_DEBUG("processClientRequest", "GET request: " << getCommand << " Response = " << response);
    
  } else if (requestJson["SET"]) {  
    JsonObject putCommand = requestJson["SET"];
    response = String("{\"RESULT\":-2}");
    for (JsonPair kv : putCommand) {
      LOG_DEBUG("processClientRequest", "Processing SET command: " << kv.key().c_str() << " value: " << kv.value().as<const char*>() );

      if (!setCmdProcessor(String(kv.key().c_str() ), String(kv.value().as<const char*>() ), TCPAPI)) {
        LOG_ERROR("processClientRequest", "SET command failure: " << kv.key().c_str() << " value: " << kv.value().as<const char*>() );
        response = String("{\"RESULT\":-2}");
      } else {
        response = String("{\"RESULT\":0}");
      }
      
    }

  }  else {
    response = String("{\"RESULT\":-2}");
  }  
  return response;
}

void handleTCPData(void *arg, AsyncClient *client, void *data, size_t len)
{
  String response = String();
  LOG_DEBUG("handleTCPData", "Data received from client: " << client->remoteIP().toString().c_str());
	LOG_DEBUG("handleTCPData", "<<" << String((uint8_t *)data, len) << ">>");
  
  if (( *(uint8_t *)data == '\003') || ( *(uint8_t *)data == '\004')) {
    LOG_ALERT("handleTCPData","Close connection request from client: " << client->remoteIP().toString());
    client->close();
  } else {
    response = processClientRequest( (uint8_t *)data, len);

    if (response.length() != 0) {
      response += String("\n");
      if (client->space() > strlen(response.c_str()) && client->canSend())
      {
        client->add(response.c_str(), strlen(response.c_str()));
        if (!client->send()) {
          LOG_ERROR("handleTCPData", "Error sending response to: " << client->remoteIP().toString());
        }
      }
    }
  }
}


static void handleTCPError(void *arg, AsyncClient *client, int8_t error)
{
	LOG_ERROR("handleTCPError", "Connection error: " << client->errorToString(error) << " from client: " << client->remoteIP().toString().c_str());
}

static void handleTCPDisconnect(void *arg, AsyncClient *client)
{
  LOG_ALERT("handleTCPDisconnect", "Client disconnected: " << client->remoteIP().toString().c_str());
}

static void handleTCPTimeOut(void *arg, AsyncClient *client, uint32_t time)
{
  LOG_ALERT("handleTCPTimeOut", "Client ACK timeout: " << client->remoteIP().toString().c_str());
}

void handleTCPClient(void *arg, AsyncClient *client)
{
	LOG_ALERT("handleTCPClient", "New client has been connected to TCP server, ip: " << client->remoteIP().toString());
	// register events
	client->onData(&handleTCPData, NULL);
	client->onError(&handleTCPError, NULL);
	client->onDisconnect(&handleTCPDisconnect, NULL);
	client->onTimeout(&handleTCPTimeOut, NULL);
}

String handleSetValuePost(AsyncWebServerRequest *request)
{
  String response = String();
  int args = request->args();
  char strBuf[512] = {};
  for (int i = 0; i < args; i++)
  {
    if (!setCmdProcessor(request->argName(i).c_str(), String(request->arg(i).c_str()), WEBAPI))
    {
      LOG_ERROR("handleSetValuePost", "SET command failure: " << request->argName(i).c_str() << " value: " << request->arg(i).c_str());
      return response;
    }
    sprintf(strBuf, "{\"%s\":\"%s\"}", request->argName(i).c_str(), request->arg(i).c_str());
    
    response += String(strBuf);
  }
  LOG_DEBUG("handleSetValuePost", "Response: " << response.c_str());
  return response;
}

String handleGetValue(AsyncWebServerRequest *request)
{
  String response = String();
  int args = request->args();
  char strBuf[512] = {};
  for (int i = 0; i < args; i++)
  {
    sprintf(strBuf, "{\"%s\":\"%s\"}", request->arg(i).c_str(), processor( request->arg(i) ).c_str());
    response += String(strBuf);
  }
  LOG_DEBUG("handleGetValue", "Response: " << response);
  return response;
}

bool alpacaDeviceConnecting = true;

// Handle Alpaca Management API
void handleAlpacaManagement(AsyncWebServerRequest *request) {
  String managementURL = request->url();
  int lastSlash = managementURL.lastIndexOf("/");
  String managementCommand = managementURL.substring(lastSlash+1);
  int numberOfParams = request->params();
  String clientId = "";
  String clientTxId = "";
  String response = "";

  LOG_DEBUG("handleAlpacaManagement", "Alpaca Management Command: " << managementCommand << " with: " << numberOfParams << " Parameters.");
  if (numberOfParams == 0) {
    clientId = String("1");
    clientTxId = String("1");
  } else {
    for (int i = 0; i < numberOfParams; i++) {
      LOG_DEBUG("handleAlpacaManagement", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
      if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID"))) {
        clientTxId = request->getParam(i)->value();
      } 
      else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID"))) {
        clientId = request->getParam(i)->value();
      }
    }
  }
  alpacaServerTxNumber++;
  if (managementCommand.equals("apiversions")) {
    response = String("{\"Value\":[1],\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }
  else if (managementCommand.equals("description")) {
    response = String("{\"Value\":{\"ServerName\":\"CheapoCAA.local\",\"Manufacturer\":\"HComet\",\"ManufacturerVersion\":\"0.01\",\"Location\":\"\"},\"ClientTransactionID\":")
                +clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }
  else if (managementCommand.equals("configureddevices")) {
    response = String("{\"Value\":[{\"DeviceName\":\"CheapoCAA\",\"DeviceType\":\"Rotator\",\"DeviceNumber\":0,\"UniqueID\":\"47\"}],\"ClientTransactionID\":")
                +clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }

  LOG_DEBUG("handleAlpacaManagement", "Send response: " << response);
  request->send(200, "application/json", response);
}

// Handle Alpaca API
void handleAlpacaGetAPI(AsyncWebServerRequest *request) {
  String apiURL = request->url();
  int lastSlash = apiURL.lastIndexOf("/");
  String apiCommand = apiURL.substring(lastSlash+1);
  int numberOfParams = request->params();
  String clientId = "";
  String clientTxId = "";
  String response = "";
  alpacaCmdMap * getCommand;

  if (!apiURL.substring(0,lastSlash+1).equals("/api/v1/rotator/0/")) {
    LOG_DEBUG("handleAlpacaGetAPI", "Bad API URL: " << apiURL.substring(0,lastSlash+1) );
    request->send(400, "text/plain", "oopppssss");
    return;
  }


  LOG_DEBUG("handleAlpacaGetAPI", "Alpaca API Command: " << apiCommand << " with: " << numberOfParams << " Parameters.");
  if (numberOfParams == 0) {
    clientId = String("1");
    clientTxId = String("1");
  } else {
    for (int i = 0; i < numberOfParams; i++) {
      LOG_DEBUG("handleAlpacaGetAPI", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
      if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID"))) {
        clientTxId = request->getParam(i)->value();
      } 
      else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID"))) {
        clientId = request->getParam(i)->value();
      }
    }
  }

  alpacaServerTxNumber++;

  getCommand = findAlpacaCommand(apiCommand.c_str(), apiCommand.length());
  LOG_DEBUG("handleAlpacaGetAPI","Found command: " << getCommand->name << " with value: " << getCommand->number );

  if (apiCommand.equals("interfaceversion")) {
    response = String("{\"Value\":4,\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }
  else if (apiCommand.equals("connecting")) {
    String connectingNow = alpacaDeviceConnecting ? "true" : "false";
    alpacaDeviceConnecting = !alpacaDeviceConnecting;
    response = String("{\"Value\":") +connectingNow + String(",\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }
  else if (apiCommand.equals("connected")) {
    response = String("{\"Value\":true,\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  }
  else if (apiCommand.equals("description")) {
    response = String("{\"Value\":\"CheapoCAA - DIY astrophotography camera rotator.\",\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
  } else {
    request->send(400, "text/plain", "oopppssss");
    return;
  }

  LOG_DEBUG("handleAlpacaGetAPI", "Send response: " << response);
  request->send(200, "application/json", response);
}


void handleAlpacaPutAPI(AsyncWebServerRequest *request) {
  String apiURL = request->url();
  int lastSlash = apiURL.lastIndexOf("/");
  String apiCommand = apiURL.substring(lastSlash+1);
  int numberOfParams = request->args();
  String clientId = "";
  String clientTxId = "";
  String response = "";

  if (!apiURL.substring(0,lastSlash+1).equals("/api/v1/rotator/0/")) {
    LOG_DEBUG("handleAlpacaPutAPI", "Bad API URL: " << apiURL.substring(0,lastSlash+1) );
    request->send(400, "text/plain", "oopppssss");
    return;
  }

  LOG_DEBUG("handleAlpacaPutAPI", "Alpaca API Command: " << apiCommand << " with: " << numberOfParams << " Parameters.");
  if (numberOfParams == 0) {
    clientId = String("1");
    clientTxId = String("1");
  } else {
    for (int i = 0; i < numberOfParams; i++) {
      LOG_DEBUG("handleAlpacaPutAPI", "Parameter: " << request->argName(i) << " with value: " << request->arg(i));
      if (request->argName(i).equalsIgnoreCase(String("ClientTransactionID"))) {
        clientTxId = request->arg(i);
      } 
      else if (request->argName(i).equalsIgnoreCase(String("ClientID"))) {
        clientId = request->arg(i);
      }
    }
  }

  if (apiCommand.equals("connected")) {
    response = String("{\"ClientTransactionID\":")+clientTxId+String(",\"ServerTransactionID\":")+String(alpacaServerTxNumber)
                + String(",\"ErrorNumber\":0,\"ErrorMessage\":\"\"}");
    alpacaDeviceConnecting = true;
  } else {
    request->send(400, "text/plain", "oopppssss");
    return;
  }

  LOG_DEBUG("handleAlpacaPutAPI", "Send response: " << response);
  request->send(200, "application/json", response);

}
/*
 * setup function
 */
void setupServers(void) {
  // Initialize HTTP OTA to check for FW update
  setupHttpOTA();
  // Cleanup HTTP OTA to free heap
  cleanupHttpOTA();

  // Create Web Server object and set up Authentication
  CCAAWebServer = new AsyncWebServer(CCAA_DEFAULT_WEBSRVR_PORT);
  alpacaServer = new AsyncWebServer(CCAA_DEFAULT_ALPACA_SERVER_PORT);
  CCAAEvents = new AsyncEventSource("/events");
  
  // Add Alpaca API handlers
  // Management API
  alpacaServer->on("/management/*", HTTP_GET, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("setupServers", "Alpaca Management API: " << request->url());
    processAlpacaGetCommand(request, true);
  });

  alpacaServer->on("/api/*", HTTP_GET, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("setupServers", "Alpaca GET API: " << request->url());
    processAlpacaGetCommand(request);
  });
  
  alpacaServer->on("/api/*", HTTP_PUT, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("setupServers", "Alpaca Put API: " << request->url());
    processAlpacaPutCommand(request);
  });

  alpacaServer->begin();

  basicAuth = new AsyncAuthenticationMiddleware();
  basicAuth->setUsername(CCAA_DEFAULT_WEB_ID);
  //basicAuth->setPassword(http_password);
  basicAuth->setRealm(CCAA_DEFAULT_WEB_REALM);
  basicAuth->setPasswordHash(theSetup->getPasswordHash());
  basicAuth->setAuthFailureMessage("Authentication Failed");
  basicAuth->setAuthType(AsyncAuthType::AUTH_DIGEST);
  //basicAuth->generateHash();
  CCAAWebServer->addMiddleware(basicAuth);
  CCAAEvents->addMiddleware(basicAuth);

  // Create TCP Server object for TCP API
  CCAATCPServer = new AsyncServer(CCAA_DEFAULT_TCP_SERVER_PORT);

  // Create UDP Server object to handle Alpaca discovery
  CCAAUDPServer = new AsyncUDP();
  if (CCAAUDPServer->listen(CCAA_DEFAULT_ALPACA_DISCOVERY_PORT)) 
  {
    CCAAUDPServer->onPacket([](AsyncUDPPacket packet){
      IPAddress alpacaClientIP = packet.remoteIP();
      AsyncUDPMessage response(CCAA_DEFAULT_ALPACA_UDP_PACKET_SIZE);
      int bytes = 0;
      LOG_DEBUG("setupServers", "onPacket: Received from IP: " << alpacaClientIP.toString() << " <" << packet.readString() << ">.");
      response.flush();
      response.printf("{\"AlpacaPort\":%d}", CCAA_DEFAULT_ALPACA_SERVER_PORT);
      bytes = packet.send(response);
      LOG_DEBUG("setupServers", "onPacket: Sent: " << bytes );
    });
  }

  // TCP Server Handlers
  CCAATCPServer->onClient(&handleTCPClient, CCAATCPServer);
  CCAATCPServer->begin();
  
  // Webserver Handlers
  CCAAWebServer->on("/cheapoStyle.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/cheapoStyle.css", "text/css");
  });

  CCAAWebServer->on("/control", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/control.html", "text/html", false, processor);
  });

  // javascript 
  CCAAWebServer->on("/cheapoJS.js", HTTP_GET, [](AsyncWebServerRequest *request) {
   request->send(LittleFS, "/cheapoJS.js", "text/javascript");
  });
  
  CCAAWebServer->on("/controlJS.js", HTTP_GET, [](AsyncWebServerRequest *request) {
   request->send(LittleFS, "/controlJS.js", "text/javascript");
  });

  CCAAWebServer->on("/configJS.js", HTTP_GET, [](AsyncWebServerRequest *request) {
   request->send(LittleFS, "/configJS.js", "text/javascript");
  });

  CCAAWebServer->on("/filemgmtJS.js", HTTP_GET, [](AsyncWebServerRequest *request) {
   request->send(LittleFS, "/filemgmtJS.js", "text/javascript");
  });

  // rotator control is default page
  CCAAWebServer->on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
   request->send(LittleFS, "/control.html", "text/html", false, processor);
  });

  // Rotator configuration 
  CCAAWebServer->on("/config", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/config.html",  "text/html", false, processor);
  });

  // File management
  CCAAWebServer->on("/listFiles", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/listfiles.html", String(), false, processor);
  });

  // File list needs to be chunked
  CCAAWebServer->on("/filelist", HTTP_GET, [](AsyncWebServerRequest *request) {
    String fileListResponse = processor("TMFL");
    AsyncWebServerResponse *response = request->beginChunkedResponse("text/plain", [fileListResponse](uint8_t *buffer, size_t maxLen, size_t index) -> size_t {
      unsigned int fileListLength = fileListResponse.length();
      if (index >= fileListLength) {
        return 0; // No more data to send
      }

      const int bytesToSend = min( (size_t)1024, min(maxLen, (fileListLength - index)));
      memcpy(buffer, fileListResponse.c_str() + index, bytesToSend);

      return bytesToSend;

    });
      request->send(response);
  });

  CCAAWebServer->on("/WiFiAPmode.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/WiFiAPmode.png", "image/png");
  });

  CCAAWebServer->on("/logout.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/logout.png", "image/png");
  });

  CCAAWebServer->on("/cheapo.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/cheapo.png", "image/png");
  });

  CCAAWebServer->on("/favicon.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/favicon.png", "image/png");
  });

  CCAAWebServer->on("/download", HTTP_GET, [](AsyncWebServerRequest *request) {
    processDownload(request);
  });

  CCAAWebServer->on("/delete", HTTP_GET, [](AsyncWebServerRequest *request) {
    processDelete(request);
    request->send(200, "text/html", filelist, processor);
  });

  CCAAWebServer->on("/reboot", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/html", reboot);
    ESP.restart();
  });

  CCAAWebServer->on("/logout", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(401);
    LOG_ALERT("setupServers", "Logout web client");
  });

  // Handling the Firmware Manual File OTA Update
  CCAAWebServer->on("/update", HTTP_POST, [](AsyncWebServerRequest *request) {
  },
    [](AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) {
      handleDoOTAUpdate(request, filename, index, data, len, final);
    }
  );

  // Handling the Firmware Web HTML OTA Update
  #ifdef CCAA_ENABLE_HTTP_OTA
  CCAAWebServer->on("/updatehtml", HTTP_POST, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", handleDoHtmlFOTAUpdate(request));
    }
  );   
  #endif   // CCAA_ENABLE_HTTP_OTA                                                                          


  #ifdef ESP32
  Update.onProgress(printProgress);
  #endif

  // Handle file uploads
  CCAAWebServer->on("/upload", HTTP_POST, [](AsyncWebServerRequest *request) {
  },
    [](AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) {
      handleDoFileUpload(request, filename, index, data, len, final);
    }
  );

  // Handle SET commands sent via HTTP_POST
  CCAAWebServer->on("/setvalue", HTTP_POST, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", handleSetValuePost(request));
    } 
  );

  // Handle GET commands sent via HTTP_GET
  CCAAWebServer->on("/getvalue", HTTP_POST, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", handleGetValue(request));
    } 
  );

  // Handle SET Password
  CCAAWebServer->on("/setpassword", HTTP_POST, [](AsyncWebServerRequest *request) {
    if ((request->hasParam("newpassword", true)) && (request->hasParam("oldpassword", true))) {
      const AsyncWebParameter* nP = request->getParam("newpassword", true);
      const AsyncWebParameter* oP = request->getParam("oldpassword", true);
      if (oP->value().equals(String(theSetup->getPasswordHash()))) 
      {
        theSetup->setPasswordHash(nP->value().c_str());
        basicAuth->setPasswordHash(theSetup->getPasswordHash());
        LOG_DEBUG("/setpassword", "Parameter: " << nP->value().c_str() << ":" << oP->value().c_str());
        request->send(200, "text/plain", "Password set");
      } else {
        LOG_ERROR("/setpassword", "Old password wrong: " << oP->value() << " vs " << theSetup->getPasswordHash());
        request->send(200, "text/plain", "Password not set");
      }
    } else {
      LOG_ERROR("/setpassword", "No newpassword parameter.");
      request->send(200, "text/plain", "Password not set");
    }
  });

  // Handle Save Positions file and allow fetching
  CCAAWebServer->on("/CCAASaved.json", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/CCAASaved.json", "text/html");
  });

    // Handle Saved Positions update
  CCAAWebServer->on("/setsavedpos", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (request->hasParam("savedpos", true)) {
      const AsyncWebParameter* p = request->getParam("savedpos", true);
      if (!theSetup->saveSavedPositions(p->value())) {
        LOG_ERROR("/setsavedpos", "Failed to save saved positions.");
        request->send(200, "text/plain", "Saved positions not set");
      } else {
        LOG_DEBUG("/setsavedpos", "Parameter: " << p->value().c_str());
        request->send(200, "text/plain", "Saved positions set");
      }
    } else {
      LOG_ERROR("/setsavedpos", "No saved positions parameter.");
      request->send(200, "text/plain", "Saved positions not set");
    }
  });

  // Handle WiFi configuration
  // Allow fetching of WiFi configuration file
  CCAAWebServer->on("/CCAAWiFi.json", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/CCAAWiFi.json", "text/html");
  });

  // Handle WiFi update
  CCAAWebServer->on("/setwifi", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (request->hasParam("wifi", true)) {
      const AsyncWebParameter* p = request->getParam("wifi", true);
      if (!theSetup->saveWiFiConfig(p->value())) {
        LOG_ERROR("/setwifi", "Failed to save wifi configuration.");
        request->send(200, "text/plain", "Wifi not set");
      } else {
        LOG_DEBUG("/setwifi", "Parameter: " << p->value().c_str());
        request->send(200, "text/plain", "Wifi set");
      }
    } else {
      LOG_ERROR("/setwifi", "No wifi parameter.");
      request->send(200, "text/plain", "Wifi not set");
    }
  });

  CCAAWebServer->onNotFound([](AsyncWebServerRequest *request){request->send(404);});

  CCAAEvents->onConnect([](AsyncEventSourceClient *client) {
    LOG_INFO("CCAAEvents","SSE Client connected! ID: " << client->lastId());
    client->send("Perform HTTP OTA", NULL, millis(), 1000);
  });

  CCAAEvents->onDisconnect([](AsyncEventSourceClient *client) {
    LOG_INFO("CCAAEvents", "SSE Client disconnected! ID: " << client->lastId());
  });
  
  CCAAWebServer->addHandler(CCAAEvents);



  CCAAWebServer->begin();

}


// Web HTTP based OTA Functions

const char* httpFirmwareUpdateAvailable(void) {
  return newFirmwareVersion;
}

#ifdef CCAA_ENABLE_HTTP_OTA
// Progress callback
void CCAAFotaProgressCB(size_t progress, size_t size) {
  int percentDone = (progress*100)/size;
  if ((percentDone%5)==0) {
    CCAAEvents->send(String(percentDone), "progress", millis());
    LOG_ALERT("CCAAFotaProgressCB", "OTA progress: " << percentDone);
    //esp_task_wdt_reset();
  }
}

// Partition Update Finished callback
void CCAAFotaFinishedCB(int partition, bool needs_restart) {
  String message;
  message = String("Update complete for " + 
    String(partition==U_SPIFFS ? "data" : "firmware") + " partition" +
    String(needs_restart ? ". Wait for Reboot." : "."));
  CCAAEvents->send( message, "message", millis());
  LOG_ALERT("CCAAFotaFinishedCB", "OTA Update complete for partition: " << partition << " Restart: " << needs_restart);
  if (needs_restart) {
    CCAAEvents->send( "Refresh", "reboot", millis());
    sleep(1);
    ESP.restart();
  }
}

// Error Callback
void CCAAFotaCheckErrorCB(int partition, int errorCode) {
  String message = String("Error: Update failure for " + String(partition==U_SPIFFS ? "data" : "firmware") + " partition.");
  LOG_ALERT("CCAAFotaCheckErrorCB", message.c_str() << " Error: " << errorCode);
  CCAAEvents->send( message, "error", millis());

}

void CCAAFotaUpdateErrorCB(int partition) {
  String message = String("Error: Update failure for " + String(partition==U_SPIFFS ? "data" : "firmware") + " partition.");
  LOG_ALERT("CCAAFotaErrorCB", message.c_str());
  CCAAEvents->send( message, "error", millis());
}
#endif // CCAA_ENABLE_HTTP_OTA

// Set up HTTP OTA update for firmware
//
void setupHttpOTA() {
#ifdef CCAA_ENABLE_HTTP_OTA
  String CCAAFotaID = String(String(programName) + "." + ESP.getChipModel());
  LOG_ALERT("setupHttpOTA", "Setting up HTTP-FOTA for: " << CCAAFotaID);
  CCAAFota = new esp32FOTA( CCAAFotaID.c_str(), programVersion, false);
  
  // Set up the root CA for HTTPS
  File file = LittleFS.open(CCAA_HTTP_OTA_ROOT_CA_FILE, "r");
  if (!file)
  {
    const char* root_ca = WEB_OTA_ROOT_CA;
    LOG_DEBUG("setupHttpOTA", "No Root CA file found: " << CCAA_HTTP_OTA_ROOT_CA_FILE << " Using default.");
    CryptoMemAsset  *MyRootCA = new CryptoMemAsset("Root CA", root_ca, strlen(root_ca)+1 );
    CCAAFota->setRootCA( MyRootCA );
  } else {
    file.close();
    LOG_ALERT("setupHttpOTA", "Root CA file found: " << CCAA_HTTP_OTA_ROOT_CA_FILE << " Using it instead of default.");
    CryptoFileAsset *MyRootCA =  new CryptoFileAsset(CCAA_HTTP_OTA_ROOT_CA_FILE, &LittleFS);
    CCAAFota->setRootCA( MyRootCA );  
  }
  
  CCAAFota->setManifestURL( theSetup->getHttpOTAURL() );
  CCAAFota->setCertFileSystem(nullptr);
      
  CCAAFota->setProgressCb( CCAAFotaProgressCB );
  CCAAFota->setUpdateFinishedCb( CCAAFotaFinishedCB );
  CCAAFota->setUpdateBeginFailCb(CCAAFotaUpdateErrorCB);
  CCAAFota->setUpdateCheckFailCb(CCAAFotaCheckErrorCB);

  memset(newFirmwareVersion, '\0', sizeof(newFirmwareVersion));
  if (CCAAFota->execHTTPcheck())
  {
    CCAAFota->getPayloadVersion(newFirmwareVersion);
    LOG_ALERT("setupHttpOTA", "New version available: " << newFirmwareVersion);
  } else {
    LOG_DEBUG("setupHttpOTA", "NO new version available");
    strlcpy(newFirmwareVersion, CCAA_NO_FW_UPDATE_RESPONSE, sizeof(newFirmwareVersion));
  }
#else // CCAA_ENABLE_HTTP_OTA
  LOG_ALERT("setupHttpOTA", "Support for HTTP OTA not enabled.");
  memset(newFirmwareVersion, '\0', sizeof(newFirmwareVersion));
  strlcpy(newFirmwareVersion, CCAA_NO_FW_UPDATE_RESPONSE, sizeof(newFirmwareVersion));
#endif // CCAA_ENABLE_HTTP_OTA
}

void cleanupHttpOTA() {
#ifdef CCAA_ENABLE_HTTP_OTA
  if (CCAAFota) {
    delete CCAAFota;
    CCAAFota = nullptr;
    LOG_DEBUG("cleanupHttpOTA", "HTTP OTA object deleted.");
  }
#endif // CCAA_ENABLE_HTTP_OTA
}

void updateFirmware(void) {
#ifdef CCAA_ENABLE_HTTP_OTA
  if (updateFirmwareNow) 
  {
    bool continueUpdate = true;
    bool updateFWPartition = false;
    bool updateDataPartition = false;
    updateFirmwareNow = false;
    LOG_ALERT("updateFirmware", "Do HTML OTA.");

    setupHttpOTA();
    updateFWPartition = (CCAAFota->getFirmwareURL()[0] != '\0');
    updateDataPartition = (CCAAFota->getFlashFS_URL()[0] != '\0');

    CCAAEvents->send(String((updateDataPartition)?"The data and firmware partitions will be updated.":"The firmware partition will be updated."), "message", millis());
    if (updateDataPartition)
    {
      CCAAEvents->send("Backup data partition configuration files.", "status", millis());
      if (!theSetup->backupConfig()) {
        LOG_ERROR("updateFirmware", "Backup configuration files failed.");
        CCAAEvents->send("Error: Data partition backup failed.", "error", millis());
        continueUpdate = false;
      } else {
        CCAAEvents->send("Updating data partition. ", "status", millis());
        if (!CCAAFota->execSPIFFSOTA()) {
          LOG_ERROR("updateFirmware", "Data partition update failure.");
          CCAAEvents->send("Error: Data partition update failed.", "error", millis());
          continueUpdate = false;
        } else {
          if (!theSetup->restoreConfig()) {
            LOG_ERROR("updateFirmware", "Restore configs failed.");
            CCAAEvents->send("Error: Restore data partition configuration files failed.", "error", millis());
            continueUpdate = false;
          }
        }
      }
    }
    if (continueUpdate && updateFWPartition) {
      CCAAEvents->send("0", "progress", millis());
      CCAAEvents->send("Updating firmware partition. ", "status", millis());
      if (!CCAAFota->execOTA(U_FLASH, true)) {
        LOG_ERROR("updateFirmware", "Firmware partition update failure.");
        CCAAEvents->send("Error: Firmware update failed.", "error", millis());
        continueUpdate = false;
      }
    } 
    if (!continueUpdate) {
      LOG_ERROR("updateFirmware","HTTP OTA Failure.");
      CCAAEvents->send("Update failed, rebooting. Refresh browser when ready.", "message", millis());
      CCAAEvents->send( "Wait", "reboot", millis());
      sleep(1);
      ESP.restart();
    }

  }
#endif // CCAA_ENABLE_HTTP_OTA
}