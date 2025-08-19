// ******************************************************************
// CheapoCAA Setup and configuration
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2025. All Rights Reserved.
// ******************************************************************

#include <Arduino.h>
#include <ArduinoJson.h>
#include "FS.h"
#include <LittleFS.h>
#include <TimeLib.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <ESPmDNS.h>
//#include <HTTPClient.h>
#include <WebAuthentication.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAAVars.h"
#include "CCAASetup.h"
#include "CCAARotator.h"
#include "CCAACommands.h"
//#include "CDCwmoTools.h"

#define FORMAT_LITTLEFS_IF_FAILED true

//********************************************************************************************
CCAASetup::CCAASetup(void)
{
  LOG_DEBUG("CCAASetup", "Starting setup");
  // Load defaults
  
  this->_loadDefaults();

  // Filesystem first
  LOG_DEBUG("CCAASetup", "Setup LittleFS");
  if (!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED))
  {
    LOG_ERROR("CCAASetup", "LittleFS Mount Failed");
    return;
  } else {
    LOG_ALERT("CCAASetup", "LittleFS Mounted. Size: " << LittleFS.totalBytes() << " Used: " << LittleFS.usedBytes());
  }
  
}

//********************************************************************************************
bool CCAASetup::SaveConfig(void)
{
  char cmdBuf[10] = "";
  char valueBuf[128] = "";
  bool updateConfig = getConfigUpdated();

  if (updateConfig && theRotator->rotatorMoving())
  {
    LOG_ALERT("SaveConfig", "Save Config Skipped since Rotator is moving, will save at next timeout.");
    return false;
  }

  if (updateConfig)
  {
	  JsonDocument doc;

    File file = LittleFS.open(CCAA_CONFIG_FILE, FILE_WRITE);
    if (!file)
    {
      LOG_ERROR("SaveConfig", "Failed to open: " << CCAA_CONFIG_FILE);
      return false;
    }

    for (auto &[cmdTxt, cmdInfo] : CCAACommands)
    {
      // String  cmd = String(cmdTxt.c_str());
      int cmdNumber = cmdInfo.number;
      bool saveInfo = cmdInfo.saveToConfig;

      if (saveInfo)
      {
        String cmd = String(cmdTxt.c_str());
        cmdResponse response = getCmdProcessor(cmd);
        String value = response.response;

        LOG_DEBUG("SaveConfig", "Add to doc: " << cmd << " value: " << value);
        doc[cmd] = value;
      }
    }

    if (serializeJson(doc, file) == 0)
    {
      LOG_ERROR("SaveConfig", "Failed to serialize config to: " << CCAA_CONFIG_FILE);
      file.close();
      return false;
    }

    this->resetConfigUpdated();
    file.close();
  }
#if LOG_LEVEL == LOG_LEVEL_DEBUG
  else
  {
    LOG_DEBUG("SaveConfig", "Save Config skipped since no change to config items since last save");
  }
#endif

  return true;
}

//********************************************************************************************
void CCAASetup::_loadDefaults(void)
{

  LOG_DEBUG("_loadDefaults", "Loading CCAASetup defaults: Starting.");

  memset(this->_passwordHash, '\0', sizeof(this->_passwordHash));
  strlcpy(this->_passwordHash, generateDigestHash(CCAA_DEFAULT_WEB_ID, CCAA_DEFAULT_WEB_PASSWORD, CCAA_DEFAULT_WEB_REALM).c_str(), sizeof(this->_passwordHash));

  #ifdef CCAA_DEFAULT_STATUS_LED_PIN
  this->setStatusLEDPin( CCAA_DEFAULT_STATUS_LED_PIN);
  #else
  this->setStatusLEDPin( -1 ); // Disable for now
  #endif

  this->setStatusLEDHigh( CCAA_STATUS_LED_HIGH);

  memset(this->_wifiConfig.hostname, '\0', sizeof(this->_wifiConfig.hostname));
  strlcpy(this->_wifiConfig.hostname, CCAA_DEFAULT_HOSTNAME, sizeof(this->_wifiConfig.hostname));

  memset(this->_IPAddress, '\0', sizeof(this->_IPAddress));

  this->_inWiFiAPMode = false;

  this->_wifiConfig.connectAttempts = CCAA_DEFAULT_WIFI_CONNECTATTEMPTS;

  this->_wifiConfig.tryAPs = CCAA_DEFAULT_WIFI_TRYAPS;

  memset(this->_wifiConfig.ssid, '\0', sizeof(this->_wifiConfig.ssid));
  strlcpy(this->_wifiConfig.ssid, CCAA_DEFAULT_WIFI_SSID, sizeof(this->_wifiConfig.ssid));

  memset(this->_wifiConfig.password, '\0', sizeof(this->_wifiConfig.password));
  strlcpy(this->_wifiConfig.password, CCAA_DEFAULT_WIFI_PASSWORD, sizeof(this->_wifiConfig.password));

  this->_statusBlinkEvery = CCAA_DEFAULT_STATUS_BLINK;

  memset(this->_httpOTAURL, '\0', sizeof(this->_httpOTAURL));
  strlcpy(this->_httpOTAURL, CCAA_DEFAULT_HTTP_OTA_URL, sizeof(this->_httpOTAURL));

  this->resetConfigUpdated();
  
  LOG_DEBUG("_loadDefaults", "Loading CCAASetup defaults: completed.");
}

