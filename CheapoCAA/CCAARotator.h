// ******************************************************************
// CheapoCAA Dew Controller configuration and management
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAAROTATOR_H
#define MY_CCAAROTATOR_H

#include <Arduino.h>
#include <TMC2209.h>
#include <FastAccelStepper.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "CCAADefines.h"

#define CCAA_ROTATOR_RATE_JSONARRAY "{\"Rate\":[\"Slow\",\"Medium\",\"FAST\"]}"
enum rotatorRate
{
        ROTATOR_RATE_SLOW = 0,   // 0
        ROTATOR_RATE_MEDIUM,     // 1
        ROTATOR_RATE_FAST         // 2
};

const float ROTATOR_SPEED_RATE[3] = {
    5.0, // Slow - 5.0 degrees per second
    7.5, // Medium - 7.5 degrees per second
    10.0  // Fast - 10.0 degrees per second
};
const float ROTATOR_ACCELERATION_RATE[3] = {
    0.25, // Slow - 0.25 times speed
    0.5, // Medium - 0.5 times speed
    0.75  // Fast - 0.75 times speed
};

#define CCAA_ROTATOR_MOTION_JASONARRAY "{\"Motion\":[\"Moving\",\"Not Moving\"]}"
enum rotatorMotion
{
        ROTATOR_MOTION_MOVING = 0, // 0
        ROTATOR_MOTION_NOT_MOVING           // 1
};

#define CCAA_ROTATOR_REVERSE_JSONARRAY "{\"Reverse\":[\"Normal\",\"Reverse\"]}"
enum rotatorReverse
{
        ROTATOR_REVERSE_NORMAL = 0, // 0
        ROTATOR_REVERSE_REVERSE      // 1
};

const int CCAA_ROTATOR_DIRECTION[2] = {
    1, // Normal
    -1  // Reverse
};

enum homingDirection
{
    ROTATOR_HOMING_SAME_DIRECTION = 0,
    ROTATOR_HOMING_OPPOSITE_DIRECTION
};

enum CCAA_ROTATOR_WRAP_POSITION
{
        CCAA_ROTATOR_WRAP_0_DEGREES = 0, // 0
        CCAA_ROTATOR_WRAP_90_DEGREES,     // 1
        CCAA_ROTATOR_WRAP_180_DEGREES,    // 2
        CCAA_ROTATOR_WRAP_270_DEGREES      // 3
};

const float CCAA_ROTATOR_WRAP_POSITION_DEGREES[4] = {
    0.0,   // 0 degrees
    90.0,  // 90 degrees
    180.0, // 180 degrees
    -90.0  // 270 degrees
};

enum CCAA_ROTATOR_HOME_TYPE
{
    CCAA_ROTATOR_HOME_TO_ZERO = 0,      // Home then stay at zero
    CCAA_ROTATOR_HOME_TO_OFFSET,        // Home then move to home offset
    CCAA_ROTATOR_HOME_DETERMINE_OFFSET   // Home and save offset based on current position
};

enum CCAA_ROTATOR_MODE
{
    CCAA_ROTATOR_MODE_OPERATING = 0, // Normal operating mode
    CCAA_ROTATOR_MODE_CALIBRATION   // Configuration mode for setup
};

class CCAARotator
{
public:
        CCAARotator(void);
        bool setEnabled();
        void setDisabled();
        // => Check need range checking
        void setDirPin(int pin) { this->_dirPin = pin; };
        void setStepPin(int pin) { this->_stepPin = pin; };
        void setEnPin(int pin) { this->_enPin = pin; };
        void setMsPin(int pin) { this->_msPin = pin; };
        void setTxPin(int pin) { this->_txPin = pin; };
        void setRxPin(int pin) { this->_rxPin = pin; };
        void setDirPinLowHigh(int lowHigh) { this->_dirPinLowHigh = lowHigh; };
        void setDriverRunCurrent(int current);
        void setDriverHoldCurrent(int current);
        void setMotorTemperaturePin(int pin);
        void setMotorStepsPerRotation(int steps);
        void setMotorGearTeethCount(int count);
        void setRotatorGearTeethCount(int count);
        void setMicroSteps(int steps);
        void setRotatorMode(CCAA_ROTATOR_MODE mode, bool force = false);
        void setRotatorStepAdjustment(long steps, bool force = false);
        void setRotatorBacklash(int steps, bool force = false);
        void setRotatorPosition(float position, bool force = false); // Set the current position of the rotator in degrees
        void setRotatorSpeed(int speed, bool force = false);
        void setRotatorAcceleration(int acceleration, bool force = false);
        void setRotatorReverse(int reverse, bool force = false );
        void setMoveToPosition(float position);
        void setRotatorWrapPosition(float wrapPosition, bool force = false);
        void setCurrentAsHomePosition();
        void setRotatorHome(void);
        void setRotatorHomeType(CCAA_ROTATOR_HOME_TYPE homeType, bool force = false);
        void setRotatorHomingDirection(int direction, bool force = false);
        void setRotatorHomeOffset(long offset, bool force = false);
        void setRotatorHomeOnPowerUp(bool homeOnPowerUp) { this->_rotatorHomeOnPowerUp = homeOnPowerUp; };
        void setRotatorActiveZone(float degrees);
        void setRotatorRawStepsPosition(long steps);
        void setRotatorAbsolutePosition(float position, bool force = false);
        void setRotatorNotMoving() { this->_rotatorMoving = false; };

