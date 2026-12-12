// ******************************************************************
// CheapoCAA main
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
//
#include <Arduino.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAAWebSrvr.h"
#include "CCAACommon.h"
#include "CCAARotator.h"
#include "CCAASetup.h"

char programName[] = "CheapoCAA"; // Program name
char programVersion[] = "0.0.3";  // program version

esp_reset_reason_t cheapocaaResetReason;

CCAASetup *theSetup; // main setup class
CCAARotator *theRotator;

// Counters used for time based scheduler in main loop
int milliCount = 0;
unsigned long milliLast = 0;
unsigned long milliDelta = 0;
int secCount = 0;
unsigned int secLast = 0;
unsigned int secDelta = 0;
int minCount = 0;
unsigned int minLast = 0;
unsigned int minDelta = 0;

// Counters for items scheduled
//
// Status LED timer in milliseconds
int statusLEDDelta = 0;
int statusLEDLast = 0;
int statusLEDCountDown = CCAA_STATUS_LED_DELAY;

// Save configuration check in seconds
int saveConfigDelta = 0;
int saveConfigLast = 0;

// Update motor temperature in seconds
int updateMotorTempDelta = 0;
int updateMotorTempLast = 0;
bool tempQueryStarted = false;

// Timer functions for scheduled services
void ledTimer(int timeCheck)
{

  if (theSetup->getStatusBlinkEvery() != 0)
  {
    if ((timeCheck - statusLEDLast) < 0)
    {
      statusLEDDelta = 1000 - statusLEDLast + timeCheck;
    }
    else
    {
      statusLEDDelta = timeCheck - statusLEDLast;
    }

    if (statusLEDDelta >= theSetup->getStatusBlinkEvery())
    {
      theSetup->blinkStatusLED();
      statusLEDDelta = 0;
      statusLEDLast = timeCheck;
    }
  }
}

void saveConfigTimer(int timeCheck)
{
  if ((timeCheck - saveConfigLast) < 0)
  {
    saveConfigDelta = 60 - saveConfigLast + timeCheck;
  }
  else
  {
    saveConfigDelta = timeCheck - saveConfigLast;
  }

  if (saveConfigDelta >= CCAA_DEFAULT_SAVE_CONFIG_EVERY)
  {
    // Update config file too
    saveConfigLast = timeCheck;
    if (!theSetup->SaveConfig())
    {
      LOG_DEBUG("saveConfigTimer", "Failure to save config file");
    }
  }
}

void updateMotorTempTimer(int timeCheck)
{
  if ((timeCheck - updateMotorTempLast) < 0)
  {
     updateMotorTempDelta = 60 - updateMotorTempLast + timeCheck;
  }
  else
  {
    updateMotorTempDelta = timeCheck - updateMotorTempLast;
  }

  if (updateMotorTempDelta >= CCAA_DEFAULT_CHECK_MOTOR_TEMP_EVERY)
  {
    // First time through start temperature query
    if (!tempQueryStarted)
    {
      theRotator->updateMotorTemperature(false);
      tempQueryStarted = true;
    }
    else
    {
      // Retrieve and update temp 2nd time through
      updateMotorTempLast = timeCheck;
      tempQueryStarted = false;
      theRotator->updateMotorTemperature(true);
    }
  }
}

// Main setup
void setup()
{
  bool rotatorError = false;
  cheapocaaResetReason = esp_reset_reason();
  sleep(1);
  Serial.begin(115200);
  sleep(1);
  LOG_ALERT("setup","Initializing " << programName << ". FW: " << programVersion);
  
  theRotator = new CCAARotator();
  theSetup = new CCAASetup();
  
  LOG_DEBUG("Main-setup", "Load CheapoCAA configuration");
  if (!theSetup->LoadConfig())
  {
    LOG_ERROR("Main-setup", "Load Configuration Failure. Will continue on defaults.");
  }

  // Make sure rotator is disabled before WiFi is set up
  theRotator->setDisabled();

  // pinMode(CCAA_DEFAULT_STATUS_LED_PIN, OUTPUT);
  theSetup->blinkStatusLEDEvery(CCAA_DEFAULT_STATUS_BLINK);
  theSetup->statusLEDOn();

  LOG_DEBUG("Main-setup", "Setup WiFi");
  if (!theSetup->setupWiFi())
  {
    LOG_ERROR("Main-setup", "Wifi connection failure");
  }

  if (!theRotator->setEnabled())
  {
    rotatorError = true;
    LOG_ERROR("Main-setup", "Enable Rotator failure.");
  }

  setupServers();

  if (rotatorError)
  {
    theSetup->blinkStatusLEDEvery(50);
    theSetup->statusLEDOn();
    theSetup->statusLEDDelay(DISABLE_DELAY);
  }
  else
  {
    theSetup->statusLEDDelay( RESET_DELAY );
  }
  
  // Synchronize with RTC for scheduling
  milliLast = millis();
  secCount = milliLast/1000; //->getSecond();
  minCount = secCount/60;  //theSetup->getMinute();
}

// Main loop
void loop()
{
  // put your main code here, to run repeatedly:
  milliDelta = millis() - milliLast;
  if (milliDelta > 0)
  { // Only do things if loop >= 1 millisec
    milliCount = milliCount + milliDelta;
    milliLast = millis();

    // Set up elapsed millisec, sec, minutes
    if (milliCount >= 1000)
    {
      milliCount = 0;
      secCount++;
      if (secCount >= 60)
      {
        secCount = 0;
        minCount++;
        if (minCount >= 60)
          minCount = 0;
      }
    }

    // Do millisec timer items
    ledTimer(milliCount);    
    // End milliseconds check

    // Do seconds timer items
    if ((secCount - secLast) != 0)
    {
      secLast = secCount;
      
      theSetup->statusLEDDelay( DEC_DELAY );

      // call save config file timer
      saveConfigTimer(secCount);
      theRotator->homeRotator();
      theRotator->rotatorIsMovingCallback();
      // Check for ask to do HTTP OTA Update
#ifdef CCAA_ENABLE_HTTP_OTA
      updateFirmware();
#endif // CCAA_ENABLE_HTTP_OTA

      // call update motor temperature timer
      updateMotorTempTimer(secCount);
      // End Seconds check

      // Do minute timer items
      if ((minCount - minLast) != 0)
      {
        minLast = minCount;
      } // End Minutes check
    }
  }
}