//********************************************************************************************
bool CCAASetup::LoadConfig(void)
{
  // Load CheapoCAA config from file
	JsonDocument doc;
  
  bool upgradeConfigFile = false;
  String upgradeString;


  if (!theRotator)
  {
    LOG_ERROR("LoadConfig", "theDController object is NOT defined.");
    return false;
  }

  File file = LittleFS.open(CCAA_CONFIG_FILE, FILE_READ);
  if (!file)
  {
    LOG_ERROR("LoadConfig", "Failed to open: " << CCAA_CONFIG_FILE);
    return false;
  }
  else
  {
    DeserializationError error = deserializeJson(doc, file);
    if (error)
    {
      LOG_ERROR("LoadConfig", "Failed to deserialize: " << CCAA_CONFIG_FILE);
      return false;
    }
  }

  JsonObject config = doc.as<JsonObject>();

#if defined(CCAA_ENABLE_CMDQUEUE)
  clearCmdPostProcessQueue();
#endif

  for (JsonPair kv : config)
  {
    LOG_DEBUG("LoadConfig", "From config file: " << file.name() << " Key: " << kv.key().c_str() << " Value: " << kv.value().as<const char *>());
    if (!kv.value().isNull())
    {
      std::map<std::string, CCAACommand>::const_iterator pos = CCAACommands.find(kv.key().c_str());
      if (pos != CCAACommands.end()) 
      {
        bool loadValue = pos->second.saveToConfig;

        if (loadValue)
          setCmdProcessor(String(kv.key().c_str()), String(kv.value().as<const char *>()), LOADCONFIG);
      }
      /* Check
      if (String(kv.key().c_str()).compareTo(String("WAPI")) == 0)
      {
        upgradeConfigFile = true;
        upgradeString = String(kv.value().as<const char *>());
      }
      */
    }
    else
    {
      LOG_ALERT("LoadConfig", "Config file value for: " << kv.key().c_str() << " is nullptr");
    }
  }

  // Check for V1 config file with Source API value and use it to import and set the Weather Source
  /* Check
  if (upgradeConfigFile) {
    LOG_DEBUG("LoadConfig", "Config file upgrade required, found WAPI: " << upgradeString.c_str())
    if (upgradeString.indexOf("openweathermap") >= 0)
    { 
      this->setWeatherSource(OPENWEATHERSOURCE);
      LOG_ALERT("LoadConfig", "V1 Config found setting WS to OPENWEATHER.");
    }
    else if (upgradeString.indexOf("open-meteo") >= 0)
    {
      this->setWeatherSource(OPENMETEO);
      LOG_ALERT("LoadConfig", "V1 Config found setting WS to OPENMETEO.");
    }
    this->setConfigUpdated();
    this->SaveConfig();

  }
  */
 
#if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
  runCmdPostProcessQueue();
#endif
  LOG_DEBUG("LoadConfig", "Load config complete");
  this->resetConfigUpdated();
  file.close();
  return true;
}

