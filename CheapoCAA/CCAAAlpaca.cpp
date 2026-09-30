// ******************************************************************
// CheapoCAA Ascom Alpaca API for Rotator
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

#include <AsyncUDP.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAASetup.h"
#include "CCAAWebSrvr.h"
#include "CCAACommands.h"
#include "CCAAAlpaca.h"

AsyncWebServer *alpacaServer = nullptr;
AsyncUDP *CCAAUDPServer = nullptr;

const int ALPACA_CHEAPOCAA_DEVICE_NUMBER = 0;
const char *ALPACA_CHEAPOCAA_DRIVER_VERSION = "0.1";
const char *ALPACA_DRIVER_INFO = "CheapoCAA - DIY astrophotography camera rotator. Copyright: 2026 \u00A9 HComet.";
const char *ALPACA_API_URL = "/api/v1/rotator/0/";
bool alpacaConnected = false;
int alpacaServerTxNumber = 0;

/* ANSI-C code produced by gperf version 3.1 */
/* Command-line: gperf -t -n --output-file=alpacaCmd.cpp ascom_alpaca_api_commands_gperf.txt  */
/* Computed positions: -k'1,7,9' */

#if !((' ' == 32) && ('!' == 33) && ('"' == 34) && ('#' == 35) && ('%' == 37) && ('&' == 38) && ('\'' == 39) && ('(' == 40) && (')' == 41) && ('*' == 42) && ('+' == 43) && (',' == 44) && ('-' == 45) && ('.' == 46) && ('/' == 47) && ('0' == 48) && ('1' == 49) && ('2' == 50) && ('3' == 51) && ('4' == 52) && ('5' == 53) && ('6' == 54) && ('7' == 55) && ('8' == 56) && ('9' == 57) && (':' == 58) && (';' == 59) && ('<' == 60) && ('=' == 61) && ('>' == 62) && ('?' == 63) && ('A' == 65) && ('B' == 66) && ('C' == 67) && ('D' == 68) && ('E' == 69) && ('F' == 70) && ('G' == 71) && ('H' == 72) && ('I' == 73) && ('J' == 74) && ('K' == 75) && ('L' == 76) && ('M' == 77) && ('N' == 78) && ('O' == 79) && ('P' == 80) && ('Q' == 81) && ('R' == 82) && ('S' == 83) && ('T' == 84) && ('U' == 85) && ('V' == 86) && ('W' == 87) && ('X' == 88) && ('Y' == 89) && ('Z' == 90) && ('[' == 91) && ('\\' == 92) && (']' == 93) && ('^' == 94) && ('_' == 95) && ('a' == 97) && ('b' == 98) && ('c' == 99) && ('d' == 100) && ('e' == 101) && ('f' == 102) && ('g' == 103) && ('h' == 104) && ('i' == 105) && ('j' == 106) && ('k' == 107) && ('l' == 108) && ('m' == 109) && ('n' == 110) && ('o' == 111) && ('p' == 112) && ('q' == 113) && ('r' == 114) && ('s' == 115) && ('t' == 116) && ('u' == 117) && ('v' == 118) && ('w' == 119) && ('x' == 120) && ('y' == 121) && ('z' == 122) && ('{' == 123) && ('|' == 124) && ('}' == 125) && ('~' == 126))
/* The character set is not based on ISO-646.  */
#error "gperf generated tables don't work with this execution character set. Please report a bug to <bug-gperf@gnu.org>."
#endif

enum alpacaCommand
{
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

struct alpacaCmdMap
{
  char *name; // Alpaca command name
  int number; // Mapped command index number
  int canGet; // GET allowed
  int canPut; // Put allowed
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
    hash(register const char *str, register size_t len)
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
          61, 61, 61, 61, 61, 61, 61, 0, 6, 5,
          5, 20, 30, 61, 1, 5, 3, 61, 25, 3,
          23, 20, 13, 5, 25, 13, 15, 0, 28, 30,
          61, 61, 61, 3, 61, 61, 61, 61, 61, 61,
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
          61, 61, 61, 61, 61, 61, 61};
  register unsigned int hval = 0;

