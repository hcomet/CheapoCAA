// ******************************************************************
// CheapoCAA Web Server and TCP API 
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAAWEBSRVR
#define MY_CCAAWEBSRVR
#include <Arduino.h>

const char* httpFirmwareUpdateAvailable(void);
void updateFirmware(void);
void setupHttpOTA();
void cleanupHttpOTA();

// Set up all servers - Web Server, TCP API Server & Alpaca Server
void setupServers(void);

#endif