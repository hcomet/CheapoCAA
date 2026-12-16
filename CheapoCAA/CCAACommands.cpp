// ******************************************************************
// CheapoCAA Command processor
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#include <Arduino.h>
#include "FS.h"
#include <LittleFS.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAARotator.h"
#include "CCAACommon.h"
#include "CCAASetup.h"
#include "CCAAWebSrvr.h"
#include "CCAACommands.h"

/* ANSI-C code produced by gperf version 3.1 */
/* Command-line: gperf -t -n --output-file=tcpapi.cpp tcpapi_gperf.txt  */
/* Computed positions: -k'1-2,4' */

#if !((' ' == 32) && ('!' == 33) && ('"' == 34) && ('#' == 35) && ('%' == 37) && ('&' == 38) && ('\'' == 39) && ('(' == 40) && (')' == 41) && ('*' == 42) && ('+' == 43) && (',' == 44) && ('-' == 45) && ('.' == 46) && ('/' == 47) && ('0' == 48) && ('1' == 49) && ('2' == 50) && ('3' == 51) && ('4' == 52) && ('5' == 53) && ('6' == 54) && ('7' == 55) && ('8' == 56) && ('9' == 57) && (':' == 58) && (';' == 59) && ('<' == 60) && ('=' == 61) && ('>' == 62) && ('?' == 63) && ('A' == 65) && ('B' == 66) && ('C' == 67) && ('D' == 68) && ('E' == 69) && ('F' == 70) && ('G' == 71) && ('H' == 72) && ('I' == 73) && ('J' == 74) && ('K' == 75) && ('L' == 76) && ('M' == 77) && ('N' == 78) && ('O' == 79) && ('P' == 80) && ('Q' == 81) && ('R' == 82) && ('S' == 83) && ('T' == 84) && ('U' == 85) && ('V' == 86) && ('W' == 87) && ('X' == 88) && ('Y' == 89) && ('Z' == 90) && ('[' == 91) && ('\\' == 92) && (']' == 93) && ('^' == 94) && ('_' == 95) && ('a' == 97) && ('b' == 98) && ('c' == 99) && ('d' == 100) && ('e' == 101) && ('f' == 102) && ('g' == 103) && ('h' == 104) && ('i' == 105) && ('j' == 106) && ('k' == 107) && ('l' == 108) && ('m' == 109) && ('n' == 110) && ('o' == 111) && ('p' == 112) && ('q' == 113) && ('r' == 114) && ('s' == 115) && ('t' == 116) && ('u' == 117) && ('v' == 118) && ('w' == 119) && ('x' == 120) && ('y' == 121) && ('z' == 122) && ('{' == 123) && ('|' == 124) && ('}' == 125) && ('~' == 126))
/* The character set is not based on ISO-646.  */
#error "gperf generated tables don't work with this execution character set. Please report a bug to <bug-gperf@gnu.org>."
#endif

// line 1 "tcpapi_gperf.txt"

/* Command-line: gperf -t -n --output-file=alpacaCmd.cpp ascom_alpaca_api_commands_gperf.txt  */
/* Computed positions: -k'1,7,9' */

const char CCAA_UNITS_NONE[] = "";
const char CCAA_UNITS_DEGREES_C[] = "&deg;C";
const char CCAA_UNITS_PERCENT[] = "&percent;";
const char CCAA_UNITS_DEGREES[] = "&deg;C";

#define TOTAL_KEYWORDS 59
#define MIN_WORD_LENGTH 2
#define MAX_WORD_LENGTH 4
#define MIN_HASH_VALUE 5
#define MAX_HASH_VALUE 145
/* maximum key range = 141, duplicates = 0 */