//********************************************************************************************
bool CCAASetup::_connectWiFi(void)
{
  int count = 0;
  int statusLEDEvery = this->getStatusBlinkEvery();

  this->blinkStatusLEDEvery(0);
  this->statusLEDOn();
  WiFi.setHostname(this->_wifiConfig.hostname);
  WiFi.setSleep(false); // Disable sleep since there were reports it may affect mDNS
  WiFi.begin(this->_wifiConfig.ssid, this->_wifiConfig.password);
  LOG_DEBUG("_connectWiFi", "Connect to WiFi:" << this->_wifiConfig.ssid);
  
  #ifdef CDC_ENABLE_WIFI_TX_POWER_MOD
  if (!WiFi.setTxPower(CDC_ENABLE_WIFI_TX_POWER_MOD)) {
    LOG_ERROR("_connectWiFi", "WiFi TX Power could not be set to: " << CDC_ENABLE_WIFI_TX_POWER_MOD);
  } else {
    char buffer[16];
    sprintf(buffer, "%.1f dbm", WiFi.getTxPower()/4.0);
    LOG_ALERT("_connectWiFi", "WiFi TX Power set to: " << String(buffer));
  }
  #endif // CDC_ENABLE_WIFI_TX_POWER_MOD

  // Wait for connection and attempt _wifiConfig.connectAttempts times
  while ((WiFi.status() != WL_CONNECTED) && (count < this->_wifiConfig.connectAttempts))
  {
    count++;
    delay(500);
    this->blinkStatusLED();
    LOG_DEBUG("_connectWiFi", "..wait for connect");
  }

  if (WiFi.status() != WL_CONNECTED)
  {
    LOG_ERROR("_connectWiFi", "Could not connect to AP: " << this->_wifiConfig.ssid);
    this->statusLEDOn();
    this->blinkStatusLEDEvery(statusLEDEvery);
    return false;
  }


  strlcpy(this->_IPAddress, WiFi.localIP().toString().c_str(), sizeof(this->_IPAddress));
  LOG_ALERT("_connectWiFi", this->_wifiConfig.hostname << ".local connected to: " << this->_wifiConfig.ssid << " with IP address: " << this->_IPAddress);

  /*use mdns for host name resolution*/
  if (!MDNS.begin(this->_wifiConfig.hostname))
  { // http://'host'.local
    LOG_ERROR("_connectWiFi", "Error setting up MDNS responder!");
  }
  else
  {
    LOG_ALERT("_connectWiFi", "mDNS responder started");
  }

  this->statusLEDOff();
  this->blinkStatusLEDEvery(statusLEDEvery);

  return true;
}

