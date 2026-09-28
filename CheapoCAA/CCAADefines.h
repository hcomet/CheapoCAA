// *************************************************************************************
// CheapoCAA defines
// Cheap and easy Camera Angle Adjuster
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// *************************************************************************************
// Before building configure the following in the defines below:
// 1 - Configure the PWM pins as appropriate for your ESP32
// 2 - Enable Basic Web Authentication and change the ID/Password
// 3 - Configure Network settings for WiFI (Can also be done through CCAAWiFi,json file )
// 4 - Set up a free OpenWeather API account and get an API Key
//
// Almost everything else has defaults that should be left alone and then configuration
// done through the Web based Configuration UI. http://cheapo.local/config
// *************************************************************************************
//
#ifndef MY_CCAADEFINES_H
#define MY_CCAADEFINES_H

#include <Arduino.h>

// *************************************************************************************
// Rotator configuration defaults
// *************************************************************************************
#define CCAA_DEFAULT_DRIVER_EN_PIN 7 // Pin to use for enabling the TMC2209 Driver
#define CCAA_DEFAULT_DRIVER_STEP_PIN 3 // Pin to use for the TMC2209 Step
#define CCAA_DEFAULT_DRIVER_DIR_PIN 1 // Pin to use for the TMC2209 Direction
#define CCAA_DEFAULT_MICRO_SWITCH_PIN 8 // Pin to use for the Micro Switch
#define CCAA_DEFAULT_DRIVER_SERIAL_PORT Serial0 // Hardware Serial port to use for the TMC2209 Driver
#define CCAA_DEFAULT_DRIVER_SERIAL_BAUD 115200 // Baud rate for the TMC2209 Driver
#define CCAA_DEFAULT_DRIVER_TX_PIN 43 // Pin to use for the TMC2209 UART TX
#define CCAA_DEFAULT_DRIVER_RX_PIN 44 // Pin to use for the TMC2209 UART RX
#define CCAA_DEFAULT_DRIVER_HOLD_CURRENT 15 // Default TMC2209 Hold Current (0-100)
#define CCAA_DEFAULT_DRIVER_RUN_CURRENT 55 // Default TMC2209 Run Current (0-100)
#define CCAA_DEFAULT_DRIVER_HOLD_DELAY 2 // Default TMC2209 Hold Delay
#define CCAA_DEFAULT_MOTOR_TEMPERATURE_PIN 6 // Pin to use for the Motor Temperature Sensor
#define CCAA_DEFAULT_CHECK_MOTOR_TEMP_EVERY 15 // Check motor temperature every x seconds

#define CCAA_DEFAULT_ROTATOR_STEPPER_STEPS 200 // Steps for one full rotation of the stepper motor
#define CCAA_DEFAULT_MOTOR_GEAR_TEETH_COUNT 16 // Motor Gear Teeth Count
#define CCAA_DEFAULT_ROTATOR_GEAR_TEETH_COUNT 190 // Rotator Gear Teeth Count
#define CCAA_DEFAULT_ROTATOR_MICRO_STEPS 16 // MICRO STEPS of the stepper motor
#define CCAA_DEFAULT_ROTATOR_MODE 0 // Default to normal mode (0 = Normal, 1 = Configure)
#define CCAA_DEFAULT_ROTATOR_SPEED ROTATOR_RATE_MEDIUM // Medium speed of the rotator (0 = Slow, 1 = Medium, 2 = Fast)
#define CCAA_DEFAULT_ROTATOR_ACCELERATION ROTATOR_RATE_MEDIUM // Medium acceleration of the rotator (0 = Slow, 1 = Medium, 2 = Fast)
#define CCAA_DEFAULT_ROTATOR_REVERSE_DIRECTION false // Default direction of the stepper motor (true = clockwise, false = counter-clockwise)
#define CCAA_DEFAULT_ROTATOR_BACKLASH 0 // Backlash in steps
#define CCAA_DEFAULT_ROTATOR_POSITION 0.0F // Default position of the rotator in degrees
#define CCAA_DEFAULT_ROTATOR_HOMING_DIRECTION -1 // Default home direction (1 = forward, -1 = reverse)
#define CCAA_DEFAULT_ROTATOR_HOMING_REPEATS 3 // Number of times to repeat homing to improve accuracy
#define CCAA_DEFAULT_HOMING_SWITCH_RELEASE_STEPS 100L // Default steps to move away to guarantee the micro switch is released when homing
#define CCAA_DEFAULT_ROTATOR_HOME_TYPE CCAA_ROTATOR_HOME_TO_ZERO // Default home type (0 = Zero, 1 = Offset, 2 = Determine)
#define CCAA_DEFAULT_ROTATOR_HOME_ON_POWER_UP false // Default home on power up (true = home on power up, false = do not home on power up)
#define CCAA_DEFAULT_ROTATOR_WRAP_POSITION CCAA_ROTATOR_WRAP_180_DEGREES // Default wrap position (0 = 0 degrees, 1 = 90 degrees, 2 = 180 degrees, 3 = 270 degrees)
#define CCAA_DEFAULT_ROTATOR_ACTIVE_DEGREES 390.0F // Number of degrees the rotator can move centered opposite the wrap position
#define CCAA_DEFAULT_MICRO_SWITCH_DEGREES 7.5F // Width of one slope of the micro switch stop on the rotator pulley in degrees.
#define MAXIMUM_GPIO_PIN_NUMBER 48 // Maximum GPIO pin number for ESP32 S3

