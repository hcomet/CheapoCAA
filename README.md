
![CheapoCAA Logo](images/header.png)

# Introducing CheapoCAA

The Cheapo Camera Angle Adjuster (CheapoCAA) is a build-it-yourself astrophotography camera rotator. Like the [CheapoDC](https://github.com/hcomet/cheapodc), the project goal is a "cheap and easy" to build reliable astrophotography device. The CheapoCAA uses off the shelf modules to minimize the complexity of the electronics build. Compared to the CheapoDC, the CheapoCAA is both a more complex and more expensive project due to the mechanical requirements of a camera rotator. However, you should be able to build the CheapoCAA for less than US$100.

CheapoCAA capabilities:

* Provides a step size around 0.01&deg; of rotation with an achievable accuracy of 0.1&deg;.
* Thickness of 12.5 mm in the optical train.
* Weighs approximately 650 g.
* Supports homing, reverse, position sync, wire-wrap prevention, shortest path movement.
* No coding or Arduino IDE experience necessary with both [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) and [HTTP OTA Update](https://hcomet.github.io/CheapoCAA/CheapoCAAWebUpdate.html) support.
* Comprehensive [Web UI](#web-ui) for runtime configuration and control.
* Extensive [API](#cheapocaa-api) for integration with 3rd party products.
* [INDI](https://www.indilib.org/) and [StellarMate](https://stellarmate.com/) support (driver in development for early 2027).
* Built in [ASCOM Alpaca](https://ASCOM-standards.org/About/Overview.htm) support.

The CheapoCAA is built around an AliExpress manual camera rotator housed in a 3D printed case and automated using a stepper motor controlled by an ESP32-S3.
The CheapoCAA uses the following components:

* [AliExpress manual Camera Angle Adjuster](https://www.aliexpress.com/item/1005012261168091.html?scm_id=1007.40050.354490.0), < US$40.
* [ESP32-S3 Super Mini module](https://www.espboards.dev/esp32/esp32-s3-super-mini/) and [ESP32-S3 Super Mini expansion board](https://www.aliexpress.com/item/1005009498049729.html), < US$10.
* [Adafruit TMC2209 Stepper Motor Driver Breakout Board](https://www.adafruit.com/product/6121), < US$10.
* NEMA 17 Stepper Motor, < US$10.
* LM2596 Buck Converter Module, < US$2.
* DS18B20 1-Wire temperature sensor, < US$2.
* Assorted 6mm GT2 pulleys and a belt, < $US10.
* 3D printed components and screws to assemble the rotator, < US$10.

Read the [build document](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for detailed information on the hardware components required to complete the project. The [User Guide](https://hcomet.github.io/CheapoCAA/CheapoCAAUserGuide.html) provides information on setting up and using the CheapoCAA.

## Web UI

CheapoCAA comes with a Web UI that supports basic web authentication. The default is "admin" for both username and password. The password can (and should) be changed on the Web UI [Rotator Configuration](#cheapocaa-rotator-configuration) page. TLS (or HTTPS) is not supported. Security is minimal with the intention to provide a deterrent to someone easily doing an OTA upgrade to the firmware or uploading files to the LittleFS partition.

The Web UI has 3 main pages, a rotator control page, a rotator configuration page, and a file management page.

### CheapoCAA Rotator Control

The Rotator Control page provides access to the CheapoCAA positioning, movement, homing, and wire wrap controls.

![Rotator Controls](images/controls.png)

#### Rotator Position Display

At the top of the page is a widget that displays the current rotator position, home position and wire-wrap position while providing access to the emergency stop and homing buttons. The [CheapoCAA Rotator Movement](https://hcomet.github.io/CheapoCAA/CheapoCAAMovement.html) document provides details on the CheapoCAA positioning and homing controls.

#### Rotator Positioning

* **Move to Position:** Enter a position in degrees between -360&deg; and 360&deg; to rotate to that position. Will show the last Move to Position if known.
* **Current Position:** Shows the current position in degrees. Entering a value from 0&deg; to 360&deg; will sync the current position to that value.
* **Absolute Position:** The mechanical position of the rotator in degrees, 0&deg; to 360&deg;. May be used to move to an absolute position in degrees.
* **Raw Steps:** The mechanical position of the rotator in steps. Values go from 0 to *Total Rotator Steps* as calculated on the [Rotator Configuration page](#cheapocaa-rotator-configuration).

**Note:** Some functions behave differently when the rotator is in Calibration Mode.

#### Saved Positions

* **Save Position As:** While using the rotator the current rotator position may be given a name and saved so that it may be recalled later. Useful for doing multiple night shots and taking Flats. Up to 10 positions may be saved.
* **Go To Position:** A previously saved position may be selected to rotate to. Only positions saved with rotator direction and homing settings matching the current settings may be selected to maintain consistency and accuracy.
* **Delete Position:** Select a previously saved position to delete it.

#### Rotator Movement

* **Rotator Direction:** Select between *Normal* (CCW) and *Reverse* (CW) directions. When changing from one direction to the other, the current position will be maintained but all mechanical positions calculated relative to *Home* (0&deg;) will be recalculated. This includes the absolute position, raw steps, and wire-wrap position. The homing direction will be reversed to maintain the direction to the homing micro switch.
* **Rotator Speed:** Select from 5&deg;/sec, 7.5&deg;/sec, and 10&deg;/sec.
* **Rotator Acceleration:** Select from:
  * *Slow*: Reaches full speed in 4 seconds.
  * *Medium*: Reaches full speed in 2 seconds.
  * *Fast*: Reaches full speed in 4/3 seconds.
* **Backlash:** Set in steps from 0 to a maximum of *Total Rotator Steps*/36 (equivalent to 10&deg;). Backlash can be auto calculated in Calibration Mode. A properly built and configured CheapoCAA should have negligible backlash, 1 or 2 steps or less than 0.01&deg;.

#### Rotator Homing

* **Home Type:** Set the homing type to:
  * *Home to Zero*: Home to micro switch and set 0&deg; (Home) 7.5&deg; from the switch.
  * *Home to Offset*: Home to the micro switch then back off to number of steps indicated in *Home Offset*.
  * *Home to set Offset*: Note the starting (current) position. Home to the micro switch and then calculate the steps to the starting position. Set the *Home Offset* to that value then return to the starting position.
* **Home Direction:** Choose from:
  * *Same as Rotator*: Homing will move in the same direction as the rotator rotates (forward).
  * *Opposite to Rotator*: Homing with move in the opposite direction as the rotator rotates (reverse).
* **Home Offset:** The offset in steps used for *Home to Offset*.
* **Home on Power-up:** Select *Yes* to automatically perform a homing operation when the CheapoCAA is powered on (power cycle required not just a reboot). **NOT** generally recommended since homing ignores wire-wrap settings. Default is *No*.

#### Wire Wrap Control

* **Wrap Position:** Sets the position, relative to Home (0&deg;), for the wire-wrap position. May be a value from 0&deg; to 360&deg; but is also restricted based on the *Active Zone* setting.
* **Active Zone:** A zone centered opposite the *Wrap Position* that indicates rotator active positions which are accessible without causing wire wrap. Value may be from 180&deg; to 450&deg;.
  * Value < 360&deg;: Creates a wire-wrap exclusion zone around the *Wrap Position*. The exclusion zone is (360&deg; - *Active Zone*)/2 degrees on either side of the *Wrap Position*. The rotator will not rotate to an *Absolute Position* within the exclusion zone.
  * Value = 360&deg;: All positions around the rotator are accessible but the rotator will not cross the *Wrap Position*.
  * Value > 360&deg;: Creates a wire-wrap inclusion zone on either side of the *Wrap Position* equal to (*Active Zone* - 360&deg;)/2. All positions on the rotator are accessible. The rotator may cross the *Wrap Position* and access positions within the inclusion zone but must exit the inclusion zone from the entry side when rotating to a positions beyond the inclusion zone.

  **Note:** An exclusion zone cannot overlap the Home position. The Home position must be reachable in regular rotator movements. If a change to the *Wrap Position* causes a conflict then the change will be ignored. Similarly, if a change to the *Active Zone* causes a conflict then the change will be ignored.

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

Changing the default password of ***admin*** to your own password is recommended. Note that you will need to reflash your device to reset the password to ***admin*** if you forget your password.

#### GPIO Configuration

Set the ESP32-S3 pins to use for connecting to the TMC2209 stepper driver, DS1820 temperature sensor and homing micro switch. Values may be from -1 to 48. A value of -1 will disable the attached function.

* **Stepper Step:** Set the ESP32-S3 pin used to connect to the TMC2209 **STEP** pin. Default is pin ***2***.
* **Stepper Dir:** Set the ESP32-S3 pin used to connect to the TMC2209 **DIR** pin. Default is pin ***1***.
* **Stepper Dir Low/High:** Set the Stepper Dir pin to High or Low. This results in a mechanical reversal of the stepper direction. Not the same as setting the [***Rotator Direction***](#rotator-movement) to *Reverse*. Default is ***High***.
* **Stepper Enable:** Set the ESP32-S3 pin used to connect to the TMC2209 **EN** pin. Default is pin ***7***.
* **Homing Switch:** Set the ESP32-S3 pin used to connect to the Homing Switch. Default is pin ***8***.
* **UART0 TX:** Set the ESP32-S3 pin used to connect to the TMC2209 **UART** pin. Default is pin ***43***. **(Do not change)**
* **UART0 RX:** Set the ESP32-S3 pin used to connect to the TMC2209 **UART** pin. Default is pin ***44***. **(Do not change)**
* **Motor Temperature:** Set the ESP32-S3 pin used to connect to the DS1820 **DQ** pin. Default is pin ***6***.
* **Status LED:** Set the ESP32-S3 pin used to connect to the status LED. Default is pin ***48*** which connects to the ESP32-S3 Super Mini on-board LED.
* **Status LED On:** Select from **High** or **Low** to indicate valued used to trigger the LED to be on. Default is ***High***.

#### Rotator Mechanical and Stepper Configuration

##### Mechanical Configuration

* **Motor Steps:** The number of full steps required by the stepper motor to complete a full 360&deg; rotation. 1.8&deg;/step motors have 200 steps per full rotation. Default is ***200***.
* **Micro Steps:** Micro step setting to be used by the TMC2209 stepper driver. Default is ***16 Micro Steps/Step*** is the default. Increasing the micro steps/step can reduce the turning torque of the rotator.
* **Motor Tooth Count:** Number of teeth on the stepper motor drive pulley. Default is ***16***.
* **Rotator Tooth Count:** Number of teeth on the rotator drive pulley. Default is **190**.
* **Gear Ratio:** The calculated ratio of rotator tooth count to motor tooth count. Using the defaults will provide a value of ***11.875***.
* **Rotator Mode:** The rotator may be in either ***Normal Mode*** or ***Calibration Mode***.
  
  * ***Normal Mode*** is the default, and the rotator will reset to ***Normal Mode*** when booted.
  * ***Calibration Mode*** is used to help configure the rotator. When in ***Calibration Mode*** the wire wrap settings will be ignored so that full rotations may be executed. Also, the **Home** function will perform a calibration function to determine the actual steps required for a full rotation. Details on using ***Calibration Mode*** are in the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html).

* **Rotator Step Adjustment:** Used to adjust the calculated steps per rotation to the actual steps per rotation. This can be automatically determined using ***Calibration Mode***. Default is ***0***.
* **Total Rotator Steps:** A calculated value determined by the mechanical settings plus the **Rotator Step Adjustment**. Default values provide a value of ***38000***.
* **Backlash:** The backlash in steps when reversing directions of rotation. Default is ***0***.

##### Stepper Driver Configuration

* **Disable on Error:** Whether or not to disable the rotator if a TMC2209 initialization error occurs. Default is ***Yes***. See
[Rotator Disable Error](CheapoCAA/README.md#rotator-disabled-error) information for details.
* **Driver Run Current:** The percent of available current used to drive the stepper motor when moving. Default is ***55***. See the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for details on setting this value.
* **Driver Hold Current:** The percent of available current used to hold the stepper motor in place when not moving. Default is ***15***. See the [rotator build documentation](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) for details on setting this value.
* **Motor Temperature:** The temperature, in &deg;C, provided by the DS1820 temperature probe attached to the stepper motor. A value of ***-127.0*** indicates the probe is either not configured properly or malfunctioning.

#### TCP API Server Configuration

* **TCP API Server Port:** The TCP port that the TCP API server is listening on for API calls. May be a value from 1 to 65535 and cannot be the same as the Alpaca Server TCP Port. Default is ***58000***.
* **TCP API Server State:** May be either ***On*** if the server is running or ***Off*** if the server is disabled. Default is ***On***.

#### ASCOM Alpaca Configuration

* **Alpaca Discovery UDP Port:** The UDP port that the Alpaca server is listening on for Alpaca discover calls. May be a value from 1 to 65535. The ASCOM Alpaca standard specifies 32227 as the default. Default is ***32227***.
* **Alpaca Server TCP Port:** The TCP port that the Alpaca server is listening on for Alpaca API calls. May be a value from 1 to 65535 and cannot be the same as the TCP API Server Port. Default is ***11111***.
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

The CheapoCAA uses LittleFS for file storage on the ESP32. Although LittleFS supports directories as well as files CheapoCAA uses a flat structure and all files are managed at the root. The file management page supports **Upload**, **Download**, and **Delete** functions. **Upload** supports multi-select to allow for multiple files to be uploaded at once.

Use the **Download** function to back up the configuration files, ***CCAAConfig.json***, ***CCAAWiFi.json*** and ***CCAASaved.json***, when needed.

## CheapoCAA API

The CheapoCAA provides API access to all configuration and data items available through the [Web UI](/README.md#web-ui). There is no authentication support in the API, but the API also does not support firmware OTA updates or file management. These can only be done through the Web UI.

CheapoCAA supports two API mechanisms:

1. TCP API using JSON syntax.
2. Basic Web API utilizing HTTP POST.

The APIs use the same commands which are listed in the top of [CCAACommands.cpp](/CheapoCAA/CCAACommands.cpp). Commands are 2 to 4 character strings. For each command there is a map indicating:

* the number of the command,
* whether or not the value associated with the command is to be saved or loaded using the CCAAConfig.json file,
* units used for the value. Units are HTML or JSON formatted and may be:
  * None: empty string.
  * Degrees Celsius: "\&deg;C"
  * Decimal Degrees: "\&deg;"
  * Percent: "\&percnt;"

The table below provides a list of the commands, but the code is the final correct source of truth here. Commands are defined at the top of the [CCAACommands.cpp](CheapoCAA/CCAACommands.cpp) file.

* All values independent of type are passed as strings and parsed by the API to the correct type. Type and parsing format is provided.
* String maximum lengths are provided for String types.
* Floats are rounded to 2 decimal places.

### CheapoCAA Commands

|Command|Setter|Units|Type|Format|Default|Range|Description|
|:------:|:---:|---|----|----|----|-----|-----------|
|ALDI|&cross;|None|String|%.12s|MAC|12 Char|ASCOM Alpaca unique Device ID. The ESP32-S3 MAC address.|
|ALPP|&check;|None|Integer|%d|11111|0 to 65,535|Alpaca server TCP port.|
|ALPS|&check;|None|Integer|%d|0|0 or 1|Alpaca server state, 0 = Off. 1 = On.|
|ALPU|&check;|None|Integer|%d|32227|0 to 65,535|Alpaca discovery UDP port.|
|BKLS|&check;|None|Long|%d|0|0 to 10&deg;|Backlash in steps.|
|DIRP|&check;|None|Integer|%d|1|0 to 48|TMC2209  DIR GPIO pin (Direction).|
|DROE|&check;|None|Integer|%d|1|0 or 1|Disable rotator on initialization error, 0 = No, 1 = Yes.|
|ENP|&check;|None|Integer|%d|7|0 to 48|TMC2209  EN GPIO pin (Enable).|
|FW|&cross;|None|String|%.8s|||Firmware version (x.y.z).|
|FWUP|&cross;|None|Integer|%d|0|0 or 1|Firmware Update available, 0 = No, 1 = Yes.|
|HCUR|&check;|&percnt;|Integer|%d|15|0 to 100|Driver Hold Current.|
|HN|&cross;|None|String|%.16s|cheapocaa|16 Char|Host name.|
|HP|&cross;|Bytes|Integer|%d||>=0|Heap size.|
|IP|&cross;|None|String|%.16s||16 Char|IP Address.|
|LEDH|&check;|None|Integer|%d|1|0 or 1|Status LED High. 1 = High. 0 = Low.|
|LEDP|&check;|None|Integer|%d|48|-1 to 48|Status LED GPIO pin.|
|LFS|&cross;|Bytes|Integer|%d||>=0|LittleFS remaining space.|
|MCST|&check;|None|Integer|%d|16|0 to 256|Micro Steps of the stepper motor. Must = 1, 2, 4, 8, 16, 32, 64, 128, or  256.|
|MGTC|&check;|None|Integer|%d|16|>0|Motor Gear Teeth Count.|
|MSTS|&cross;|None|Integer|%d|200|>0|Motor Steps for one full rotation.|
|MTP|&cross;|&deg;C|Float|4.1f%||>=-127.0|Motor Temperature. -127.0 = disabled.|
|MTPP|&check;|None|Integer|%d|6|-1 to 48|Motor Temperature Sensor GPIO pin.|
|PWDH|&cross;|None|String|%.64s||64 Char|Password Hash.|
|RABM|&check;|None|||||Rotator Abort Move. No GET.|
|RABO|&cross;|&deg;|Float|%4.2f||-360.0 to 360.0|Rotator Offset of Absolute Position versus Rotator Position in Degrees.|
|RABP|&check;|&deg;|Float|%4.2f||-360.0 to 360.0|Rotator Absolute Position (Get for value, Set move to value position in degrees).|
|RACC|&check;|None|Integer|%d|1|0 to 2|Rotator Acceleration, Low to High, 0 to 2.|
|RACZ|&check;|&deg;|Float|%4.2f|390.0|180.0 to 450.0|Rotator Active Zone in Degrees.|
|RCUR|&check;|&percnt;|Integer|%d|55|0 to 100|Driver Run Current.|
|RGR|&cross;|None|Float|%3.2f||>0.0|Gear Ratio of stepper motor to rotator (Calculated).|
|RGTC|&check;|None|Integer|%d|190|>0|Rotator Gear Teeth Count.|
|RGTP|&check;|None|Float|%4.2f||-360.0 to 360.0|Rotator go to position.|
|RHMD|&check;|None|Integer|%d|1|0 or 1|Rotator Home Direction, 0 = Same as rotator, 1 = Opposite.|
|RHMG|&cross;|None|Integer|%d|0|0 or 1|Rotator currently homing, 0 = Not Homing, 1 = Homing.|
|RHMT|&check;|None|Integer|%d|0|0 to 2|Rotator Home Type, 0 = Zero, 1 = Offset, 2 = Determine Offset.|
|RHOM|&cross;|None|||||Home the Rotator.|
|RHOP|&check;|None|Integer|%d|0|0 or 1|Rotator Home on Power-up, 0 = No, 1 = Yes.|
|RHOS|&cross;|None|Long|%d|0||Rotator Home Offset (in steps).|
|RMSP|&check;|None|Integer|%d|8|0 to 48|Rotator Home Micro Switch Pin.|
|RMVG|&cross;|None|Integer|%d|0|0 or 1|Rotator moving, 0 = Not Moving, 1 = Moving.|
|RPOS|&check;|&deg;|Float|%4.2f||-360.0 to 360.0|Rotator Position in Degrees.|
|RR|&check;|None|Integer|%d|0|0 or 1|Rotator Reverse, 0 = Normal, 1 = Reverse.|
|RRST|&cross;|None|Long|%d||>=0|Rotator Raw Steps (Get for value, Set move to value position in Steps).|
|RSPD|&check;|None|Integer|%d|1|0 to 2|Rotator speed, 0 = 5&deg;/s, 1 = 7.5&deg;/s, 2 = 10&deg;/s.|
|RSTA|&cross;|None|Integer|%d||0 or 1|Rotator Status, 0 = Disabled (Error state), 1 = Enabled|
|RSTR|&cross;|None|Long|%d||>0|Rotator Steps per full rotation (Calculated).|
|RTMD|&cross;|None|Integer|%d|0|0 or 1|Rotator Mode: 0 = Normal, 1 = Calibration.|
|RWP|&check;|None|Float|%3.2f|180.0|0.0 to 360.0|Wrap position to prevent wire wrapping.|
|RXP|&check;|None|Integer|%d|44|0 to 48|Hardware Serial RX GPIO pin.|
|SADJ|&check;|None|Long|%d|0|0 to 10&deg;|Rotator Step Adjustment in steps.|
|SDLH|&check;|None|Integer|%d|1|0 or 1|Stepper Dir pin Low/High, 0 = Low, 1 = High|
|STPP|&check;|None|Integer|%d|2|0 to 48|Stepper STEP GPIO pin.|
|TCPP|&check;|None|Integer|%d|58000|0 to 65,535|TCP API port.|
|TCPS|&check;|None|Integer|%d|1|0 or 1|TCP API server state. 0 = Off, 1 = On.|
|TMFL|&cross;|HTML|String|%s|||Data partition file list formatted for the [File Management](#cheapocaa-file-management) page. DO NOT use with TCP API.|
|TXP|&check;|None|Integer|%d|43|0 to 48|Hardware Serial TX GPIO pin.|
|UPT|&cross;|Seconds|Integer|%d||>0|Uptime in seconds.|
|UURL|&cross;|URL|String|%.256s||256 Char|points to the HTTP OTA update manifest.json.|
|WIFI|&cross;|None|String [4]|%.4s||4 Char|WIFI mode AP (Access Point) or STA (Station Mode).|

### TCP API

The TCP API uses JSON formatted commands over TCP on port 58000. JSON strings must always be terminated with a newline character "\n". "cmd" in the following formats is the 2 to 4 character command identified in [CCAACommands.cpp](/CheapoCAA/CCAACommands.cpp).

#### Setter format

* Send: **{"SET":{"cmd":"value"}}**
* Response: **{"RESULT": result}**  

#### Getter format

* Send: **{\"GET\":"cmd"}**
* Response: **{"cmd":"value"}** - *if successful*
* Response: **{"RESULT": result}** - *if failure*

***NOTE:*** Where a response of **{"RESULT": result}** is received ***result*** may be one of:  

|Result|Reason|
|:---:|----------------------------------------------|  
|0|for success|
|-1|for a command execution error|
|-2|for an unknown command or API parsing error|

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

See the Configuration Files section in [Building and Installing CheapoCAA](./CheapoCAA/README.md#configuration-files).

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
   * [FastAccelStepper by Jochen Kiemes](https://github.com/gin66/FastAccelStepper)
   * [TMC2209 by Peter Polidoro](https://github.com/janelia-arduino/TMC2209)
   * [DallasTemperature by Miles Burton](https://github.com/milesburton/Arduino-Temperature-Control-Library)
   * [OneWire](http://www.pjrc.com/teensy/td_libs_OneWire.html)
  * [ESP32CertBundle by TANAKA Masayuki](https://github.com/tanakamasayuki/ESP32CertBundle)  
* The [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) capability uses [ESP Web Tools](https://esphome.github.io/esp-web-tools/) from [Home Assistant](https://www.home-assistant.io/).
* Also a thank you to [@printabot](https://www.youtube.com/@printabot) who's [video](https://www.youtube.com/watch?v=Xa1GAg9_7Fo&t=3s) on 3D printed bearings using PTFE tubes helped to provide a solution for the rotator bearing used in CheapoCAA.