//********************************************************************************************
bool CCAASetup::setupWiFi(void)
{
  // Connect to WiFi network
  bool useDefaults = false;
  int count = 0;

  this->_inWiFiAPMode = false;
  // Try to load WiFi config from json file CCAA_WIFI_CONFIG
  JsonDocument doc;

  File file = LittleFS.open(CCAA_WIFI_CONFIG,FILE_READ);
  if (!file)
  {
    LOG_ERROR("setupWiFi", "Failed to open: " << CCAA_WIFI_CONFIG);
    useDefaults = true;
  }
  else
  {
    DeserializationError error = deserializeJson(doc, file);
    if (error)
    {
      LOG_ERROR("setupWiFi", "Failed to deserialize: " << CCAA_WIFI_CONFIG);
      useDefaults = true;
    }
  }

  if (useDefaults)
  {
    LOG_DEBUG("setupWiFi", "Using WiFi Defaults");
    strlcpy(this->_wifiConfig.hostname, CCAA_DEFAULT_HOSTNAME, sizeof(this->_wifiConfig.hostname));
    this->_wifiConfig.connectAttempts, CCAA_DEFAULT_WIFI_CONNECTATTEMPTS;
    this->_wifiConfig.tryAPs, CCAA_DEFAULT_WIFI_TRYAPS;
    strlcpy(this->_wifiConfig.ssid, CCAA_DEFAULT_WIFI_SSID, sizeof(this->_wifiConfig.ssid));
    strlcpy(this->_wifiConfig.password, CCAA_DEFAULT_WIFI_PASSWORD, sizeof(this->_wifiConfig.password));

    while (count < this->_wifiConfig.tryAPs)
    {
      if (this->_connectWiFi())
      {
        this->blinkStatusLEDEvery(CCAA_DEFAULT_STATUS_BLINK);
        this->statusLEDOn();
        return true;
      }
      count++;
    }
  }
  else
  {

    strlcpy(this->_wifiConfig.hostname, doc["hostname"] | CCAA_DEFAULT_HOSTNAME, sizeof(this->_wifiConfig.hostname));
    this->_wifiConfig.connectAttempts = (doc["connectAttempts"] | CCAA_DEFAULT_WIFI_CONNECTATTEMPTS);
    this->_wifiConfig.tryAPs = (doc["tryAPs"] | CCAA_DEFAULT_WIFI_TRYAPS);

    LOG_DEBUG("setupWiFi", "hostname:" << this->_wifiConfig.hostname);
    LOG_DEBUG("setupWiFi", "Connection attempts:" << this->_wifiConfig.connectAttempts);
    LOG_DEBUG("setupWiFi", "Try APs:" << this->_wifiConfig.tryAPs);

    while (count < this->_wifiConfig.tryAPs)
    {
      for (JsonObject wifi_item : doc["wifi"].as<JsonArray>())
      {
        strlcpy(this->_wifiConfig.ssid, wifi_item["ssid"] | CCAA_DEFAULT_WIFI_SSID, sizeof(this->_wifiConfig.ssid));
        strlcpy(this->_wifiConfig.password, wifi_item["password"] | CCAA_DEFAULT_WIFI_PASSWORD, sizeof(this->_wifiConfig.password));
        LOG_DEBUG("setupWiFi", "WiFi " << count << "ssid " << this->_wifiConfig.ssid);
        LOG_DEBUG("setupWiFi", "WiFi " << count << "password " << this->_wifiConfig.password);

        if (this->_connectWiFi())
        {
          this->blinkStatusLEDEvery(CCAA_DEFAULT_STATUS_BLINK);
          this->statusLEDOn();
          return true;
        }
      }
      count++;
    }
  }

  // Could not connect to WiFi. Set up in AP mode
  WiFi.mode(WIFI_MODE_NULL);
  WiFi.setHostname(this->_wifiConfig.hostname);
  WiFi.softAP(CCAA_DEFAULT_WIFI_AP_SSID, CCAA_DEFAULT_WIFI_AP_PASSWORD);
  this->_inWiFiAPMode = true;
  strlcpy(this->_IPAddress, WiFi.softAPIP().toString().c_str(), sizeof(this->_IPAddress));
  LOG_ALERT("setupWiFi", "WiFi in AP mode SSID " << CCAA_DEFAULT_WIFI_AP_SSID << " with IP address: " << this->_IPAddress);

  /*use mdns for host name resolution*/
  if (!MDNS.begin(this->_wifiConfig.hostname))
  { // http://'host'.local
    LOG_ERROR("setupWiFi", "Error setting up MDNS responder!");
  }
  else
  {
    LOG_ALERT("setupWiFi", "mDNS responder started");
  }

  this->blinkStatusLEDEvery(CCAA_WIFI_AP_STATUS_BLINK);
  this->statusLEDOn();

  return false;
}

// status LED
void CCAASetup::setStatusLEDPin(int pin)
{
  if (pin == -1)
  {
    this->_statusLEDPin = -1;
  }
  else if ((pin >= 0) && (pin <= MAXIMUM_GPIO_PIN_NUMBER))
  {
    if (pin == theRotator->getDirPin() ||
        pin == theRotator->getStepPin() ||
        pin == theRotator->getEnPin() ||
        pin == theRotator->getTxPin() ||
        pin == theRotator->getRxPin() ||
        pin == theRotator->getMotorTemperaturePin())
    {
      LOG_ERROR("setStatusLEDPin", "Status LED Pin is already in use by Rotator: " << pin);
      return;
    }
    this->_statusLEDPin = pin;
    pinMode(this->_statusLEDPin, OUTPUT);
  }
}

void CCAASetup::setStatusLEDHigh( int highValue )
{
  if ((highValue == 0) || (highValue == 1))
  {
    this->_statusLEDHigh = (bool) highValue;
  }
  else
  {
    LOG_ERROR("setStatusLEDHigh", "Invalid value for LED High: " << highValue);
  }
}


void CCAASetup::_writeStatusLED(uint8_t value)
{
  if (this->_statusLEDPin >= 0)
  {
    int writeValue = (value == this->_statusLEDHigh);
    //LOG_DEBUG("_writeStatusLED", "LedHIGH: " << this->_statusLEDHigh << " Write Value: " << value << " Written: " << writeValue);
    digitalWrite(this->_statusLEDPin, writeValue);
  }
}

int CCAASetup::_readStatusLED(void)
{
  if (this->_statusLEDPin >= 0)
  {
    int readValue = (digitalRead(this->_statusLEDPin) == this->_statusLEDHigh);
    return readValue;
  }
  return (this->_statusLEDHigh==1) ? 0 : 1;
}