// *************************************************************************************
// Builtin LED or other pin to use for Status LED.
// Status LED is used to show WiFi mode and config changes via blinks
// 1 second blink (500ms on/500ms off) is successful Station Mode - CCAA_DEFAULT_STATUS_BLINK
// 0.2 second blink (100ms on/100ms off) is fall back to Access Point Mode - CCAA_WIFI_AP_STATUS_BLINK
// Blink will continue for 10 seconds then turn off - CCAA_STATUS_LED_DELAY
// *************************************************************************************
#define CCAA_DEFAULT_STATUS_LED_PIN 48                     // Pin to use for Status LED
#define CCAA_DEFAULT_STATUS_BLINK 500          // every x millisec
#define CCAA_WIFI_AP_STATUS_BLINK 100          // every x millisec
#define CCAA_STATUS_LED_DELAY 10               // time until status LED is turned off in seconds (0 = infinite delay)
#define CCAA_STATUS_LED_BLINK_ON_CONFIG_CHANGE // Blink for delay time when config item changed
#define CCAA_STATUS_LED_BLINK_ON_POWER_CHANGE  // Blink for delay time when Power Output changes
//#define CCAA_REVERSE_HIGH_LOW                // Some ESP32-C3 seem to have onboard LEDs with High/Low reversed. Uncomment to reverse.
#ifdef CCAA_REVERSE_HIGH_LOW
#define CCAA_STATUS_LED_HIGH LOW
#define CCAA_STATUS_LED_LOW HIGH
#else
#define CCAA_STATUS_LED_HIGH HIGH
#define CCAA_STATUS_LED_LOW LOW
#endif

// *************************************************************************************
// Network configuration
// *************************************************************************************
#define CCAA_DEFAULT_HOSTNAME "cheapocaa"             // default hostname. Can also be set in CCAAWiFi.json
#define CCAA_DEFAULT_WIFI_SSID "defaultSSID"         // default SSID for STA mode. Can also be set in CCAAWiFi.json
#define CCAA_DEFAULT_WIFI_PASSWORD "defaultPassword" // default WiFi Password. Can also be set in CCAAWiFi.json
#define CCAA_DEFAULT_WIFI_AP_PASSWORD "cheapocaa"     // WiFi password for AP mode
#define CCAA_DEFAULT_WIFI_CONNECTATTEMPTS 15         // Number of times to try to connect to an AP when in STA mode
#define CCAA_DEFAULT_WIFI_TRYAPS 1                   // Number of times to cycle through APs when in STA mode
//#define CCAA_ENABLE_WIFI_TX_POWER_MOD WIFI_POWER_8_5dBm // Uncomment to adjust WiFi TX power if you are having connection issues