  switch (len)
  {
  default:
    hval += asso_values[(unsigned char)str[8]];
  /*FALLTHROUGH*/
  case 8:
  case 7:
    hval += asso_values[(unsigned char)str[6] + 1];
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
findAlpacaCommand(register const char *str, register size_t len)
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
          {""},
          {""},
          {"sync", ALPACA_CMD_SYNC, 0, 1},
          {""},
          {"description", ALPACA_CMD_DESCRIPTION, 1, 0},
          {"stepsize", ALPACA_CMD_STEPSIZE, 1, 0},
          {""},
          {"supportedactions", ALPACA_CMD_SUPPORTEDACTIONS, 1, 0}, // Currently no supported actions
          {""},
          {"devicestate", ALPACA_CMD_DEVICESTATE, 1, 0},
          {""},
          {""},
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
          {""},
          {""},
          {"driverinfo", ALPACA_CMD_DRIVERINFO, 1, 0},
          {""},
          {"commandstring", ALPACA_CMD_COMMANDSTRING, 0, 1},
          {""},
          {""},
          {"moveabsolute", ALPACA_CMD_MOVEABSOLUTE, 0, 1},
          {""},
          {"commandbool", ALPACA_CMD_COMMANDBOOL, 0, 1},
          {""},
          {""},
          {"canreverse", ALPACA_CMD_CANREVERSE, 1, 0},
          {""},
          {"commandblind", ALPACA_CMD_COMMANDBLIND, 0, 1},
          {""},
          {""},
          {"configureddevices", ALPACA_CMD_CONFIGUREDDEVICES, 1, 0},
          {""},
          {"reverse", ALPACA_CMD_REVERSE, 1, 1},
          {""},
          {""},
          {""},
          {""},
          {"driverversion", ALPACA_CMD_DRIVERVERSION, 1, 0}};

  if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
  {
    register unsigned int key = hash(str, len);

    if (key <= MAX_HASH_VALUE)
    {
      register const char *s = wordlist[key].name;

      if (*str == *s && !strcmp(str + 1, s + 1))
        return &wordlist[key];
    }
  }
  return nullptr;
}

bool isValidID(String str)
{
  if (str.length() == 0)
    return false;

  // Check for negative
  if (str.charAt(0) == '-')
    return false;

  for (int i = 0; i < str.length(); i++)
  {
    if (!isDigit(str.charAt(i)))
    {
      return false;
    }
  }
  return true;
}

bool isValidFloat(const String &str, float &value, float highRange = 0.0, float lowRange = 0.0)
{
  String tempString = str;
  const char *testString;
  char *endOfString;
  float testValue;

  tempString.trim();
  testString = tempString.c_str();
  testValue = strtof(testString, &endOfString);
  LOG_DEBUG("isValidFloat", "str: " << str << " testValue: " << String(testValue));
  if (*endOfString == *testString)
  {
    LOG_DEBUG("isValidFloat", "Bad: pointers are the same");
    return false;
  }
  else if (*endOfString != '\0')
  {
    LOG_DEBUG("isValidFloat", "Bad: endOfString not \\0");
    return false;
  }

  value = testValue;
  if (highRange != lowRange)
  {
    if ((testValue > highRange) || (testValue < lowRange))
    {
      LOG_DEBUG("isValidFloat", "Value is out of range: " << String(testValue));
      return false;
    }
  }

  LOG_DEBUG("isValidFloat", "Value is good: " << String(testValue));
  return true;
}