        int getDirPin() { return this->_dirPin; };
        int getStepPin() { return this->_stepPin; };
        int getEnPin() { return this->_enPin; };
        int getMsPin() { return this->_msPin; };
        int getTxPin() { return this->_txPin; };
        int getRxPin() { return this->_rxPin; };
        int getDirPinLowHigh() { return this->_dirPinLowHigh; };
        int getDriverRunCurrent() { return this->_DriverRunCurrent; };
        int getDriverHoldCurrent() { return this->_DriverHoldCurrent; };
        int getMotorTemperaturePin() { return this->_motorTemperaturePin; };    
        float getMotorTemperature() { return this->_motorTemperature; };
        int getMotorStepsPerRotation() { return this->_motorStepsPerRotation; };
        float getGearRatio() { return this->_gearRatio; };
        int getMotorGearTeethCount() { return this->_motorGearTeethCount; };
        int getRotatorGearTeethCount() { return this->_rotatorGearTeethCount; };
        int getMicroSteps() { return this->_microSteps; };
        CCAA_ROTATOR_MODE getRotatorMode() { return this->_rotatorMode; };
        long getRotatorStepAdjustment() { return this->_rotatorStepAdjustment; };
        int getBacklash() { return this->_backlash; };
        float getRotatorPosition( bool force = false );
        float getMoveToPosition() { return this->_lastMoveToPosition; };
        int getRotatorSpeed() { return this->_rotatorSpeed; };
        int getRotatorAcceleration() { return this->_rotatorAcceleration; };
        int getRotatorReverse() { return (int)this->_rotatorReverseDirection; };
        long getRotatorStepsPerRotation() { return this->_rotatorStepsPerRotation; };
        float getRotatorWrapPosition() { return this->_rotatorWrapPosition; };
        CCAA_ROTATOR_HOME_TYPE getRotatorHomeType() { return this->_rotatorHomeType; };
        int getRotatorHomingDirection();
        long getRotatorHomeOffset() { return this->_rotatorHomeOffset; };
        bool getRotatorHomeOnPowerUp() { return this->_rotatorHomeOnPowerUp; };
        bool getRotatorHoming() { return (this->_rotatorHoming || this->_rotatorHomeNow || this->_rotatorCalibrating); };
        float getRotatorActiveZone() { return this->_rotatorActiveDegrees; };
        long getRotatorRawStepsPosition();
        float getRotatorAbsolutePosition( bool force = false );
        float getRotatorAbsoluteOffset();
        bool getRotatorMoving();
        int getRotatorEnabled() { return (int) this->_rotatorEnabled; };

        bool rotatorAbortMove();
        void updateMotorTemperature( bool updateNow = true );
        void homeRotator();
        bool isRotatorReady() {return (this->_rotatorEnabled &&  !this->isRotatorBusy()); };;
        bool isRotatorBusy() {return (this->_rotatorHoming || this->_rotatorMoving || this->_rotatorCalibrating); };
        void rotatorIsMovingCallback();

        FastAccelStepperEngine *stepperEngine = nullptr;
        FastAccelStepper *stepper = nullptr;
        TMC2209 *driver;
        OneWire *oneWire;
        DallasTemperature *motorTemperatureSensor;

private:

        HardwareSerial & _serialStream = CCAA_DEFAULT_DRIVER_SERIAL_PORT;

