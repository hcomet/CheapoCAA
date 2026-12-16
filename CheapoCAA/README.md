# WebFlash as an Option

If you are using an [ESP32-S3 Super Mini](https://www.espboards.dev/esp32/esp32-s3-super-mini/) or any other ESP32-S3 module then the easiest way to load the CheapoCAA firmware onto your device is to use [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html). All other configuration can then be done through the [Web UI](../README.md#web-ui). WebFlash is primarily for new installs, but you can also use it for a firmware upgrade. WebFlash will erase all flash memory on your ESP32-S3, so if upgrading, **remember to backup your configuration files (CCAAConfig.json, CCAAWiFi.json, CCAASaved.json)**.

Go to the [WebFlash page](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) to install CheapoCAA on your ESP32-S3. Then follow the instructions below, in the [First Time Device Configuration](#first-time-device-configuration) section.

If you prefer to build the firmware yourself using the Arduino IDE please continue to [Building and Installing CheapoCAA](#building-and-installing-CheapoCAA)

# Building and installing CheapoCAA

## Setting Up Your Build Environment

1. Install the Arduino IDE.  
  <u>**NOTE:**</u> CheapoCAA built and verified with Version: 2.3.10.
2. Add support for ESP32 modules using the Boards Manager in the Arduino IDE.

    * Install the boards plugin for ESP32 from Espressif Systems version 3.1.x (Arduino core for the ESP32). CheapoCAA verification has been done with version 3.1.12.
    * CheapoCAA is intended for use on ESP32 devices. The current version has been verified on an [ESP32-S3 Super Mini](https://www.espboards.dev/esp32/esp32-s3-super-mini/) board.
3. Install the ESP32 Sketch data uploader with support for LittleFS. The CheapoCAA uses the LittleFS file system for configuration files and web pages uploaded from the ***CheapoCAA/data*** folder. If the data is uploaded using any other file system format, such as SPIFFS, the CheapoCAA firmware will not run properly.  
<u>**NOTE:**</u> The following link provides information on how to install a data uploader plugin with LittleFS support: [https://randomnerdtutorials.com/arduino-ide-2-install-esp32-littlefs/](https://randomnerdtutorials.com/arduino-ide-2-install-esp32-littlefs/)

4. Install the following libraries if not already installed:

   * [ArduinoJson by Benoit Blanchon](https://arduinojson.org/)  
     Version: 7.4.3
   * [ESP Async WebServer by ESP32Async](https://github.com/ESP32Async/ESPAsyncWebServer)  
     Version: 3.12.1
   * [Async TCP by ESP32Async](https://github.com/ESP32Async/AsyncTCP)  
     Version: 3.6.1
   * [FastAccelStepper by Jochen Kiemes](https://github.com/gin66/FastAccelStepper)  
     Version: 2.0.2
   * [TMC2209 by Peter Polidoro](https://github.com/janelia-arduino/TMC2209)  
     Version: 10.1.1
   * [DallasTemperature by Miles Burton](https://github.com/milesburton/Arduino-Temperature-Control-Library)  
     Version: 4.1.0
   * [OneWire](http://www.pjrc.com/teensy/td_libs_OneWire.html)  
     Version: 2.3.8
   * [ESP32CertBundle by Tanaka Masayuki](https://github.com/tanakamasayuki/ESP32CertBundle)  
     Version: 20261203.0.0

   <u>**NOTES:**</u>

   * In general, if newer versions of a library are available then only use new minor or patch versions not new major versions.

5. Download the latest firmware release source code from <https://github.com/hcomet/CheapoCAA/releases>  
  <u>**NOTE:**</u> After extracting the release to your file system open the CheapoCAA.ino file in the Arduino IDE. This will open the full set of source files in the IDE. Now configure the firmware before building it.

### IDE Tips

* Many ESP32-S3 board (Dev Module, mini, super mini, micro etc..) configurations have *USB CDC On BOOT:* ***"Disabled"***. This needs to be ***"ENABLED"*** or the Serial Monitor will not work.
* CheapoCAA uses *115200 baud* for the Serial Monitor Connection. Leave the default baud rate for the upload.
* It's good practice to set *Erase All Flash Before Sketch Upload:* ***"Enabled"*** the first time you upload a new project to an ESP32. After that, make sure it's set to ***"Disabled"*** to preserve the LittleFS partition content between uploads.

## The CCAADefines.h file

The ***CCAADefines.h*** file contains many default  runtime as well as compile time settings. All the  runtime settings may be configured in the [Web UI](../README.md#web-ui). Compile time settings will only be of interest if building your own customized version of CheapoCAA. Settings are documented in the [CCAADefines.h](../CheapoCAA/CCAADefines.h) file.

## Build and Configure a New Device

### Build and Install the Firmware

1. After [configuring the Arduino IDE](#setting-up-your-build-environment), build and upload the firmware to your ESP32-S3.  
   Make sure to have selected the *Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)* partition scheme.  
   <u>**NOTE:**</u> If the *Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)* partition scheme is not listed as one of the partition schemes available for your selected ESP32-S3 board type you will need to select a different board type. The best recommendation is to select a Dev Module board in the Arduino IDE. For the ESP32-S3 that would be the *ESP32S3 Dev Module*.

2. Optionally, modify the CCAAWiFi.json file ([see below](#ccaawifijson)) in the sketch ***CheapoCAA/data*** folder to configure WiFi for your network or modify the hostname. If not modified, the CheapoCAA will boot into Access Point mode, and the WiFi settings may be modified in the [Web UI](../README.md#web-ui) on the [Rotator Configuration page](../README.md#cheapocaa-rotator-configuration).

3. Upload the files in the ***CheapoCAA/data*** folder using the Sketch data uploading tool. Please READ the following points before uploading the data files.  
   * **LittleFS file system formatting MUST be used for the data upload.**
   * These files are needed for the Web UI as well as configuration of the CheapoCAA.
  
### First Time Device Configuration

<u>**IMPORTANT:**</u> CheapoCAA does a status check on the TMC2209 driver when it initializes. This includes checking serial communications and driver status
after energizing the stepper motor. If an error is found then the Status LED will be on a fast blink and an error message will show in the Web UI. You can
continue to configure WiFi settings but the rotator functions will not be 
available.

If you have not modified the default CCAAWiFi.json then the CheapoCAA will enter AP (Access Point) mode when booted the first time. This is also the case if you used [WebFlash](https://hcomet.github.io/CheapoCAA/CheapoCAAFlash.html) to install the CheapoCAA firmware.

* Connect to the access point, SSID: ***cheapocaa*** and Password: ***cheapocaa***.
* Browse to the CheapoCAA Web UI at [http://CheapoCAA.local](http://CheapoCAA.local). When prompted, login using the default userid and password: ***admin***, ***admin***. You should be on the [Rotator Control](../README.md#cheapocaa-rotator-control) page.
* Go to the [Rotator Configuration](../README.md#cheapocaa-rotator-configuration) page by clicking on the navigation button at the bottom of the page.
* Scroll down to [WiFi Configuration](../README.md#wifi-configuration) and configure your WiFi SSID and Password. You'll need to [Reboot](../README.md#reboot-device) the CheapoCAA for the WiFi changes to take effect.
* After rebooting. The CheapoCAA should be connected to your WiFi network. Refresh your browser and stay on the [Rotator Configuration](../README.md#cheapocaa-rotator-configuration) page.
* If you have used GPIO pins other than the default pins indicated in the [CheapoCAA build document](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) go to the [GPIO Configuration](../README.md#gpio-configuration) section and change the appropriate values to match your build. Then [Reboot](../README.md#reboot-device) the CheapoCAA.
* After the reboot, resume configuration in the [Rotator Mechanical and Stepper Configuration](../README.md#rotator-mechanical-and-stepper-configuration) section. If you are using a different sized GT2 primary pulley or stepper with a different resolution change the default values.
* The [build document](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) gives more details on how to use *Calibration Mode* and how automated calibration can set both the *Rotator Step Adjustment* and *Backlash* values.
* The [build document](https://hcomet.github.io/CheapoCAA/CheapoCAABuild.html) also provides details on how to set the *Driver Run Current* and *Driver Hold Current* values.
* And don't forget to [Change your password](../README.md#change-password).

Your CheapoCAA should now be ready to use. Information on using the CheapoCAA
can be found in the [User Guide](https://hcomet.github.io/CheapoCAA/CheapoUserGuide.html).


## Rotator Disabled on Error

The CheapoCAA does a status check on the TMC2209 driver when the firmware initializes. If an error is found then the CheapoCAA disables the driver and
goes into a Rotator Disabled error state. When in the disabled error state the Status LED will be in a
continuous fast blink and an error message will be shown in the Web UI. Current
rotator status can also be queried through the [API](../README.md#tcp-api) and the RSTA command.

To resolve the error you will need to use a USB connection and serial console
with the CheapoCAA. An error on initialization may be caused by a TMC2209 serial
communications error or a TMC2209 general error. A serial communications error is likely
an issue with the serial connection between the ESP32-S3 and the TMC2209. A
general error will also cause a dump of the TMC2209 status registers. Possible
causes include:

* No 12 volt power to the TMC2209 module.
* Bad or swapped connections between the ESP32-S3 and the TMC2209.
* Bad or swapped connections between the TMC2209 module and the stepper motor.

Note that a CheapoCAA powered only with a USB connection will generate a general error.

While in the error state all rotator movement functions will be disabled. 
CheapoCAA configurations items such as WiFi, GPIO pins, firmware updates and 
reboot will continue to work.

**NOTE:** The status check is always performed on initialization but
whether or not the rotator is disabled on error is configurable. Disable on 
error can be turned off using the ***Disable on Error*** setting on the
[Rotator Configuration](../README.md#cheapocaa-rotator-configuration) page.
Setting ***Disable on Error*** to *No* is **NOT** recommended. It is
provided for debugging purposes.

## Upgrading to a new release

Upgrading to a new release always starts with backing up the three JSON files, CCAAConfig.json, CCAAWiFi.json, and CCAASaved.json, from the CheapoCAA data partition. The files can be downloaded to your local PC using the [File Management](../README.md#cheapocaa-file-management) page just in case of an upgrade failure.

### Web OTA Update

[Web OTA Update](https://hcomet.github.io/CheapoCAA/CheapoCAAWebUpdate.html) makes upgrades simple and easy. If a new firmware release is available then an update available message will be shown under ***Web OTA Update*** in the [Firmware Update](../README.md#firmware-update) section of the [Rotator Configuration](../README.md#cheapocaa-rotator-configuration) page. Web OTA Update will preserve the JSON configuration files while updating both the firmware and data partitions to the latest release.

### Manual OTA Update

***Manual OTA Update*** in the [Firmware Update](../README.md#firmware-update) section of the [Rotator Configuration](../README.md#cheapocaa-rotator-configuration) page allows you to upload a firmware binary image. It does not update the data partition. To get the latest [Web UI](../README.md#web-ui) software you will need to upload all the files from the [CheapoCAA/data](../CheapoCAA/data/) folder using the [File Management](../README.md#cheapocaa-file-management) page.

## Configuration Files

All the configuration information for the CheapoCAA is stored in three files saved to the data partition on the device.

### CCAAWiFi.json

This file provides a list of WiFi access points that will be tried by the CheapoCAA to establish a network connection. The Hostname and WiFi access point information may be modified using the [Web UI](../README.md#wifi-configuration). However, this file may be edited and uploaded using the [File Management](../README.md#cheapocaa-file-management) page.

The file content is JSON formatted using "name":"value" pairs.

`{"hostname":"CheapoCAA","connectAttempts":"10","tryAPs":"1","wifi":[{"ssid":"FakeSSID1","password":"Password1"},{"ssid":"FakeSSID2","password":"Password2"}]}`

The example shows settings for two access points in the "wifi" section. This can be 1 or several access points. CheapoCAA will step through the list sequentially until a successful WiFi connection is established in Station Mode.

1. Replace "FakeSSID1" and "Password1" for the first AP to try with your first SSID and password.
```{"ssid":"FakeSSID1","password":"Password1"}```
2. To set up a second AP (or more) then update "FakeSSID2" and "Password2" for the second AP (or add more entries separated by commas for more APs). If you only want one AP then delete the entry including the preceding comma.  
```{"ssid":"FakeSSID2","password":"Password2"}```
3. You can also change the "hostname" from the default of ***CheapoCAA***.  
```"hostname":"CheapoCAA"```
4. Changing "connectAttempts" will change the number of times the CheapoCAA will attempt to connect to an access point before moving to the next access point in the list.  
```"connectAttempts":"10"```
5. Changing "tryAPs" will change the number of times the CheapoCAA will loop through the list of access points before switching to Access Point (AP) mode.  
```"tryAPs":"1"```

If CheapoCAA fails to connect to an access point in Station Mode then it will switch to Access Point mode. The default SSID and Password for AP mode are both *cheapocaa* by default. 

### CCAAConfig.json

This file is used to save the CheapoCAA rotator position and configuration between power cycles. If the file is not present then the values defined in the ***CCAADefines.h*** file (the firmware defaults) will be used. The CheapoCAA checks for changes to the controller's configuration every 5 seconds and if a change is detected then the full ***CCAAConfig.json*** file will be written to the LittleFS file system in the ESP32-S3 data partition.

CheapoCAA configuration may be modified via the [Web UI](../README.md#web-ui) or the [CheapoCAA API](../README.md#cheapocaa-api). The [CheapoCAA commands](../README.md#cheapocaa-commands) which support a ***Setter*** function also represent the values stored in the ***CCAAConfig.json*** file.

### CCAASaved.json

This file contains the rotator positions saved using [Saved Positions](../README.md#saved-positions) on the [Rotator Control](../README.md#cheapocaa-rotator-control) page of the Web UI. Saved positions are only accessible through the Web UI.