void processAlpacaGetCommand(AsyncWebServerRequest *request, bool management = false)
{
  String apiURL = request->url();
  int lastSlash = request->url().lastIndexOf("/");
  String getCommand = request->url().substring(lastSlash + 1);
  int numberOfParams = request->params();
  String clientId = "";
  String clientTxId = "";
  JsonDocument responseJson;
  char responseBuffer[256] = "";
  alpacaCmdMap *mappedGetCommand = findAlpacaCommand(getCommand.c_str(), getCommand.length());

  LOG_DEBUG("processAlpacaGetCommand", "Possible GET command: " << getCommand);

  if (!management && !apiURL.substring(0, lastSlash + 1).equals(ALPACA_API_URL))
  {
    LOG_DEBUG("processAlpacaGetCommand", "Bad API URL: " << apiURL.substring(0, lastSlash + 1));
    request->send(400, "text/plain", "Bad API URL");
    return;
  }

  alpacaServerTxNumber++;

  if (mappedGetCommand == nullptr)
  {
    LOG_DEBUG("processAlpacaGetCommand", "Bad command: " << getCommand);
    request->send(400, "text/plain", "Bad command");
    return;
  }
  LOG_DEBUG("processAlpacaGetCommand", "GET command found: " << mappedGetCommand->name << " with mapID: " << mappedGetCommand->number
                                                             << " on URL: " << apiURL << " Parameter count: " << numberOfParams);

  if (!(bool)mappedGetCommand->canGet)
  {
    LOG_DEBUG("processAlpacaGetCommand", "Not a GET command: " << getCommand);
    request->send(400, "text/plain", "Not a GET command");
    return;
  }

  LOG_DEBUG("processAlpacaGetCommand", "Alpaca API Command: " << getCommand << " with: " << numberOfParams << " Parameters.");

  // If not a Management API call get Client parameters
  if (!management)
  {
    for (int i = 0; i < numberOfParams; i++)
    {
      LOG_DEBUG("processAlpacaGetCommand", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
      if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID")))
      {
        clientTxId = request->getParam(i)->value();
        if (isValidID(clientTxId))
        {
          responseJson["ClientTransactionID"] = clientTxId.toInt();
          responseJson["ServerTransactionID"] = alpacaServerTxNumber;
        }
        else
        {
          LOG_DEBUG("processAlpacaGetCommand", "Invalid ClientTransactionID: " << request->getParam("ClientTransactionID")->value());
          request->send(400, "text/plain", "Invalid ClientTransactionID");
          return;
        }
      }
      else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID")))
      {
        clientId = request->getParam(i)->value();
      }
    }
  }

  if (!management && clientTxId.equals(""))
  {
    LOG_DEBUG("processAlpacaGetCommand", "Missing ClientTransactionID: " << getCommand);
    request->send(400, "text/plain", "Missing ClientTransactionID");
    return;
  }

  // Process Command

  switch (mappedGetCommand->number)
  {
  case ALPACA_CMD_CONFIGUREDDEVICES:
  {
    // Management API
    JsonObject deviceJson = responseJson["Value"].add<JsonObject>();
    deviceJson["DeviceName"] = theSetup->getWiFiHostname();
    deviceJson["DeviceType"] = "Rotator";
    deviceJson["DeviceNumber"] = ALPACA_CHEAPOCAA_DEVICE_NUMBER;
    deviceJson["UniqueID"] = theSetup->getDeviceId();
    break;
  }
  case ALPACA_CMD_DESCRIPTION:
  {
    if (management)
    {
      responseJson["Value"]["ServerName"] = String(theSetup->getWiFiHostname()) + String(".local");
      responseJson["Value"]["Manufacturer"] = "github.com/hcomet/CheapoCAA";
      responseJson["Value"]["ManufacturerVersion"] = programVersion;
      responseJson["Value"]["Location"] = "Canada";
    }
    else
    {
      responseJson["Value"] = ALPACA_DRIVER_INFO;
    }
    break;
  }
  case ALPACA_CMD_APIVERSIONS:
  {
    // Management API
    // Only version 1
    responseJson["Value"][0] = 1;
    break;
  }
  case ALPACA_CMD_CONNECTED:
  {
    responseJson["Value"] = alpacaConnected;
    break;
  }
  case ALPACA_CMD_CONNECTING:
  {
    // Always reply false since connect/disconnect are instantaneous
    responseJson["Value"] = false;
    break;
  }
  case ALPACA_CMD_DEVICESTATE:
  {
    JsonArray Value = responseJson["Value"].to<JsonArray>();

    JsonObject state_0 = Value.add<JsonObject>();
    state_0["Name"] = "IsMoving";
    state_0["Value"] = theRotator->getRotatorMoving();

    JsonObject state_1 = Value.add<JsonObject>();
    state_1["Name"] = "MechanicalPosition";
    state_1["Value"] = theRotator->getRotatorAbsolutePosition();

    JsonObject state_2 = Value.add<JsonObject>();
    state_2["Name"] = "Position";
    state_2["Value"] = theRotator->getRotatorPosition();

    break;
  }

  case ALPACA_CMD_DRIVERINFO:
  {
    responseJson["Value"] = ALPACA_DRIVER_INFO;
    break;
  }
  case ALPACA_CMD_DRIVERVERSION:
  {
    responseJson["Value"] = ALPACA_CHEAPOCAA_DRIVER_VERSION;
    break;
  }
  case ALPACA_CMD_INTERFACEVERSION:
  {
    responseJson["Value"] = 4;
    break;
  }
  case ALPACA_CMD_NAME:
  {
    responseJson["Value"] = theSetup->getWiFiHostname();
    break;
  }
  case ALPACA_CMD_SUPPORTEDACTIONS:
  {
    JsonArray Value = responseJson["Value"].to<JsonArray>();
    break;
  }
  case ALPACA_CMD_CANREVERSE:
  {
    responseJson["Value"] = true;
    break;
  }
  case ALPACA_CMD_ISMOVING:
  {
    responseJson["Value"] = theRotator->getRotatorMoving();
    break;
  }
  case ALPACA_CMD_MECHANICALPOSITION:
  {
    responseJson["Value"] = theRotator->getRotatorAbsolutePosition();
    break;
  }
  case ALPACA_CMD_POSITION:
  {
    responseJson["Value"] = theRotator->getRotatorPosition();
    break;
  }
  case ALPACA_CMD_REVERSE:
  {
    responseJson["Value"] = (bool)theRotator->getRotatorReverse();
    break;
  }
  case ALPACA_CMD_STEPSIZE:
  {
    responseJson["Value"] = 360.0F / (float)theRotator->getRotatorStepsPerRotation();
    break;
  }
  case ALPACA_CMD_TARGETPOSITION:
  {
    responseJson["Value"] = theRotator->getMoveToPosition();
    break;
  }
  default:
  {
    LOG_DEBUG("processAlpacaGetCommand", "Command not supported: " << getCommand);
    request->send(400, "text/plain", "Command not supported");
    return;
  }
  }

  // Add no error...
  responseJson["ErrorNumber"] = 0;
  responseJson["ErrorMessage"] = String("");

  if (serializeJson(responseJson, responseBuffer) == 0)
  {
    LOG_ERROR("processAlpacaGetCommand", "Failed to serialize responseJson;");
    request->send(500, "text/plain", "Serialize JSON of response failed.");
  }
  else
  {
    LOG_DEBUG("processAlpacaGetCommand", "Serialized JSON response: " << String(responseBuffer));
    request->send(200, "application/json", String(responseBuffer));
  }
}

void processAlpacaPutCommand(AsyncWebServerRequest *request)
{
  String apiURL = request->url();
  int lastSlash = request->url().lastIndexOf("/");
  String putCommand = request->url().substring(lastSlash + 1);
  int numberOfParams = request->args();
  String clientId = "";
  String clientTxId = "";
  String response = "";
  unsigned int errorNumber = 0;
  String errorMessage = "";
  JsonDocument responseJson;
  char responseBuffer[256] = "";
  alpacaCmdMap *mappedGetCommand = findAlpacaCommand(putCommand.c_str(), putCommand.length());

  LOG_DEBUG("processAlpacaPutCommand", "Possible PUT command: " << putCommand);

  if (!apiURL.substring(0, lastSlash + 1).equals(ALPACA_API_URL))
  {
    LOG_DEBUG("processAlpacaPutCommand", "Bad API URL: " << apiURL.substring(0, lastSlash + 1));
    request->send(400, "text/plain", "Bad API URL");
    return;
  }

  alpacaServerTxNumber++;

  if (mappedGetCommand == nullptr)
  {
    LOG_DEBUG("processAlpacaPutCommand", "Bad command: " << putCommand);
    request->send(400, "text/plain", "Bad command");
    return;
  }
  LOG_DEBUG("processAlpacaPutCommand", "PUT command found: " << mappedGetCommand->name << " with mapID: " << mappedGetCommand->number
                                                             << " on URL: " << apiURL << " Parameter count: " << numberOfParams);

  if (!(bool)mappedGetCommand->canPut)
  {
    LOG_DEBUG("processAlpacaPutCommand", "Not a PUT command: " << putCommand);
    request->send(400, "text/plain", "Not a PUT command");
    return;
  }

  LOG_DEBUG("processAlpacaPutCommand", "Alpaca API Command: " << putCommand << " with: " << numberOfParams << " Parameters.");

  for (int i = 0; i < numberOfParams; i++)
  {
    LOG_DEBUG("processAlpacaPutCommand", "Parameter: " << request->getParam(i)->name() << " with value: " << request->getParam(i)->value());
    if (request->getParam(i)->name().equalsIgnoreCase(String("ClientTransactionID")))
    {
      clientTxId = request->getParam(i)->value();
      if (isValidID(clientTxId))
      {
        response = String("\"ClientTransactionID\":") + clientTxId + String(",\"ServerTransactionID\":") + String(alpacaServerTxNumber);
        responseJson["ClientTransactionID"] = clientTxId.toInt();
        responseJson["ServerTransactionID"] = alpacaServerTxNumber;
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Invalid ClientTransactionID: " << clientTxId);
        request->send(400, "text/plain", "Invalid ClientTransactionID");
        return;
      }
    }
    else if (request->getParam(i)->name().equalsIgnoreCase(String("ClientID")))
    {
      clientId = request->getParam(i)->value();
    }
  }

  if (clientTxId.length() == 0)
  {
    LOG_DEBUG("processAlpacaPutCommand", "Missing ClientTransactionID: " << putCommand);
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
    errorNumber = 1024;
    errorMessage = String("Command not implemented: ") + putCommand;
    break;
  }
  case ALPACA_CMD_CONNECT:
  {
    alpacaConnected = true;
    break;
  }
  case ALPACA_CMD_CONNECTED:
  {
    if (request->hasParam("Connected", true))
    {
      String value = request->getParam("Connected", true)->value();
      if (value.equals("True"))
      {
        alpacaConnected = true;
      }
      else if (value.equals("False"))
      {
        alpacaConnected = false;
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        request->send(400, "text/plain", "Bad parameter");
        return;
      }
    }
    else
    {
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
    if (request->hasParam("Reverse", true))
    {
      String value = request->getParam("Reverse", true)->value();
      if (value.equals("True"))
      {
        allOk = setCmdProcessor("RR", "1", TCPAPI);
      }
      else if (value.equals("False"))
      {
        allOk = setCmdProcessor("RR", "0", TCPAPI);
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        request->send(400, "text/plain", "Bad parameter");
        return;
      }
    }
    else
    {
      LOG_DEBUG("processAlpacaPutCommand", "Parameter: Connected - not found");
      request->send(400, "text/plain", "Missing parameter");
      return;
    }
    if (!allOk)
    {
      request->send(500, "text/plain", "Reverse failure");
      return;
    }
    break;
  }
  case ALPACA_CMD_HALT:
  {
    if (!setCmdProcessor("RABM", "0", TCPAPI))
    {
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
    if (request->hasParam("Position", true))
    {
      String value = request->getParam("Position", true)->value();
      if (isValidFloat(value, moveAmount, 360.0F, -360.0F))
      {
        if (moveAmount != 0.0F)
        {
          float currentPosition = theRotator->getRotatorAbsolutePosition();
          allOk = setCmdProcessor("RABP", String(moveAmount + currentPosition), TCPAPI);
        }
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        errorNumber = 1025;
        errorMessage = String("Invalid parameter value: ") + value;
      }
    }
    else
    {
      LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
      request->send(400, "text/plain", "Missing parameter");
      return;
    }
    if (!allOk)
    {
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
    if (request->hasParam("Position", true))
    {
      String value = request->getParam("Position", true)->value();
      if (isValidFloat(value, moveAmount, 360.0F, -360.0F))
      {
        allOk = setCmdProcessor("RGTP", value, TCPAPI);
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        errorNumber = 1025;
        errorMessage = String("Invalid parameter value: ") + value;
      }
    }
    else
    {
      LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
      request->send(400, "text/plain", "Missing parameter");
      return;
    }
    if (!allOk)
    {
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
    if (request->hasParam("Position", true))
    {
      String value = request->getParam("Position", true)->value();
      if (isValidFloat(value, moveAmount, 360.0F, -360.0F))
      {
        allOk = setCmdProcessor("RABP", value, TCPAPI);
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        errorNumber = 1025;
        errorMessage = String("Invalid parameter value: ") + value;
      }
    }
    else
    {
      LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
      request->send(400, "text/plain", "Missing parameter");
      return;
    }
    if (!allOk)
    {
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
    if (request->hasParam("Position", true))
    {
      String value = request->getParam("Position", true)->value();
      if (isValidFloat(value, syncPosition, 360.0F, -360.0F))
      {
        allOk = setCmdProcessor("RPOS", value, TCPAPI);
      }
      else
      {
        LOG_DEBUG("processAlpacaPutCommand", "Bad Parameter: " << value);
        errorNumber = 1025;
        errorMessage = String("Invalid parameter value: ") + value;
      }
    }
    else
    {
      LOG_DEBUG("processAlpacaPutCommand", "Parameter: Position - not found");
      request->send(400, "text/plain", "Missing parameter");
      return;
    }
    if (!allOk)
    {
      request->send(500, "text/plain", "Sync failure");
      return;
    }
    break;
  }
  default:
  {
    LOG_DEBUG("processAlpacaPutCommand", "Command not supported: " << putCommand);
    request->send(400, "text/plain", "Command not supported");
    return;
  }
  }

  // Add error number and message
  responseJson["ErrorNumber"] = errorNumber;
  responseJson["ErrorMessage"] = errorMessage;

  if (serializeJson(responseJson, responseBuffer) == 0)
  {
    LOG_ERROR("processAlpacaPutCommand", "Failed to serialize responseJson;");
    request->send(500, "text/plain", "Serialize JSON of response failed.");
  }
  else
  {
    LOG_DEBUG("processAlpacaPutCommand", "Serialized JSON response: " << String(responseBuffer));
    request->send(200, "application/json", String(responseBuffer));
  }
}

String alpacaProcessor(const String &var) {
  //String response = String();
  cmdResponse getResponse;
  
  getResponse = getCmdProcessor( var );
  /*if (var == "ALPP") {
    response = String(theSetup->getAlpacaTcpPort());
  } else if (var == "ALPU") {
    response = String(theSetup->getAlpacaUdpPort());
  } else {
    LOG_ERROR("alpacaProcessor", "Command not found: " << var);
  }*/
  return getResponse.response;
}

void stopAlpacaServer() {
  if (alpacaServer != nullptr)
  {
    alpacaServer->reset();
    alpacaServer->end();
    delete alpacaServer;

    CCAAUDPServer->close();
    delete CCAAUDPServer;
  }
  alpacaServer = nullptr;
  CCAAUDPServer = nullptr;
}

void startAlpacaServer(void)
{
  LOG_DEBUG("startAlpacaServer", "Start Alpaca TCP Server on port: " << String(theSetup->getAlpacaTcpPort()));
  
  alpacaServer = new AsyncWebServer(theSetup->getAlpacaTcpPort());

  // Add Alpaca API handlers
  // Management API
  alpacaServer->on("/management/*", HTTP_GET, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("startAlpacaServer", "Alpaca Management API: " << request->url());
    processAlpacaGetCommand(request, true); });

  alpacaServer->on("/api/*", HTTP_GET, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("startAlpacaServer", "Alpaca GET API: " << request->url());
    processAlpacaGetCommand(request); });

  alpacaServer->on("/api/*", HTTP_PUT, [](AsyncWebServerRequest *request) {
    LOG_DEBUG("startAlpacaServer", "Alpaca Put API: " << request->url());
    processAlpacaPutCommand(request); });

  alpacaServer->on("/setup", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/setup.html", "text/html", false, alpacaProcessor);
  });

  alpacaServer->on("/setup/v1/rotator/0/setup", HTTP_GET, [](AsyncWebServerRequest *request){
  // Redirects the browser from /old-path to /new-path
  request->redirect("/setup"); 
  });
  
  alpacaServer->on("/cheapoStyle.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/cheapoStyle.css", "text/css");
  });
  
  alpacaServer->on("/cheapo.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/cheapo.png", "image/png");
  });

  alpacaServer->on("/favicon.png", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(LittleFS, "/favicon.png", "image/png");
  });

  alpacaServer->on("/config", HTTP_GET, [](AsyncWebServerRequest *request){
    // Redirects the browser locally to http://<esp_ip>/login
    request->redirect(String("http://") + request->host() + String(":80/config")); 
  });


  alpacaServer->begin();

  // Create UDP Server object to handle Alpaca discovery
  LOG_DEBUG("startAlpacaServer", "Start Alpaca UDP Server on port: " << String(theSetup->getAlpacaUdpPort()));
  
  CCAAUDPServer = new AsyncUDP();
  if (CCAAUDPServer->listen(theSetup->getAlpacaUdpPort()))
  {
    CCAAUDPServer->onPacket([](AsyncUDPPacket packet) {
      IPAddress alpacaClientIP = packet.remoteIP();
      AsyncUDPMessage response(CCAA_DEFAULT_ALPACA_UDP_PACKET_SIZE);
      int bytes = 0;
      LOG_DEBUG("startAlpacaServer", "onPacket: Received from IP: " << alpacaClientIP.toString() << " <" << packet.readString() << ">.");
      response.flush();
      response.printf("{\"AlpacaPort\":%d}", theSetup->getAlpacaTcpPort());
      bytes = packet.send(response);
      LOG_DEBUG("startAlpacaServer", "onPacket: Sent: " << bytes ); });
  }
}