        void _calculateAndSetMechanics();
        void _performRotationTo(long targetSteps);
        void _performHomeRotator( bool force = false );
        bool _homeToTarget(long steps, bool noLimit = false);
        long _degreesToSteps(float degrees) { return (long)(roundf(degrees * this->_rotatorStepsPerDegree)); };
        float _stepsToDegrees(long steps) { return (float)((float)steps * this->_rotatorDegreesPerStep); }; 
        long _calculateTargetPositionInSteps(float position);
        float _calculateCurrentPositionInDegrees(long currentPositionInSteps); 
        bool _calculateActiveZone();
        bool _testPositionInActiveZone(long position, long zoneStart, long zoneSize);
        void _targetPositionReachedCallback(long steps);
        void _savePreCalibrating();
        void _restorePostCalibrating();

        bool _rotatorEnabled;
        int _dirPin;                  // DIR GPIO pin
        int _stepPin;                 // STEP GPIO pin
        int _enPin;                   // EN GPIO pin
        int _msPin;                  // Micro switch GPIO pin
        int _txPin;                   // Hardware Serial TX GPIO pin
        int _rxPin;                   // Hardware Serial RX GPIO pin
        int _dirPinLowHigh;          // Stepper Dir Pin Low=0 High=1
        int _DriverRunCurrent;     // TMC2209 Run Current (0-100)
        int _DriverHoldCurrent;    // TMC2209 Hold Current (0-100)
        bool _motorTemperatureAvailable; // Motor temperature sensor configured
        int _motorTemperaturePin;     // Motor Temperature Sensor GPIO pin
        float _motorTemperature;        // Motor Temperature (degrees C)
        int _motorStepsPerRotation;         // Steps for one full rotation of the stepper motor
        float _gearRatio;                // Gear ratio of stepper motor to rotator
        int _motorGearTeethCount; // Motor Gear Teeth Count
        int _rotatorGearTeethCount; // Rotator Gear Teeth Count
        int _microSteps;               // MICRO STEPS of the stepper motor
        CCAA_ROTATOR_MODE _rotatorMode; // Rotator mode: 0=Operating mode, 1=Calibration mode
        int _backlash;                 // Backlash in steps
        long _pulleyOffsetSteps;           // Amount of pulley error over 360 degrees in steps
        long _rotatorStepAdjustment;       // Total step adjustment over 360 degrees in steps
        float _rotatorPosition;             // current position of the rotator in degrees
        float _lastMoveToPosition;              // last position moved to
        int _rotatorSpeed;                 // Maximum speed of the stepper motor in steps per second
        int _rotatorAcceleration;             // Acceleration of the stepper motor in steps per second squared
        long _rotatorStepsPerRotation; // Steps for one full rotation of the rotator
        float _rotatorStepsPerDegree; // Steps per degree of the rotator
        double _rotatorDegreesPerStep; // Degrees per step of the rotator
        bool _rotatorReverseDirection; 
        long _rotatorLastDirection; // Last direction of the rotator
        long _homePosition = 0; // Home position in steps
        float _rotatorWrapPosition; // Wrap position to prevent wire wrapping
        long _rotatorWrapOffset; // Wire wrap position offset in steps
        float _rotatorAbsolutePosition; // Used before Rotator is enabled to restore offset during enable
        long _rotatorAbsolutePositionOffset; // Absolute position offset in steps
        float _rotatorActiveDegrees; // Number of degrees the rotator can move centered opposite the wrap position
        long _rotatorActiveZoneStart; // Start of active zone in steps
        long _rotatorActiveZoneEnd;   // End of active zone in steps
        long _rotatorActiveDirection; // Direction towards active zone midpoint (1 = increasing steps, -1 = decreasing steps, 0 = at midpoint)
        int _rotatorWrapZoneExit; // Wrap zone exit direction (1 = increasing steps, -1 = decreasing steps, 0 = not in wrap zone)
        bool _rotatorMoving; // Flag to indicate if the rotator is currently moving
        bool _rotatorHoming; // Flag to indicate if the rotator is currently homing
        bool _rotatorCalibrating; // Flag to indicate rotator is calibrating 360 rotation adjustment
        int _rotatorHomingDirection; // Direction of homing
        bool _rotatorHomeNow; // Flag to indicate if the rotator should home now
        long _rotatorRawStepsToHome;
        CCAA_ROTATOR_HOME_TYPE _rotatorHomeType;
        long _rotatorHomeOffset; // Home offset in steps
        bool _rotatorHomeOnPowerUp; // Flag to indicate if the rotator should home on power-up
        CCAA_ROTATOR_HOME_TYPE _saveRotatorHomeType = CCAA_ROTATOR_HOME_TO_ZERO;
        int _saveRotatorHomeDirection = 0;
        long _saveRotatorHomeOffset = 0L;
        int _saveRotatorDirection = 0;
        int _saveRotatorBacklash = 0;
        long _saveRotatorStepAdjustment = 0L;

};

#endif