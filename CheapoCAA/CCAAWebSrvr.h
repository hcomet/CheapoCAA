// ******************************************************************
// CheapoCAA Web Server and TCP API 
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAAWEBSRVR
#define MY_CCAAWEBSRVR
#include <Arduino.h>
//#include <AsyncUDP.h>
//#include <AsyncTCP.h>
//#include <ESPAsyncWebServer.h>
//#include "CCAADefines.h"

// Webserver and TCP for Web UI and API
//class CCAAWebServer;
//class CCAATCPServer;
//class CCAAUDPServer;

void setupServers(void);

const char* httpFirmwareUpdateAvailable(void);
void updateFirmware(void);
void setupHttpOTA();
void cleanupHttpOTA();

#endif