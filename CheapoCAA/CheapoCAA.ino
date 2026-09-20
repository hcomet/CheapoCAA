// ******************************************************************
// CheapoCAA main
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
//
// Look at CCAADefines.h to configure ESP32 and WiF before building
//
// ******************************************************************
#include <Arduino.h>
#include <TimeLib.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAAWebSrvr.h"
#include "CCAAVars.h"
#include "CCAARotator.h"
#include "CCAASetup.h"
#if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
#include "CCAACommands.h"
#endif

char programName[] = "CheapoCAA"; // Program name
char programVersion[] = "0.0.1";  // program version

CCAASetup *theSetup; // main setup class
CCAARotator *theRotator;
//ESP32Time *theTime;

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

#if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
// run command queue timer in msec only for Web Sockets enabled
int runCmdQueueDelta = 0;
int runCmdQueueLast = 0;
#endif

// Save configuration check in seconds
int saveConfigDelta = 0;
int saveConfigLast = 0;

// Update motor temperature in seconds
int updateMotorTempDelta = 0;
int updateMotorTempLast = 0;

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

#if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
void runCmdQueueTimer(int timeCheck)
{

    if ((timeCheck - runCmdQueueLast) < 0)
    {
      runCmdQueueDelta = 1000 - runCmdQueueLast + timeCheck;
    }
    else
    {
      runCmdQueueDelta = timeCheck - runCmdQueueLast;
    }

    if (runCmdQueueDelta >= CDC_RUNCMDQUEUE_EVERY)
    {
      runCmdPostProcessQueue();
      runCmdQueueLast = timeCheck;
    }
}
#endif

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
      LOG_ALERT("saveConfigTimer", "Failure to save config file");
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
    // Update config file too
    updateMotorTempLast = timeCheck;
    theRotator->updateMotorTemperature();
  }
}

// Main setup
void setup()
{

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

  theRotator->setEnabled();

  setupServers();

  theSetup->statusLEDDelay( RESET_DELAY );
  
  // Synchronize with RTC for scheduling
  milliLast = millis();
  secCount = milliLast/1000; //->getSecond();
  minCount = secCount/60;  //theSetup->getMinute();

  #if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
  clearCmdPostProcessQueue();
  #endif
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
#if defined(CCAA_ENABLE_CMDQUEUE) || defined(CDC_ENABLE_WEB_SOCKETS)
    runCmdQueueTimer(milliCount);
#endif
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

        // call weather query timer
        //weatherQueryTimer(minCount);

        // call update controller timer
        //controllerUpdateTimer(minCount);

      } // End Minutes check
    }
  }
}