void CCAASetup::blinkStatusLED()
{
  if (this->_statusLEDEnabled)
    this->_writeStatusLED(!this->_readStatusLED());
}

void CCAASetup::statusLEDOn()
{
  this->_statusLEDEnabled = true;
  this->_writeStatusLED(HIGH);
  this->statusLEDDelay(RESET_DELAY);
}

void CCAASetup::statusLEDOff()
{
  this->_statusLEDEnabled = false;
  this->_writeStatusLED(LOW);
}

void CCAASetup::blinkStatusLEDEvery(int blinkEvery)
{
  if ((blinkEvery >= 0) && (blinkEvery <= 1000))
  {
    this->_statusBlinkEvery = blinkEvery;
    if (blinkEvery == 0)
      this->statusLEDOff();
    else
      this->statusLEDOn();
  }
};

int CCAASetup::getStatusBlinkEvery() { return this->_statusBlinkEvery; };

void CCAASetup::statusLEDDelay(statusLEDDelayCmd cmd)
{
  switch (cmd)
  {
  case INC_DELAY:
    if ((this->_statusLEDDelayEnabled) && (this->_statusLEDDelay < CCAA_STATUS_LED_DELAY))
      this->_statusLEDDelay = this->_statusLEDDelay + 1;
    break;
  case DEC_DELAY:
    if ((this->_statusLEDDelayEnabled) && (this->_statusLEDDelay > 0))
    {
      this->_statusLEDDelay = this->_statusLEDDelay - 1;
      if (this->_statusLEDDelay <= 0)
        this->statusLEDOff();
    }
    break;
  case RESET_DELAY:
    this->_statusLEDDelay = CCAA_STATUS_LED_DELAY;
    this->_statusLEDDelayEnabled = true;
    break;
  case DISABLE_DELAY:
    this->_statusLEDDelay = CCAA_STATUS_LED_DELAY;
    this->_statusLEDDelayEnabled = false;
    break;
  case ZERO_DELAY:
    this->_statusLEDDelay = 0;
    break;
  default:
    break;
  }
} 

bool CCAASetup::statusLEDDelayComplete()
{
  return ((this->_statusLEDDelayEnabled) && (this->_statusLEDDelay <= 0));
}
/* check
// Time and Date function
String CCAASetup::getDateTime()
{
  char dtBuff[CCAA_MAX_DATETIME_STRING] = {};
  struct tm lTime;

  getLocalTime(&lTime);
  
  sprintf(dtBuff, CCAA_DATE_TIME, mydayShortStr[lTime.tm_wday], mymonthShortStr[lTime.tm_mon], lTime.tm_mday, (lTime.tm_year + 1900), lTime.tm_hour, lTime.tm_min, second(lTime.tm_sec));

  return String(dtBuff);
}

String CCAASetup::getDateTime( time_t t )
{
  char dtBuff[CCAA_MAX_DATETIME_STRING];
  struct tm lTime;
  tmElements_t lTElements;
  time_t local_t = t + this->_location.timezone;

  getLocalTime(&lTime);

  if (lTime.tm_isdst == 1)
    local_t = local_t + this->_location.DSTOffset;

  breakTime(local_t, lTElements);
  
  sprintf(dtBuff, CCAA_DATE_TIME, mydayShortStr[lTElements.Wday-1], mymonthShortStr[lTElements.Month-1], lTElements.Day, (lTElements.Year+1970), lTElements.Hour, lTElements.Hour, second(lTElements.Second));

return String(dtBuff);
}
String CCAASetup::getDate( )
{
  char dtBuff[CCAA_MAX_DATETIME_STRING] = {};
  struct tm lTime;

  getLocalTime(&lTime);
  
  sprintf(dtBuff, CCAA_DATE, mydayShortStr[lTime.tm_wday], mymonthShortStr[lTime.tm_mon], lTime.tm_mday, (lTime.tm_year + 1900));

return String(dtBuff);
}

String CCAASetup::getDate( time_t t )
{
  char dtBuff[CCAA_MAX_DATETIME_STRING] = {};
  struct tm lTime;
  tmElements_t lTElements;
  time_t local_t = t + this->_location.timezone;

  getLocalTime(&lTime);

  if (lTime.tm_isdst == 1)
    local_t = local_t + this->_location.DSTOffset;
  
  breakTime(local_t, lTElements);
  
  sprintf(dtBuff, CCAA_DATE, mydayShortStr[lTElements.Wday-1], mymonthShortStr[lTElements.Month-1], lTElements.Day, (lTElements.Year+1970));

return String(dtBuff);
}

String CCAASetup::getTime( )
{
  char dtBuff[CCAA_MAX_DATETIME_STRING];
  struct tm lTime;

  getLocalTime(&lTime);
  
  sprintf(dtBuff, CCAA_TIME, lTime.tm_hour, lTime.tm_min, second(lTime.tm_sec));

return String(dtBuff);
}

String CCAASetup::getTime( time_t t )
{
  char dtBuff[CCAA_MAX_DATETIME_STRING];
  struct tm lTime;
  tmElements_t lTElements;
  time_t local_t = t + this->_location.timezone;

  getLocalTime(&lTime);
  
  if (lTime.tm_isdst == 1)
    local_t = local_t + this->_location.DSTOffset;

  breakTime(local_t, lTElements);
  sprintf(dtBuff, CCAA_TIME, lTElements.Hour, lTElements.Minute, second(lTElements.Second));

return String(dtBuff);
}

int CCAASetup::getSecond()
{
  struct tm lTime;

  getLocalTime(&lTime);

  return lTime.tm_sec;
}

int CCAASetup::getMinute()
{
  struct tm lTime;

  getLocalTime(&lTime);

  return lTime.tm_min;
}
*/

