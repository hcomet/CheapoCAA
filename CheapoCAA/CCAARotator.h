// ******************************************************************
// CheapoCAA Dew Controller configuration and management
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2025. All Rights Reserved.
// ******************************************************************
#ifndef MY_CCAAROTATOR_H
#define MY_CCAAROTATOR_H

#include <Arduino.h>
#include <TMC2209.h>
#include <ESP_FlexyStepper.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "CCAADefines.h"
#include "CCAAVars.h"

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
    0.5, // Slow - 0.5 times speed
    0.333, // Medium - 0.333 times speed
    1.0  // Fast - 1.0 times speed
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

struct rotatorSettings
{
        int stepsPerRotation;         // Steps for one full rotation of the stepper motor
        int gearRatio;                // Gear ratio of stepper motor to rotator
        int microSteps;               // MICRO STEPS of the stepper motor
        int backlash;                 // Backlash in steps
        int fullRotation;             // Full rotation of the rotator in degrees
        float stepAngle;              // Step angle of the stepper motor in degrees
        int maxSpeed;                 // Maximum speed of the stepper motor in steps per second
        int acceleration;             // Acceleration of the stepper motor in steps per second squared
};

class CCAARotator
{
public:
        CCAARotator(void);
        bool setEnabled();
        void setDisabled() { this->_rotatorEnabled = false; };
        void setDirPin(int pin) { this->_dirPin = pin; };
        void setStepPin(int pin) { this->_stepPin = pin; };
        void setEnPin(int pin) { this->_enPin = pin; };
        void setTxPin(int pin) { this->_txPin = pin; };
        void setRxPin(int pin) { this->_rxPin = pin; };
        void setDriverRunCurrent(int current) { this->_DriverRunCurrent = current; };
        void setDriverHoldCurrent(int current) { this->_DriverHoldCurrent = current; };
        void setMotorTemperaturePin(int pin) { this->_motorTemperaturePin = pin; };
        void setMotorStepsPerRotation(int steps) { this->_motorStepsPerRotation = steps; };
        void setGearRatio(int ratio) { this->_gearRatio = ratio; };
        void setMicroSteps(int steps) { this->_microSteps = steps; };
        void setBacklash(int steps);
        void setRotatorPosition(float position);
        void setRotatorSpeed(int speed);
        void setRotatorAcceleration(int acceleration);
        void setRotatorReverse(int reverse);
        void setMoveToPosition(float position);

        int getDirPin() { return this->_dirPin; };
        int getStepPin() { return this->_stepPin; };
        int getEnPin() { return this->_enPin; };
        int getTxPin() { return this->_txPin; };
        int getRxPin() { return this->_rxPin; };
        int getDriverRunCurrent() { return this->_DriverRunCurrent; };
        int getDriverHoldCurrent() { return this->_DriverHoldCurrent; };
        int getMotorTemperaturePin() { return this->_motorTemperaturePin; };    
        float getMotorTemperature() { return this->_motorTemperature; };
        int getMotorStepsPerRotation() { return this->_motorStepsPerRotation; };
        int getGearRatio() { return this->_gearRatio; };
        int getMicroSteps() { return this->_microSteps; };
        int getBacklash() { return this->_backlash; };
        float getRotatorPosition();
        float getMoveToPosition() { return this->_lastMoveToPosition; };
        int getRotatorSpeed() { return this->_rotatorSpeed; };
        int getRotatorAcceleration() { return this->_rotatorAcceleration; };
        int getRotatorReverse() { return (int)this->_rotatorReverseDirection; };

        bool abortMove();
        bool rotatorMoving();


private:
        ESP_FlexyStepper *_stepper;
        TMC2209 *_driver;
        // OneWire *_oneWire; move to setup

        HardwareSerial & _serialStream = CCAA_DEFAULT_DRIVER_SERIAL_PORT;

        bool _rotatorEnabled;
        int _dirPin;                  // DIR GPIO pin
        int _stepPin;                 // STEP GPIO pin
        int _enPin;                   // EN GPIO pin
        int _txPin;                   // Hardware Serial TX GPIO pin
        int _rxPin;                   // Hardware Serial RX GPIO pin
        int _DriverRunCurrent;     // TMC2209 Run Current (0-100)
        int _DriverHoldCurrent;    // TMC2209 Hold Current (0-100)
        int _motorTemperaturePin;     // Motor Temperature Sensor GPIO pin
        float _motorTemperature;        // Motor Temperature (degrees C)
        int _motorStepsPerRotation;         // Steps for one full rotation of the stepper motor
        int _gearRatio;                // Gear ratio of stepper motor to rotator
        int _microSteps;               // MICRO STEPS of the stepper motor
        int _backlash;                 // Backlash in steps
        float _rotatorPosition;             // Full rotation of the rotator in degrees
        float _lastMoveToPosition;              // last position moved to
        int _rotatorSpeed;                 // Maximum speed of the stepper motor in steps per second
        int _rotatorAcceleration;             // Acceleration of the stepper motor in steps per second squared
        long _rotatorStepsPerRotation; // Steps for one full rotation of the rotator
        bool _rotatorReverseDirection;
        int _rotatorLastDirection; // Last direction of the rotator

};

#endif