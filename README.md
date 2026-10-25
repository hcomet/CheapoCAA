
# ![CheapoCAA Logo](images/header.png)

# Introducing CheapoCAA
The Cheapo Camera Angle Adjustor (CheapoCAA) is a do-it-yourself astrophotography camera rotator. Similar to the [CheapoDC](https://github.com/hcomet/cheapodc) the goal was to create a project that is "cheap and easy" to build. The CheapoCAA uses off the shelf modules to minimize the complexity of the electronics build. However, compared to the CheapoDC, the CheapoCAA is both a more complex and more expensive project due to the mechanical requirements of a camera rotator. You should be able to build the CheapoCAA for less than US$100.

CheapoCAA capabilities include:

* Provides a step size around 0.01&deg; of rotation with an achievable accuracy of 0.1&deg;
* no coding or Arduino IDE experience necessary with both [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) and [HTTP OTA Update](https://hcomet.github.io/CheapoCAA/CheapoCAAWebUpdate.html) support
* Comprehensive [Web UI](#web-ui) for configuration and control
* Extensive [API](#cheapocaa-api) for integration with 3rd party products
* [INDI](https://www.indilib.org/) and [StellarMate](https://stellarmate.com/) support
* Built in [ASCOM Alpaca](https://ascom-standards.org/About/Overview.htm) support

The CheapoCAA is built around an AliExpress manual camera rotator housed in a 3D printed case and automated using a stepper motor controled by an ESP32-S3.
The CheapoCAA uses the following components:

* AliExpress manual Camera Angle Adjuster, &LT; US$40.
* ESP32-S3 Super Mini module and ESP32-S3 Super Mini expansion board, &LT; US$10.
* Adafruit TMC2209 Stepper Motor Driver Breakout Board, &LT; US$10.
* NEMA 17 Stepper Motor, &LT; US$10.
* LM2596 Buck Converter Module, &LT; US$2.
* Assorted 6mm GT2 pulleys and a belt, &LT; $US10.
* 3D printed components and screws to assemble the rotator, $LT; US$10.

Read the [build document](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for detailed information on the hardware components required to complete the project.

## Web UI

CheapoCAA comes with a Web UI that supports basic web authentication. The default is "admin" for both username and password. The password can (and should) be changed on the WebUI [Rotator Configuration](#cheapocaa-rotator-configuration) page. TLS (or HTTPS) is not supported. Security is minimal with the intention to provide a deterrent to someone easily doing an OTA upgrade to the firmware or uploading files to the LittleFS partition.

The Web UI has 3 main pages, a rotator control page, a rotator configuration page, and a file management page.

### CheapoCAA Rotator Control

The Rotator Control page provides access to the CheapoCAA postioning, movement, homing and wire wrap controls.

![Rotator Controls](images/controls.png)

#### Rotator Position Widget

At the top of the page is a widget that displays the:
* 

### CheapoCAA Rotator Configuration

The Rotator Configuration page provides access to all the parameters needed to configure the CheapoCAA.

![Rotator Configuration](images/configuration.png)

#### WiFi Configuration

Shows current network information and allows you to configure the hostname and WiFi access point to use for network access. CheapoCAA can be configured to step through multiple access points to make a WiFi connection.

* **Network Information**
  * WiFi Mode: STA = Station Mode, AP = Access Point Mode.
  * Hostname: Current active hostname. If updated a reboot is required to see the new hostname.  
  **Note:** Changing the hostname will also change the SSID for the device when in Access Point Mode.
  * IP Address.
* **Configure WiFi**
  * Name: Allows you to pick an access point for editing the password. Or select `Add WiFi` to add an access point.
  * SSID: Is the access point SSID point to add or edit. To delete an access point, blank out the SSID and click **Update**.
  * Password: Is the password for the access point. **Show Password** will only work for adding a new WiFi access point.

Changes to any of the WiFi Configuration settings require a reboot to take effect.

#### Change Password

Changing the default password of ***admin*** to your own password is recommended. Note that you will need to re-flash your device to reset the password to ***admin*** if you forget your password. 

#### GPIO Configuration

Set the ESP32-S3 pins to use for connecting to the TMC2209 stepper driver, DS1820 temperature sensor and homing microswitch. Values may be from -1 to 48. A value of -1 will disable the attached function.

* **Stepper Step:** Set the ESP32-S3 pin used to connect to the TMC2209 **STEP** pin. Default is pin ***2***.

* **Stepper Dir:** Set the ESP32-S3 pin used to connect to the TMC2209 **DIR** pin. Default is pin ***1***.

* **Stepper Enable:** Set the ESP32-S3 pin used to connect to the TMC2209 **EN** pin. Default is pin ***7***.

* **Homing Switch:** Set the ESP32-S3 pin used to connect to the Homing Switch. Default is pin ***8***.

* **UART0 TX:** Set the ESP32-S3 pin used to connect to the TMC2209 **UART** pin. Default is pin ***43***. **(Do not change)**

* **UART0 RX:** Set the ESP32-S3 pin used to connect to the TMC2209 **UART** pin. Default is pin ***44***. **(Do not change)**

* **Motor Temperature:** Set the ESP32-S3 pin used to connect to the DS1820 **DQ** pin. Default is pin ***6***.

* **Status LED:** Set the ESP32-S3 pin used to connect to the status LED. Default is pin ***48*** which connects to the ESP32-S3 Supermini on-board LED.

* **Status LED High:** Select from **1** or **0** to indicate valued used to trigger the LED to be on (High). Default is ***1***.

#### Rotator Mechanical and Stepper Configuration

##### Mechanical Configuration

* **Motor Steps:** The number of full steps required by the stepper motor to complete a full 360&deg; rotation. 1.8&deg;/step motors have 200 steps per full rotation. Default is ***200***.

* **Micro Steps:** Micro step setting to be used by the TMC2209 stepper driver. Default is ***16 Micro Steps/Step** is the default. Increasing the micro steps/step can reduce the turning torque of the rotator.

* **Motor Tooth Count:** Number of teeth on the stepper motor drive pulley. Default is ***16***.

* **Rotator Tooth Count:** Number of teeth on the rotator drive pulley. Default is **190**.

* **Gear Ratio:** The calculated ration of rotator tooth count to motor tooth count. Using the defaults will provide a value of ***11.875***

* **Rotator Mode:** The rotator may be in either ***Normal Mode*** or ***Calibration Mode***.
  
  * ***Normal Mode*** is the default and the rotator will reset to ***Normal Mode*** when booted. 
  * ***Calibration Mode*** is used to help configure the rotator. When in ***Calibration Mode*** the wire wrap settings will be ignored so that full rotations may be executed. Also, the **Home** function will perform a calibration function to determin the actual steps required for a full rotation. Details on using ***Calibration Mode*** are in the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html).

* **Rotator Step Adjustment:** Used to adjust the calculated steps per rotation to the actual steps per rotation. This can be automatically determine using ***Calibration Mode***. Default is ***0***.

* **Total Rotator Steps:** A calculated value determined by the mechanical settings plus the **Rotator Step Adjustment**. Default values provide a value of ***38000***.

* **Backlash:** The backlash in steps when reversing directions of rotation. Default is ***0***.

##### Stepper Driver Configuration

* **Driver Run Current:** The percent of available current used to drive the stepper motor when moving. Default is ***55***. See the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for details on setting this value.
  
* **Driver Hold Current:** The percent of available current used to hold the stepper motor in place when not moving. Default is ***15***. See the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for details on setting this value.

* **Motor Temperature:** The temperature, in &deg;C,  provided by the DS1820 temperature probe attached to the stepper motor. A value of ***-127.0*** indicates the probe is either not configured properly or malfunctioning.

#### TCP API Server Configuration

* **TCP API Server Port:** The TCP port that the TCP API server is listening on for API calls. May be a value from 1 to 65535 and cannot be the same as the Alpaca Server TCP Port. Default is ***58000***.

* **TCP API Server State:** May be either ***On*** if the server is running or ***Off*** if the server is disabled. Default is ***On***.

#### Ascom Alpaca Configuration

* **Alpaca Discovery UDP Port:** The UDP port that the Alpaca server is listening on for Alpaca discover calls. May be a value from 1 to 65535. The Ascom Alpaca standard specifies 32227 as the default. Default is ***32227***.

* **Alpaca Server TCP Port:** The TCP port that the AlpacaI server is listening on for Alpaca API calls. May be a value from 1 to 65535 and cannot be the same as the TCP API Server Port. Default is ***11111***.

* **Alpaca Server State:** May be either ***On*** if the server is running or ***Off*** if the server is disabled. Default is ***Off***.

#### Firmware Update

CheapoCAA supports two methods for updating firmware.

1. **Web OTA Update:** Will indicate when a new release is available and then allow for an HTTP based OTA update. This will update both the firmware and data partitions while preserving your configuration settings. No software or Arduino IDE knowledge is required for this update method. Please consult the [Web OTA Update FAQ](https://hcomet.github.io/CheapoCAA/CheapoCAAWebUpdate.html) for details.
2. **Manual OTA Update:** Allows for an OTA update to firmware that has been compiled and built on your own machine. This only updates the data partition. You will need to manually update the files in the data partition using the [File Management UI](#cheapocaa-file-management). Some Arduino IDE knowledge may be required for this method.

Firmware update progress will be shown in the **Update Progress** section of the UI.

#### Reboot Device

Used to remotely reboot the CheapoCAA.

### CheapoCAA File Management

![CheapoCAA Device Management](images/filemanagement.png)  

The CheapoCAA uses LittleFS for file storage on the ESP32. Although LittleFS supports directories as well as files CheapoCAA uses a flat structure and all files are managed at the root. The file management page supports **Upload**, **Download** and **Delete** functions. **Upload** supports multi-select to allow for multiple files to be uploaded at once.

Use the **Download** function to backup the configuration files, ***CCAAConfig.json***, ***CCAAWiFi.json*** and ***CCAASaved.json***, when needed.

## CheapoCAA API

The CheapoCAA provides API access to all configuration and data items available through the [Web UI](/README.md#web-ui). There is no authentication support in the API, but the API also does not support firmware OTA updates or file management. These can only be done through the Web UI.

CheapoCAA supports two API mechanisms:

1. TCP API using JSON syntax
2. Basic Web API utilizing HTTP POST

The APIs use the same commands which are listed in the top of [CCAAommands.cpp](/CheapoCAA/CCAACommands.cpp). Commands are 2 to 4 character strings. For each command there is a map indicating:

* the number of the command,
* whether or not the value associated with the command is to be saved or loaded using the CDCConfig.json file,
* units used for the value. Units are HTML or JSON formatted and may be:
  * None: empty string.
  * Degrees Celsius: "\&deg;C"
  * Decimal Degrees: "\&deg;"
  * Percent: "\&percnt;"
  * Milliseconds: "msec"
  * Seconds: "sec"
  * Minutes: "min"
  * JSON ENUM, for enumerated values like Controller Mode.
    * ie: "{"Mode":["Automatic","Manual","Off"]}"

The table below provides a list of the commands, but the code is the final correct source of truth here.

* String maximum lengths are identified in the table.
* Floats are rounded to 2 decimal places.

### CheapoCAA Commands

|Command|Setter|Units|Type|Description|
|:------:|:---:|-----|----|-----------|
|TMFL|&cross;|HTML|String| Filelist|
|FW|&check;|None|String| firmware version|
|HP|&cross;|Bytes|Integer| Heap size|
|LFS|&cross;|Bytes|Integer| LittleFS remaining space|
|UPT|&cross;|Seconds|Integer| Uptime in seconds|
|LEDP|&check;|None|Integer| Status LED GPIO pin|
|STPP|&check;|None|Integer| STEP GPIO pin|
|DIRP|&check;|None|Integer| DIR GPIO pin|
|ENP|&check;|None|Integer| EN GPIO pin|
|TXP|&check;|None|Integer| Hardware Serial TX GPIO pin|
|RXP|&check;|None|Integer| Hardware Serial RX GPIO pin|
|MTPP|&check;|None|Integer| Motor Temperature Sensor GPIO pin|
|MTP|&cross;|&deg;C |Float | Motor Temperature (degrees C)|
|WIFI|&cross;|None|String [4] | WIFI mode AP (Access Point) or STA (Station Mode)|
|IP|&cross;|None| String [16]| IP Address|
|HN|&cross;|None| String [16]| Host name|
|RCUR|&check;|&percnt;|Integer|Driver Run Current (0-100)|
|HCUR|&check;|&percnt;|Integer|Driver Hold Current (0-100)|
|RSTR|&cross;|None|Integer| Rotator Steps per full rotation (Calculated)|
|MSTS|&check;|None|Integer| Motor Steps for one full rotation|
|MGTC|&check;|None|Integer| Motor Gear Teeth Count|
|RGTC|&check;|None|Integer| Rotator Gear Teeth Count|
|RGR|&cross;|None|Float | Gear Ratio of stepper motor to rotator (Calculated)|
|MCST|&check;|None| | Micro Steps of the stepper motor|
|RTMD|&cross;|None| | Rotator Mode: 0=Normal, 1=Setup|
|SADJ|&check;|None|Integer| Rotator Step Adjustment in steps|
|BKLS|&check;|None|Integer| Backlash in steps|
|RPOS|&check;|&deg;|Float | Rotator Position in DEGREES| |
|RWP|&check;|None|Float| Wrap position to prevent wire wrapping (0 to 360 degrees from HOME) |
|RHOM|&cross;|None|NA | Home the Rotator|
|RMSP|&check;|None| | Rotator Home Micro Switch Pin|
|RSPD|&check;|None| |2)|
|RACC|&check;|None| |2)|
|RR|&check;|None| | Rotator Reverse (0 = Normal, 1 = Reverse)|
|RGTP|&cross;|None|Float | Rotator go to position (degrees)|
|RRST|&cross;|None| | Rotator Raw Steps (Get for value, Set move to value position in Steps)|
|RABP|&check;|&deg;|Float| Rotator Absolute Position (Get for value, Set move to value position in degrees)|
|RMVG|&cross;|None| | Rotator moving (0 = Not Moving, 1 = Moving)|
|RHMT|&check;|None| | Rotator Home Type (0 = Zero, 1 = Offset, 2 = Determine)|
|RHMD|&check;|None| | Rotator Home Direction (0 = Same as rotator, 1 = Opposite)|
|RHOS|&check;|None| | Rotator Home Offset (in steps)|
|RHOP|&check;|None| | Rotator Home on Power Up (0 = false, 1 = true)|
|RHMG|&cross;|None| | Rotator currently homing (0 = Not Homing, 1 = Homing)|
|RACZ|&check;|&deg;|Float | Rotator Active Zone in DEGREES| |
|RABO|&cross;|&deg;|Float | Rotator Offset of Absolute Position versus Rotator Position in DEGREES| |
|RABM|&cross;|None| | Rotator Abort Move|
|PWDH|&check;|None|String | Password Hash|
|LEDH|&check;|None| | Status LED High, if 44 then HIGH = 45 if 46 then HIGH = 47 (LOW is opposite)|
|FWUP|&cross;|None| | Firmware Update GET returns 49=yes 50=no POST initiates update PWD Hash required|
|UURL|&check;|URL|String | points to the HTTP OTA update manifest.json|
|TCPS|&check;|None| | default On|
|TCPP|&check;|None| | default 58000|
|ALPS|&check;|None| | default Off|
|ALPU|&check;|None| | default 32227|
|ALPP|&check;|None| | default 11111|
|ALDI|&check;|None|String | Ascom Alpaca unique Device ID |


### TCP API

The TCP API uses JSON formatted commands over TCP on port 58000. JSON strings must always be terminated with a newline character "\n". "cmd" in the following formats is the 2 to 4 character command identified in [CCAAommands.cpp](/CheapoCAA/CCAAommands.cpp).

#### Setter format

* Send: **{"SET":{"cmd":"value"}}**
* Response: **{"RESULT": result}**  

#### Getter format

* Send: **{\"GET\":"cmd"}**
* Response: **{"cmd":"value"}** - *if successful*
* Response: **{"RESULT": result}** - *if failure*

***NOTE:*** Where a response of **{"RESULT": result}** is received ***result*** may be one of:  

|   result  |  Reason                                            |
|:---:|----------------------------------------------|  
|0|for success |
|-1|for a command execution error|
|-2| for an unknown command or API parsing error|

### Web API

The Web API uses POST and "x-www-form-urlencoded" with name value pairs.

#### Setter Format

* Send: **cmd=value**  
* Response: HTTP status code of 200 on success.

#### Getter Format

* Send: **get=cmd**  
* Response: **cmd=value**  
success has HTTP status code of 200.

## Configuration Files

See the Configuration Files section in [Building and Installing CheapoCAA](./CheapoCAA/README.md/#configuration-files).

## [INDI Driver](https://www.indilib.org/)

An INDI driver is now available in the master branch as of INDI release 2.0.7, April 1, 2024. Details should become available on the [INDI website devices list](https://www.indilib.org/) as well as the [StellarMate website devices list](https://www.stellarmate.com/devices.html).

Driver version 1.0 supports the latest versions of the CheapoCAA firmware adding support for the four Additional Controller Outputs. Up to date driver documentation is maintained [here](https://hcomet.github.io/CheapoCAA/indi/CheapoCAA.html).

# Third Party Acknowledgements

* Two libraries are bundled into CheapoCAA:
  * esp32FOTA from Chris Joyce provides the [Web OTA Update](https://hcomet.github.io/CheapoCAA/CheapoCAAWebUpdate.html) capability for HTTP OTA updates. The original library may be
  found at [https://github.com/chrisjoyce911/esp32FOTA](https://github.com/chrisjoyce911/esp32FOTA). esp32FOTA also bundles in a semantic version parsing library, [semver](https://github.com/h2non/semver.c), from h2non.
  * EasyLogger from Alex Skov Jensen provides the debug logging macros. The original library may be
  found at [https://github.com/x821938/EasyLogger](https://github.com/x821938/EasyLogger).
* Other libraries used by CheapoCAA include:
  * [ArduinoJson by Benoit Blanchon](https://arduinojson.org/)
  * [ESP Async WebServer by ESP32Async](https://github.com/ESP32Async/ESPAsyncWebServer)
  * [Async TCP by ESP32Async](https://github.com/ESP32Async/AsyncTCP)
  * [ESP32CertBundle by TANAKA Masayuki](https://github.com/tanakamasayuki/ESP32CertBundle)  
* The [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) capability uses [ESP Web Tools](https://esphome.github.io/esp-web-tools/) from [Home Assistant](https://www.home-assistant.io/).