static CCAACommand wordlist[] =
    {
        {""}, {""}, {""}, {""}, {""},
        // line 91 "tcpapi_gperf.txt"
        {"IP", CCAA_CMD_IP, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 90 "tcpapi_gperf.txt"
        {"WIFI", CCAA_CMD_WIFI, 0, CCAA_UNITS_NONE},
        {""},
        // line 83 "tcpapi_gperf.txt"
        {"DIRP", CCAA_CMD_DIRP, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 78 "tcpapi_gperf.txt"
        {"HP", CCAA_CMD_HP, 0, CCAA_UNITS_NONE},
        {""},
        // line 77 "tcpapi_gperf.txt"
        {"FW", CCAA_CMD_FW, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 87 "tcpapi_gperf.txt"
        {"RXP", CCAA_CMD_RXP, 1, CCAA_UNITS_NONE},
        {""},
        // line 127 "tcpapi_gperf.txt"
        {"FWUP", CCAA_CMD_FWUP, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 125 "tcpapi_gperf.txt"
        {"PWDH", CCAA_CMD_PWDH, 1, CCAA_UNITS_NONE},
        // line 109 "tcpapi_gperf.txt"
        {"RMSP", CCAA_CMD_RMSP, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        // line 107 "tcpapi_gperf.txt"
        {"RWP", CCAA_CMD_RWP, 1, CCAA_UNITS_DEGREES},
        // line 108 "tcpapi_gperf.txt"
        {"RHOM", CCAA_CMD_RHOM, 0, CCAA_UNITS_NONE},
        // line 92 "tcpapi_gperf.txt"
        {"HN", CCAA_CMD_HN, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 120 "tcpapi_gperf.txt"
        {"RHOP", CCAA_CMD_RHOP, 1, CCAA_UNITS_NONE},
        {""},
        // line 118 "tcpapi_gperf.txt"
        {"RHMD", CCAA_CMD_RHMD, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 112 "tcpapi_gperf.txt"
        {"RR", CCAA_CMD_RR, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 86 "tcpapi_gperf.txt"
        {"TXP", CCAA_CMD_TXP, 1, CCAA_UNITS_NONE},
        // line 89 "tcpapi_gperf.txt"
        {"MTP", CCAA_CMD_MTP, 0, CCAA_UNITS_DEGREES_C},
        // line 84 "tcpapi_gperf.txt"
        {"SDLH", CCAA_CMD_SDLH, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 80 "tcpapi_gperf.txt"
        {"UPT", CCAA_CMD_UPT, 0, CCAA_UNITS_NONE},
        // line 88 "tcpapi_gperf.txt"
        {"MTPP", CCAA_CMD_MTPP, 1, CCAA_UNITS_NONE},
        // line 124 "tcpapi_gperf.txt"
        {"RABM", CCAA_CMD_RABM, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 106 "tcpapi_gperf.txt"
        {"RPOS", CCAA_CMD_RPOS, 1, CCAA_UNITS_DEGREES},
        // line 115 "tcpapi_gperf.txt"
        {"RABP", CCAA_CMD_RABP, 1, CCAA_UNITS_DEGREES},
        // line 110 "tcpapi_gperf.txt"
        {"RSPD", CCAA_CMD_RSPD, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 119 "tcpapi_gperf.txt"
        {"RHOS", CCAA_CMD_RHOS, 1, CCAA_UNITS_NONE},
        // line 98 "tcpapi_gperf.txt"
        {"MSTS", CCAA_CMD_MSTS, 1, CCAA_UNITS_NONE},
        // line 79 "tcpapi_gperf.txt"
        {"LFS", CCAA_CMD_LFS, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 105 "tcpapi_gperf.txt"
        {"BKLS", CCAA_CMD_BKLS, 1, CCAA_UNITS_NONE},
        // line 101 "tcpapi_gperf.txt"
        {"RGR", CCAA_CMD_RGR, 0, CCAA_UNITS_NONE},
        // line 116 "tcpapi_gperf.txt"
        {"RMVG", CCAA_CMD_RMVG, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 97 "tcpapi_gperf.txt"
        {"RSTR", CCAA_CMD_RSTR, 0, CCAA_UNITS_NONE},
        // line 113 "tcpapi_gperf.txt"
        {"RGTP", CCAA_CMD_RGTP, 0, CCAA_UNITS_NONE},
        // line 103 "tcpapi_gperf.txt"
        {"RTMD", CCAA_CMD_RTMD, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 117 "tcpapi_gperf.txt"
        {"RHMT", CCAA_CMD_RHMT, 1, CCAA_UNITS_NONE},
        // line 121 "tcpapi_gperf.txt"
        {"RHMG", CCAA_CMD_RHMG, 0, CCAA_UNITS_NONE},
        // line 85 "tcpapi_gperf.txt"
        {"ENP", CCAA_CMD_ENP, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 82 "tcpapi_gperf.txt"
        {"STPP", CCAA_CMD_STPP, 1, CCAA_UNITS_NONE},
        // line 93 "tcpapi_gperf.txt"
        {"RSTA", CCAA_CMD_RSTA, 0, CCAA_UNITS_NONE},
        // line 94 "tcpapi_gperf.txt"
        {"DROE", CCAA_CMD_DROE, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 114 "tcpapi_gperf.txt"
        {"RRST", CCAA_CMD_RRST, 0, CCAA_UNITS_NONE},
        // line 134 "tcpapi_gperf.txt"
        {"ALDI", CCAA_CMD_ALDI, 0, CCAA_UNITS_NONE},
        // line 123 "tcpapi_gperf.txt"
        {"RABO", CCAA_CMD_RABO, 0, CCAA_UNITS_DEGREES},
        {""},
        {""},
        // line 96 "tcpapi_gperf.txt"
        {"HCUR", CCAA_CMD_HCUR, 1, CCAA_UNITS_PERCENT},
        // line 133 "tcpapi_gperf.txt"
        {"ALPP", CCAA_CMD_ALPP, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 122 "tcpapi_gperf.txt"
        {"RACZ", CCAA_CMD_RACZ, 1, CCAA_UNITS_DEGREES},
        {""},
        {""},
        {""},
        // line 95 "tcpapi_gperf.txt"
        {"RCUR", CCAA_CMD_RCUR, 1, CCAA_UNITS_PERCENT},
        // line 76 "tcpapi_gperf.txt"
        {"TMFL", CCAA_CMD_TMFL, 0, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 102 "tcpapi_gperf.txt"
        {"MCST", CCAA_CMD_MCST, 1, CCAA_UNITS_NONE},
        // line 99 "tcpapi_gperf.txt"
        {"MGTC", CCAA_CMD_MGTC, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        // line 130 "tcpapi_gperf.txt"
        {"TCPP", CCAA_CMD_TCPP, 1, CCAA_UNITS_NONE},
        // line 111 "tcpapi_gperf.txt"
        {"RACC", CCAA_CMD_RACC, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        // line 81 "tcpapi_gperf.txt"
        {"LEDP", CCAA_CMD_LEDP, 1, CCAA_UNITS_NONE},
        // line 131 "tcpapi_gperf.txt"
        {"ALPS", CCAA_CMD_ALPS, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        // line 126 "tcpapi_gperf.txt"
        {"LEDH", CCAA_CMD_LEDH, 1, CCAA_UNITS_NONE},
        // line 104 "tcpapi_gperf.txt"
        {"SADJ", CCAA_CMD_SADJ, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 100 "tcpapi_gperf.txt"
        {"RGTC", CCAA_CMD_RGTC, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        // line 132 "tcpapi_gperf.txt"
        {"ALPU", CCAA_CMD_ALPU, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        // line 129 "tcpapi_gperf.txt"
        {"TCPS", CCAA_CMD_TCPS, 1, CCAA_UNITS_NONE},
        {""},
        {""},
        {""},
        {""},
        {""},
        {""},
        {""},
        {""},
        {""},
        // line 128 "tcpapi_gperf.txt"
        {"UURL", CCAA_CMD_UURL, 1, CCAA_UNITS_NONE}
};

#ifdef __GNUC__
__inline
#else
#ifdef __cplusplus
inline
#endif
#endif
static unsigned int hash(const char *str, size_t len)
{
      static unsigned char asso_values[] =
          {
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 31, 20, 60, 7, 55,
              7, 46, 10, 0, 60, 15, 55, 1, 22, 36,
              5, 146, 20, 30, 45, 45, 146, 10, 0, 146,
              45, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146, 146, 146, 146, 146,
              146, 146, 146, 146, 146, 146};
      unsigned int hval = 0;

      switch (len)
      {
      default:
            hval += asso_values[(unsigned char)str[3]];
      /*FALLTHROUGH*/
      case 3:
      case 2:
            hval += asso_values[(unsigned char)str[1]];
      /*FALLTHROUGH*/
      case 1:
            hval += asso_values[(unsigned char)str[0]];
            break;
      }
      return hval;
}

CCAACommand *findCCAACommand(const char *str, size_t len)
{

      if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
      {
            unsigned int key = hash(str, len);

            if (key <= MAX_HASH_VALUE)
            {
                  const char *s = wordlist[key].name;

                  if (*str == *s && !strcmp(str + 1, s + 1))
                        return &wordlist[key];
            }
      }
      return nullptr;
}

CCAACommand *getNextCCAACommand(unsigned int &lastKey)
{
  LOG_DEBUG("getNextCCAACommand", "inbound lastKey = " << lastKey);
  if ((lastKey >= 0) && (lastKey <= MAX_HASH_VALUE))
  {
    for (unsigned int i = lastKey; i <= MAX_HASH_VALUE; i++)
    {
      const char *s = wordlist[i].name;
      if (s != nullptr && s[0] != '\0')
      {
        lastKey = i + 1;
        LOG_DEBUG("getNextCCAACommand", "outbound lastKey = " << lastKey);
        return &wordlist[i];
      }
    }
}
  return nullptr;
}


// ******************************************************************
// Process CCAA get commands and return results
cmdResponse getCmdProcessor(const String &var)
{
  CCAACommand *cmdToProcess = findCCAACommand(var.c_str(), var.length());
  cmdResponse newResponse;
  unsigned int command;

  newResponse.response = String();
  newResponse.units = String();

  if (cmdToProcess == nullptr)
  {
    LOG_DEBUG("getCmdProcessor", "Command not found: " << var);
    return newResponse;
  }

  command = cmdToProcess->number;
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

  newResponse.units = String(cmdToProcess->units);
  return newResponse;
}

//************************************************************************************************
// Process CCAA set commands
//************************************************************************************************
bool setCmdProcessor(const String &var, String newValue, cmdCaller caller)
{
  CCAACommand *cmdToProcess = findCCAACommand(var.c_str(), var.length());
  uint8_t command;

  if ((caller < 0) || ( caller >= MAXCMDCALLERS))
  {
    LOG_DEBUG("setCmdProcessor", "Invalid SET command caller: " << caller);
    return false;
  }

  if (cmdToProcess == nullptr)
  {
    LOG_DEBUG("setCmdProcessor", "Command not found: " << var);
    return false;
  }

  LOG_DEBUG("setCmdProcessor", "SET Command: " << var << "  Value: " << newValue);

  command = cmdToProcess->number;
  LOG_DEBUG("setCmdProcessor", "SET Command: " << var << " maps to " << command);

  if ((caller == LOADCONFIG) && (cmdToProcess->saveToConfig == 0 ))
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

  if ((caller != LOADCONFIG) && ((bool)cmdToProcess->saveToConfig))
  {
    theSetup->setConfigUpdated();
  };
  return true;
}