// *************************************************************************************
// *************************************************************************************
// ***********         DO NOT change anything below here.                    ***********
// *************************************************************************************
// *************************************************************************************

// *************************************************************************************
// Rotator related defines
// *************************************************************************************
#define CCAA_ROTATOR_MIN_POSITION 0.0F // Minimum position of the rotator in degrees
#define CCAA_ROTATOR_MAX_POSITION 360.0F  // Maximum position of the rotator
#define CCAA_ROTATOR_DEFAULT_POSITION 180.0F // Default position of the rotator in degrees
#define CCAA_DEFAULT_ROTATOR_WRAP_ANGLE 5.0F // Used to create a +/- wrap zone at the wrap position
#define CCAA_ROTATOR_MIN_ACTIVE_ZONE 180.0F // Minimum active zone in degrees
#define CCAA_ROTATOR_MAX_ACTIVE_ZONE 450.0F // 360 degrees plus 90 degree wrap zone

// Defaults for Web Authentication
#define CCAA_DEFAULT_WEB_ID "admin"       // Change to change logon ID
#define CCAA_DEFAULT_WEB_PASSWORD "admin" // Change to change logon password
#define CCAA_DEFAULT_WEB_REALM "CheapoCAA" // Change to change logon realm

// *************************************************************************************
// Configuration files
// *************************************************************************************
#define CCAA_CONFIG_FILE "/CCAAConfig.json"
#define CCAA_WIFI_CONFIG "/CCAAWiFi.json"
#define CCAA_DEFAULT_SAVE_CONFIG_EVERY 5  // in seconds
#define CCAA_SAVE_POSITIONS "/CCAASaved.json" // saved rotator positions file

// *************************************************************************************
// Configure Web services
// *************************************************************************************
#define CCAA_DEFAULT_WEBSRVR_PORT 80
#define CCAA_DEFAULT_TCP_SERVER_PORT 58000U // Port used for the TCP based API
#define CCAA_DEFAULT_TCP_SERVER_STATE 1    // 0 = Off, 1 = On

// *************************************************************************************
// Configure Ascom Alpaca Service
// *************************************************************************************
#define CCAA_DEFAULT_ALPACA_SERVER_STATE 0  // 0 = Off, 1 = On
#define CCAA_DEFAULT_ALPACA_UDP_PORT 32227U // Alpaca UDP device discovery port
#define CCAA_DEFAULT_ALPACA_TCP_PORT 11111U // Alpaca API Server TCP port (Cannot be the same as WEBSRVR or TCP_SERVER port)
#define CCAA_DEFAULT_ALPACA_UDP_PACKET_SIZE 64 // Packet size/buffer for discovery response

// Command post processing queue support
// Some API commands may auto generate post processing actions such as weather queries or 
// power output updates. These may cause long command transactions. If the API client is 
// making many asynchronous calls to the API and those cause long transactions then the 
// AsyncTCP queue can be overwhelmed and prevent the ESP32 watchdog timer from getting
// enough time causing panic crashes. Enabling this queue will cause the post processing
// actions to be put in a queue that is cleared every CCAA_RUNCMDQUEUE_EVERY msec.
// For situations where API calls are synchronously called (ie: HTML embedded or the INDI 
// driver) the queue is not needed. This is the default which is disabled. For a situation
// where asynchronous calls are not limited (ie: the Web Sockets javascript client) then it
// should be enabled. Enabling Web Sockets will automatically enable the queue.
//#define CCAA_ENABLE_CMDQUEUE         // Uncomment to enable command post processing queue
#define CCAA_RUNCMDQUEUE_EVERY 10    // run command queue every x msec

