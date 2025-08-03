// ******************************************************************
// CheapoCAA Setup and configuration
// Also provides configuration load and save
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2025. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAASETUP_H
#define MY_CCAASETUP_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include "CCAADefines.h"
#include "CCAAVars.h"

struct CCAAWiFiConfig {
                char hostname[64];
                int  connectAttempts;
                int  tryAPs;
                char ssid[32];
                char password[32];
};

enum statusLEDDelayCmd
{
        INC_DELAY,
        DEC_DELAY,
        RESET_DELAY,
        DISABLE_DELAY,
        ZERO_DELAY
};

class CCAASetup
{
    public:
        CCAASetup(void);
        bool setupWiFi(void);
        bool saveWiFiConfig( String wifiConfigJson );
        bool LoadConfig(void);
        bool SaveConfig(void);
        void resetConfigUpdated() { this->_configUpdated = false; };
        bool getConfigUpdated() { return this->_configUpdated; };
        void setConfigUpdated() { this->_configUpdated = true; this->statusLEDOn();};
        bool backupConfig();  // Call before overwriting data partition
        bool restoreConfig(); // Must be called after overwriting data partition

        // status LED
        void    blinkStatusLED();
        void    statusLEDOn();
        void    statusLEDOff();
        void    blinkStatusLEDEvery( int blinkEvery );
        void    statusLEDDelay( statusLEDDelayCmd cmd );
        int     getStatusLEDDelay() { return this->_statusLEDDelay;};
        bool    statusLEDDelayComplete();
        int     getStatusBlinkEvery();

        // getters
        const char*     getPasswordHash() {return this->_passwordHash;};
        int             getStatusLEDPin() {return this->_statusLEDPin;};
        int             getStatusLEDHigh() {return (int)this->_statusLEDHigh;};
        bool            getInWiFiAPMode() {return this->_inWiFiAPMode;};
        const char*     getWiFiHostname() {return this->_wifiConfig.hostname;};
        const char*     getIPAddress() {return this->_IPAddress;};
        const char*     getHttpOTAURL() {return this->_httpOTAURL;};

        // setters
        void    setPasswordHash( String pwdHash );
        void    setStatusLEDPin( int pin );
        void    setStatusLEDHigh( int highValue );
        void    setHttpOTAURL( String url ) {strlcpy(this->_httpOTAURL, url.c_str(), sizeof(this->_httpOTAURL));};

        // Time related helpers
        // All return in local time based on time values in CCAALocation
        // Will convert from GMT to Local if time_t returned
        // Sting formats as follows:
        // Date Time format string
        /* Check
#define CCAA_MAX_DATETIME_STRING 26
#define CCAA_DATE "%s, %s %02d %4d" // DDD, MMM dd yyyy ie: Mon, Jan 01, 2024
#define CCAA_TIME "%02d:%02d:%02d"  // hh:mm:ss ie: 22:00:00 in 24 hour time
#define CCAA_DATE_TIME "%s, %s %02d %4d %02d:%02d:%02d" // DDD, MMM dd yyyy hh:mm:ss
        String getDateTime( );
        String getDateTime( time_t t );
        String getDate( );
        String getDate( time_t t );
        String getTime( );
        String getTime( time_t t );
        int    getSecond();
        int    getMinute();
*/
        
        
     private:
        bool _connectWiFi(void);
        void _loadDefaults(void);
        void _writeStatusLED(uint8_t value);
        int _readStatusLED(void);

        CCAAWiFiConfig   _wifiConfig;
        bool            _inWiFiAPMode;
        int             _statusLEDPin;
        int             _statusBlinkEvery;
        bool            _statusLEDEnabled;
        int             _statusLEDDelay;
        bool            _statusLEDDelayEnabled;
        bool            _statusLEDHigh;
        char            _IPAddress[16];
        char            _passwordHash[64];
        bool            _configUpdated; 
        char            _httpOTAURL[256];
	JsonDocument    _backupWiFiConfig;          
};
#endif // MY_CCAASETUP_H