// Password Hash - MD5 (32 characters)
void    CCAASetup::setPasswordHash( String pwdHash ) 
{
  strlcpy(this->_passwordHash, pwdHash.c_str(), sizeof(this->_passwordHash));
}

bool CCAASetup::backupConfig() {
  File file = LittleFS.open(CCAA_WIFI_CONFIG,FILE_READ);
  if (!file)
  {
    LOG_ERROR("backupConfig", "Failed to open: " << CCAA_WIFI_CONFIG);
    return false;
  }
  else
  {
    DeserializationError error = deserializeJson(this->_backupWiFiConfig, file);
    if (error)
    {
      LOG_ERROR("backupConfig", "Failed to deserialize: " << CCAA_WIFI_CONFIG);
      return false;
    }

  }
  file.close();
  LittleFS.end();
  return true;
}

bool CCAASetup::restoreConfig() {
  if (!LittleFS.begin(false))
  {
    return false;
  }

  File file = LittleFS.open(CCAA_WIFI_CONFIG,FILE_WRITE);
  if (serializeJson(this->_backupWiFiConfig, file) == 0)
  {
    LOG_ERROR("restoreConfig", "Failed to serialize config to: " << CCAA_WIFI_CONFIG);
    file.close();
    return false;
  }
  file.close();

  this->setConfigUpdated();
  return this->SaveConfig();
}

bool CCAASetup::saveWiFiConfig( String wifiConfigJson ) {
  JsonDocument doc, filter;
  // Check to see if it parses as proper Json
  DeserializationError error = deserializeJson(doc, wifiConfigJson, DeserializationOption::Filter(filter));
  if (error)
  {
    LOG_ERROR("saveWiFiConfig", "Failed to deserialize and parse: " << wifiConfigJson.c_str());
    return false;
  }
  
  #if LOG_LEVEL == LOG_LEVEL_DEBUG
  JsonArray wifi = doc["wifi"];
  for (JsonVariant item : wifi)
  {
    String ssid = item["ssid"].as<String>();
    String password = item["password"].as<String>();
    LOG_DEBUG("saveWiFiConfig", "ssid: " << ssid
      << " password: " << password);    
  } 
  LOG_DEBUG("saveWiFiConfig", "doc " << wifiConfigJson.c_str());
  #endif  // LOG_LEVEL == LOG_LEVEL_DEBUG

  error = deserializeJson(this->_backupWiFiConfig, wifiConfigJson);
  if (error)
  {
    LOG_ERROR("saveWiFiConfig", "Failed to deserialize: " << wifiConfigJson.c_str());
    return false;
  } else {
    File file = LittleFS.open(CCAA_WIFI_CONFIG,FILE_WRITE);
    if (!file)
    {
      LOG_ERROR("saveWiFiConfig", "Failed to open: " << CCAA_WIFI_CONFIG);
      return false;
    }
    if (!file.print(wifiConfigJson.c_str()))
    {
      LOG_ERROR("saveWiFiConfig", "Failed to write to config to: " << wifiConfigJson.c_str());
      file.close();
      return false;
    }
    file.close();
  }
  
  return true;  
}