// For Web based updates using HTTP OTA
#define CCAA_ENABLE_HTTP_OTA   // Comment out to disable HTTP OTA Support if enabled esp32FOTA library is required
#define CCAA_DEFAULT_HTTP_OTA_URL "https://hcomet.github.io/CheapoCAA/httpOtaManifest.json" // URL for Web based firmware updates
#ifdef CCAA_ENABLE_HTTP_OTA
#define CCAA_NO_FW_UPDATE_RESPONSE "NOFWUPDATE"
#define CCAA_HTTP_OTA_ROOT_CA_FILE "/root_ca.pem"     // Can be placed in the data partition to override the default below
#define WEB_OTA_ROOT_CA \
"-----BEGIN CERTIFICATE-----\n" \
"MIIF3jCCA8agAwIBAgIQAf1tMPyjylGoG7xkDjUDLTANBgkqhkiG9w0BAQwFADCB\n" \
"iDELMAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0pl\n" \
"cnNleSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNV\n" \
"BAMTJVVTRVJUcnVzdCBSU0EgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAw\n" \
"MjAxMDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNV\n" \
"BAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVU\n" \
"aGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBSU0EgQ2Vy\n" \
"dGlmaWNhdGlvbiBBdXRob3JpdHkwggIiMA0GCSqGSIb3DQEBAQUAA4ICDwAwggIK\n" \
"AoICAQCAEmUXNg7D2wiz0KxXDXbtzSfTTK1Qg2HiqiBNCS1kCdzOiZ/MPans9s/B\n" \
"3PHTsdZ7NygRK0faOca8Ohm0X6a9fZ2jY0K2dvKpOyuR+OJv0OwWIJAJPuLodMkY\n" \
"tJHUYmTbf6MG8YgYapAiPLz+E/CHFHv25B+O1ORRxhFnRghRy4YUVD+8M/5+bJz/\n" \
"Fp0YvVGONaanZshyZ9shZrHUm3gDwFA66Mzw3LyeTP6vBZY1H1dat//O+T23LLb2\n" \
"VN3I5xI6Ta5MirdcmrS3ID3KfyI0rn47aGYBROcBTkZTmzNg95S+UzeQc0PzMsNT\n" \
"79uq/nROacdrjGCT3sTHDN/hMq7MkztReJVni+49Vv4M0GkPGw/zJSZrM233bkf6\n" \
"c0Plfg6lZrEpfDKEY1WJxA3Bk1QwGROs0303p+tdOmw1XNtB1xLaqUkL39iAigmT\n" \
"Yo61Zs8liM2EuLE/pDkP2QKe6xJMlXzzawWpXhaDzLhn4ugTncxbgtNMs+1b/97l\n" \
"c6wjOy0AvzVVdAlJ2ElYGn+SNuZRkg7zJn0cTRe8yexDJtC/QV9AqURE9JnnV4ee\n" \
"UB9XVKg+/XRjL7FQZQnmWEIuQxpMtPAlR1n6BB6T1CZGSlCBst6+eLf8ZxXhyVeE\n" \
"Hg9j1uliutZfVS7qXMYoCAQlObgOK6nyTJccBz8NUvXt7y+CDwIDAQABo0IwQDAd\n" \
"BgNVHQ4EFgQUU3m/WqorSs9UgOHYm8Cd8rIDZsswDgYDVR0PAQH/BAQDAgEGMA8G\n" \
"A1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAFzUfA3P9wF9QZllDHPF\n" \
"Up/L+M+ZBn8b2kMVn54CVVeWFPFSPCeHlCjtHzoBN6J2/FNQwISbxmtOuowhT6KO\n" \
"VWKR82kV2LyI48SqC/3vqOlLVSoGIG1VeCkZ7l8wXEskEVX/JJpuXior7gtNn3/3\n" \
"ATiUFJVDBwn7YKnuHKsSjKCaXqeYalltiz8I+8jRRa8YFWSQEg9zKC7F4iRO/Fjs\n" \
"8PRF/iKz6y+O0tlFYQXBl2+odnKPi4w2r78NBc5xjeambx9spnFixdjQg3IM8WcR\n" \
"iQycE0xyNN+81XHfqnHd4blsjDwSXWXavVcStkNr/+XeTWYRUc+ZruwXtuhxkYze\n" \
"Sf7dNXGiFSeUHM9h4ya7b6NnJSFd5t0dCy5oGzuCr+yDZ4XUmFF0sbmZgIn/f3gZ\n" \
"XHlKYC6SQK5MNyosycdiyA5d9zZbyuAlJQG03RoHnHcAP9Dc1ew91Pq7P8yF1m9/\n" \
"qS3fuQL39ZeatTXaw2ewh0qpKJ4jjv9cJ2vhsE/zB+4ALtRZh8tSQZXq9EfX7mRB\n" \
"VXyNWQKV3WKdwrnuWih0hKWbt5DHDAff9Yk2dDLWKMGwsAvgnEzDHNb842m1R0aB\n" \
"L6KCq9NjRHDEjf8tM7qtj3u1cIiuPhnPQCjY/MiQu12ZIvVS5ljFH4gxQ+6IHdfG\n" \
"jjxDah2nGN59PRbxYvnKkKj9\n" \
"-----END CERTIFICATE-----\n" \
""
#else
#define CCAA_NO_FW_UPDATE_RESPONSE "NOSUPPORT"
#endif  // CCAA_ENABLE_HTTP_OTA


