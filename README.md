
# ![CheapoCAA Logo](images/logo.png)

# Introducing CheapoCAA
The Cheapo Camera Angle Adjustor (CheapoCAA) is a do-it-yourself astrophotography camera rotator. Similar to the [CheapoDC](https://github.com/hcomet/cheapodc) the goal was to crete a project that is "cheap and easy" to build. The CheapoCAA uses off the shelf modules to minimize the complexity of the electronics build. However the CheapoCAA is a more complex project due to the mechanical requirements of a camera rotator. 

The CheapoCAA uses the following components:
* ESP32-S3 Super Mini module
* ESP32-S3 Super Mini expansion board
* Adafruit TMC2209 Stepper Motor Driver Breakout Board
* NEMA 17 Stepper Motor, 5mm shaft
* 6mm 2GT Timing Pulley (16 or 20 teeth, 5mm hole)
* 6mm 2GT Closed Timing belt (440mm perimeter)
* 6mm 2GT idler pulleys (no teeth)
* AliExpress manual Camera Angle Adjuster
easy ESP32-S3 based Camera Angle Adjustor (Rotator) for Astrophotography.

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
|RWP|&check;|None| | Wrap position to prevent wire wrapping (0=0, 1=90, 2=180, 3=270 degrees from HOME) |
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