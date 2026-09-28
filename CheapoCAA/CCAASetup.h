// ******************************************************************
// CheapoCAA Setup and configuration
// Also provides configuration load and save
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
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
        bool saveSavedPositions( String savedPositionsJson );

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
        const char*     getDeviceId() {return this->_deviceId;};
        const char*     getHttpOTAURL() {return this->_httpOTAURL;};
        bool            getTcpApiServerState() {return this->_tcpApiServerState;};
        unsigned int    getTcpApiPort() {return this->_tcpApiServerPort;};
        bool            getAlpacaServerState() {return this->_alpacaServerState;};
        unsigned int    getAlpacaTcpPort() {return this->_alpacaTcpPort;};
        unsigned int    getAlpacaUdpPort() {return this->_alpacaUdpPort;};

        // setters
        void    setPasswordHash( String pwdHash );
        void    setStatusLEDPin( int pin );
        void    setStatusLEDHigh( int highValue );
        void    setHttpOTAURL( String url ) {strlcpy(this->_httpOTAURL, url.c_str(), sizeof(this->_httpOTAURL));};
        void    setTcpApiServerState( bool onOff, bool start = true );
        bool    setTcpApiPort(unsigned int port, bool restart = true );
        void    setAlpacaServerState( bool onOff, bool start = true );
        bool    setAlpacaTcpPort(unsigned int port, bool restart = true );
        bool    setAlpacaUdpPort(unsigned int port, bool restart = true );
      
        
     private:
        bool _connectWiFi(void);
        void _loadDefaults(void);
        void _writeStatusLED(uint8_t value);
        int _readStatusLED(void);
        void _setDeviceId();

        CCAAWiFiConfig   _wifiConfig;
        bool            _inWiFiAPMode;
        int             _statusLEDPin;
        int             _statusBlinkEvery;
        bool            _statusLEDEnabled;
        int             _statusLEDDelay;
        bool            _statusLEDDelayEnabled;
        bool            _statusLEDHigh;
        char            _IPAddress[16];
        char            _deviceId[13];  // MAC Address
        char            _passwordHash[64];
        bool            _configUpdated; 
        char            _httpOTAURL[256];
	JsonDocument    _backupWiFiConfig; 
	JsonDocument    _backupSavedPositions;
        bool            _tcpApiServerState = CCAA_DEFAULT_TCP_SERVER_STATE;
        unsigned int    _tcpApiServerPort = CCAA_DEFAULT_TCP_SERVER_PORT;
        bool            _alpacaServerState = CCAA_DEFAULT_ALPACA_SERVER_STATE;
        unsigned int    _alpacaTcpPort = CCAA_DEFAULT_ALPACA_TCP_PORT;
        unsigned int    _alpacaUdpPort = CCAA_DEFAULT_ALPACA_UDP_PORT;         
};
#endif // MY_CCAASETUP_H