// units - HTML Escaped
#define CCAA_UNITS_DEGREES "&deg;"
#define CCAA_UNITS_DEGREES_C "&deg;C"
#define CCAA_UNITS_PERCENT "&percnt;"
#define CCAA_UNITS_MILLISEC "msec"
#define CCAA_UNITS_SECOND "sec"
#define CCAA_UNITS_MINUTE "min"
#define CCAA_UNITS_NONE ""

#define CCAA_NA "--"
#define CCAA_BLANK ""

// *************************************************************************************
// CheapoCAA Commands
// *************************************************************************************
#define CCAA_CMD_TMFL 0   // Filelist
#define CCAA_CMD_FW 1    // firmware version
#define CCAA_CMD_HP 2    // Heap size
#define CCAA_CMD_LFS 3   // LittleFS remaining space
#define CCAA_CMD_UPT 4  // Uptime
#define CCAA_CMD_LEDP 5   // Status LED GPIO pin
#define CCAA_CMD_STPP 6 // STEP GPIO pin
#define CCAA_CMD_DIRP 7 // DIR GPIO pin
#define CCAA_CMD_ENP  8 // EN GPIO pin
#define CCAA_CMD_TXP  9 // Hardware Serial TX GPIO pin
#define CCAA_CMD_RXP  10 // Hardware Serial RX GPIO pin
#define CCAA_CMD_MTPP 11 // Motor Temperature Sensor GPIO pin
#define CCAA_CMD_MTP 12 // Motor Temperature (degrees C)
#define CCAA_CMD_WIFI 13  // WIFI mode AP (Access Point) or STA (Station Mode)
#define CCAA_CMD_IP 14    // IP Address
#define CCAA_CMD_HN 15    // Host name
#define CCAA_CMD_RCUR 16 // Driver Run Current (0-100)
#define CCAA_CMD_HCUR 17 // Driver Hold Current (0-100)
#define CCAA_CMD_RSTR 18     // Rotator Steps per full rotation (Calculated)
#define CCAA_CMD_MSTS 19 // Motor Steps for one full rotation
#define CCAA_CMD_MGTC 20 // Motor Gear Teeth Count
#define CCAA_CMD_RGTC 21 // Rotator Gear Teeth Count
#define CCAA_CMD_RGR 22 // Gear Ratio of stepper motor to rotator
#define CCAA_CMD_MCST 23 // Micro Steps of the stepper motor
#define CCAA_CMD_RTMD 24 // Rotator Mode: 0=Normal, 1=Setup
#define CCAA_CMD_SADJ 25 // Rotator Step Adjustment in steps
#define CCAA_CMD_BKLS 27 // Backlash in steps
#define CCAA_CMD_RPOS 28 // Rotator Position in degrees
#define CCAA_CMD_RWP 29 // Wrap position to prevent wire wrapping (0=0, 1=90, 2=180, 3=270 degrees from HOME) 
#define CCAA_CMD_RHOM 30 // Rotator goto home (0 = Normal, 1 = Reverse)
#define CCAA_CMD_RMSP 31 // Rotator Micro Switch Pin
#define CCAA_CMD_RSPD 33 // Rotator Speed: High, Medium, Low (0-2)
#define CCAA_CMD_RACC 34 // Rotator Acceleration: High, Medium, Low (0-2)
#define CCAA_CMD_RR 35 // Rotator Reverse (0 = Normal, 1 = Reverse)
#define CCAA_CMD_RGTP 36 // Rotator go to position (degrees)
#define CCAA_CMD_RRST 37 // Rotator Raw Steps (Get for value, Set move to value position in steps)
#define CCAA_CMD_RABP 38 // Rotator Absolute Position (Get for value, Set move to value position in degrees)
#define CCAA_CMD_RMVG 39 // Rotator moving (0 = Not Moving, 1 = Moving)
#define CCAA_CMD_RHMT 40 // Rotator Home Type (0 = Zero, 1 = Offset, 2 = Determine)
#define CCAA_CMD_RHMD 41 // Rotator Home Direction (0 = Forward, 1 = Reverse)
#define CCAA_CMD_RHOS 42 // Rotator Home Offset (in steps)
#define CCAA_CMD_RHOP 43 // Rotator Home on Power Up (0 = false, 1 = true)
#define CCAA_CMD_RHMG 44 // Rotator currently homing (0 = Not Homing, 1 = Homing)
#define CCAA_CMD_RACZ 45 // Rotator Active Zone in degrees
#define CCAA_CMD_RABM 49 // Rotator Abort Move
#define CCAA_CMD_PWDH 50   // Password Hash
#define CCAA_CMD_LEDH 51   // Status LED High, if 44 then HIGH = 45 if 46 then HIGH = 47 (LOW is opposite)
#define CCAA_CMD_FWUP 52   // Firmware Update GET returns 49=yes 50=no POST initiates update PWD Hash required
#define CCAA_CMD_UURL 53   // Update URL - points to the HTTP OTA update manifest.json
#define CCAA_CMD_TCPS 55   // TCP API Server State (0 = Off, 1 = On) - default On
#define CCAA_CMD_TCPP 56   // TCP API Server port - default 58000
#define CCAA_CMD_ALPS 60   // Ascom Alpaca Server State (0 = Off, 1 = On) - default Off
#define CCAA_CMD_ALPU 61   // Ascom Alpaca Server UDP Discovery Port (unsigned int) - default 32227
#define CCAA_CMD_ALPP 62   // Ascom Alpaca Server Port (unsigned int) - default 11111
#define CCAA_CMD_ALDI 63   // Ascom Alpaca unique Device ID - string representation of the ESP32 MAC

// *************************************************************************************
// Defines for Logging via EasyLogger
// This LOG_LEVEL can be set to LOG_LEVEL_EMERGENCY, LOG_LEVEL_ALERT, LOG_LEVEL_CRITICAL
// LOG_LEVEL_ERROR, LOG_LEVEL_WARNING, LOG_LEVEL_NOTICE, LOG_LEVEL_INFO, LOG_LEVEL_DEBUG
// in order to filter out the lowest level information.
// If set to LOG_LEVEL_NONE, no logging will be done.
// If not defined the the level will default to LOG_LEVEL_DEBUG. Everything will get logged
// *************************************************************************************

#define LOG_LEVEL LOG_LEVEL_INFO
//#define LOG_FILTER "setupServers,handleAlpacaManagement,processAlpacaGetCommand,processAlpacaPutCommand,isValidFloat"
//#define LOG_FILTER_EXCLUDE "processor,getCmdProcessor,SaveConfig,handleGetValue,_writeStatusLED"

/* LOG_FORMATTING can be set to LOG_FORMATTING_HMS, LOG_FORMATTING_MILLIS or LOG_FORMATTING_NOTIME
   If not defined, the standard will be LOG_FORMAT_HMS */

#define LOG_FORMATTING LOG_FORMATTING_HMS

/* If you want to direct output to a port other than Serial or softserial (eg Serial2) you can define LOG_OUTPUT
   If nothing is defined log will output to Serial */
#define LOG_OUTPUT Serial
#endif
