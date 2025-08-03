// ******************************************************************
// CheapoCAA Dew Controller configuration and management
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2025. All Rights Reserved.
// ******************************************************************

#include <Arduino.h>
#include <ArduinoJson.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAAVars.h"
#include "CCAASetup.h"
#include "CCAARotator.h"

CCAARotator::CCAARotator(void)
{
    // Initialize all rotator motor and driver as disabled
    LOG_DEBUG("CCAARotator::CAARotator", "Setup and configure rotator");
    
    this->_stepper = new ESP_FlexyStepper();
    this->_stepper->startAsService(0); // Start the stepper service on core 0
    this->_driver = new TMC2209();
    // this->_oneWire = new OneWire(this->); move to setup
    this->_DriverHoldCurrent = CCAA_DEFAULT_DRIVER_HOLD_CURRENT;
    this->_DriverRunCurrent = CCAA_DEFAULT_DRIVER_RUN_CURRENT;
    this->_dirPin = CCAA_DEFAULT_DRIVER_DIR_PIN;
    this->_stepPin = CCAA_DEFAULT_DRIVER_STEP_PIN;
    this->_enPin = CCAA_DEFAULT_DRIVER_EN_PIN;
    this->_backlash = CCAA_DEFAULT_ROTATOR_BACKLASH;
    this->_txPin = CCAA_DEFAULT_DRIVER_TX_PIN;
    this->_rxPin = CCAA_DEFAULT_DRIVER_RX_PIN;
    this->_motorTemperaturePin = CCAA_DEFAULT_MOTOR_TEMPERATURE_PIN;
    this->_gearRatio = CCAA_DEFAULT_ROTATOR_GEAR_RATIO;
    this->_microSteps = CCAA_DEFAULT_ROTATOR_MICRO_STEPS;
    this->_motorStepsPerRotation = CCAA_DEFAULT_ROTATOR_STEPPER_STEPS;
    this->_rotatorStepsPerRotation = this->_motorStepsPerRotation * this->_gearRatio * this->_microSteps;
    this->_rotatorPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_lastMoveToPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorSpeed = CCAA_DEFAULT_ROTATOR_SPEED;
    this->_rotatorAcceleration = CCAA_DEFAULT_ROTATOR_ACCELERATION;
    this->_rotatorReverseDirection = CCAA_DEFAULT_ROTATOR_REVERSE_DIRECTION;
    this->_rotatorLastDirection = 0; // Initialize last direction to unknown
    this->_rotatorEnabled = false;

    this->_driver->disable();
    this->_stepper->disableDriver();

}

bool CCAARotator::setEnabled()
{
    this->_rotatorEnabled = true;
    LOG_DEBUG("setEnabled", "Rotator enabling rotator.");
    // Set driver configuration
    this->_driver->setup(this->_serialStream, CCAA_DEFAULT_DRIVER_SERIAL_BAUD, TMC2209::SERIAL_ADDRESS_0, this->_rxPin, this->_txPin);
    this->_driver->setHardwareEnablePin(this->_enPin);
    this->_driver->setMicrostepsPerStep(this->_microSteps);
    this->_driver->setPowerDownDelay(10);
    this->_driver->setHoldDelay(CCAA_DEFAULT_DRIVER_HOLD_DELAY);
    this->_driver->setHoldCurrent(this->_DriverHoldCurrent);
    this->_driver->setRunCurrent(this->_DriverRunCurrent);
    this->_driver->setStandstillMode(TMC2209::NORMAL);
    this->_driver->enableAutomaticCurrentScaling();
    this->_driver->enableAnalogCurrentScaling();
    this->_driver->enableAutomaticGradientAdaptation();
    this->_driver->setCoolStepCurrentIncrement(TMC2209::CURRENT_INCREMENT_8);
    this->_driver->setCoolStepMeasurementCount(TMC2209::MEASUREMENT_COUNT_1);
    this->_driver->setCoolStepDurationThreshold(2000);
    this->_driver->enableCoolStep(2, 2); 
    if (this->_rotatorReverseDirection) {
        this->_driver->enableInverseMotorDirection();
    } else {
        this->_driver->disableInverseMotorDirection();
    }
    this->_driver->enable();
    
    // Set stepper configuration
    this->_stepper->connectToPins(this->_stepPin, this->_dirPin);
    this->_stepper->setEnablePin(this->_enPin);

    this->_rotatorStepsPerRotation = this->_motorStepsPerRotation * this->_gearRatio * this->_microSteps;

    // Calculate and set speed and acceleration in steps per second
    float speedInStepsPerSecond = ROTATOR_SPEED_RATE[this->_rotatorSpeed] * this->_rotatorStepsPerRotation / 360.0;
    float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
    this->_stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
    this->_stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
    this->_stepper->setSpeedInStepsPerSecond(speedInStepsPerSecond);

    // Move 2 times microsteps back and forth to ensure the stepper is initialized
    LOG_DEBUG("setEnabled", "Energize and align motor. Before position: " << String(this->_stepper->getCurrentPositionInSteps()) << " steps ");
    this->_stepper->setTargetPositionRelativeInSteps(2 * this->_microSteps); 
    unsigned long nowMillis = millis();
    unsigned long littleDelay = 0;
    while (littleDelay < 1000ul) { 
        littleDelay = millis() - nowMillis;
    }
    LOG_DEBUG("setEnabled", "Energize and align motor. Middle position: " << String(this->_stepper->getCurrentPositionInSteps()) << " steps ");
    this->_stepper->setTargetPositionRelativeInSteps(-2 * this->_microSteps);
    littleDelay = 0;
    nowMillis = millis();
    while (littleDelay < 1000ul) { 
        littleDelay = millis() - nowMillis;
    }
    LOG_DEBUG("setEnabled", "Energize and align motor. After position: " << String(this->_stepper->getCurrentPositionInSteps()) << " steps ");

    // Set the current position and target position to the initial rotator position
    this->_stepper->setCurrentPositionInSteps(this->_rotatorPosition * this->_rotatorStepsPerRotation / 360.0);
    this->_stepper->setTargetPositionInSteps(this->_rotatorPosition * this->_rotatorStepsPerRotation / 360.0);
    this->_lastMoveToPosition = this->_rotatorPosition; // Initialize last move to position
    
    this->_stepper->enableDriver();
    LOG_DEBUG("setEnabled", "Rotator enabled with Stepper and TMC2209 configured");

    return true;
}
void CCAARotator::setMoveToPosition(float position)
{
    if (this->_rotatorEnabled) 
    {
        if (position >= CCAA_ROTATOR_MIN_POSITION && position <= CCAA_ROTATOR_MAX_POSITION) 
        {
            // Convert position to steps
            int targetSteps = (int)(position * this->_rotatorStepsPerRotation / 360.0);
            long currentPosition = this->_stepper->getCurrentPositionInSteps();
            int moveDirection = (targetSteps > currentPosition) ? 1 : -1;

            moveDirection *= CCAA_ROTATOR_DIRECTION[(int)this->_rotatorReverseDirection];

            // If the direction has changed, apply backlash compensation
            if ((this->_backlash != 0) && (this->_rotatorLastDirection !=0) && (moveDirection != this->_rotatorLastDirection))
            {
                int backlashSteps = (moveDirection * this->_backlash);
                LOG_DEBUG("setMoveToPosition", "Applying backlash: " << backlashSteps << " steps.");
                LOG_DEBUG("setMoveToPosition", "Current position before backlash: " << String(currentPosition) << " steps.");
                LOG_DEBUG("setMoveToPosition", "New current position after backlash: " << String(currentPosition + backlashSteps) << " steps.");
                this->_stepper->setCurrentPositionInSteps(currentPosition + backlashSteps);
                this->_stepper->setTargetPositionInSteps(currentPosition + backlashSteps);
            }

            this->_rotatorLastDirection = moveDirection; // Update last direction
            this->_lastMoveToPosition = position; // Update last move to position
            this->_stepper->setTargetPositionInSteps(targetSteps);
            LOG_DEBUG("setMoveToPosition", "Target position set to: " << String(position) << " degrees (" << String(targetSteps) << " steps), moving "
                        << (moveDirection == 1 ? "forward" : "backward") );
        }
        else
        {
        LOG_ERROR("setMoveToPosition", "Position out of bounds: " << position);
        }
    }
    else
    {
        LOG_ERROR("setMoveToPosition", "Rotator is not enabled");
    }
    
}

void CCAARotator::setRotatorPosition(float position)
{
    //if (!this->_rotatorEnabled) {
    //   LOG_ERROR("setRotatorPosition", "Rotator is not enabled");
    //    return;
    //}
    
    // Convert position to steps
    long currentSteps = (long)(position * this->_rotatorStepsPerRotation / 360.0);
    this->_stepper->setCurrentPositionInSteps(currentSteps);
    this->_stepper->setTargetPositionInSteps(currentSteps);
    this->_rotatorPosition = position;
    LOG_DEBUG("setRotatorPosition", "Current position set to: " << String(position) << " degrees (" << String(currentSteps) << " steps)");
    
    return;
}
bool CCAARotator::abortMove()
{
    if (!this->_rotatorEnabled) {
        LOG_ERROR("abortMove", "Rotator is not enabled");
        return false;
    }
 
    if (!this->rotatorMoving()) {
        LOG_DEBUG("abortMove", "Rotator is not moving, no action taken");
        return false;
    }
    this->_stepper->emergencyStop();
    this->_rotatorPosition = this->_stepper->getCurrentPositionInSteps() * 360.0 / this->_rotatorStepsPerRotation;
    LOG_DEBUG("abortMove", "Movement aborted");
    
    return true;
}
bool CCAARotator::rotatorMoving()
{
    if (!this->_rotatorEnabled) {
        LOG_ERROR("rotatorMoving", "Rotator is not enabled");
        return false;
    }
    
    bool moving = (this->_stepper->motionComplete() == false);
    LOG_DEBUG("rotatorMoving", "Rotator moving: " << ( moving ? "true" : "false"));
    
    return moving;
}

float CCAARotator::getRotatorPosition() { 
    this->_rotatorPosition = this->_stepper->getCurrentPositionInSteps() * 360.0 / this->_rotatorStepsPerRotation;
    LOG_DEBUG("getRotatorPosition", "Current rotator position: " << String(this->_rotatorPosition) << " degrees");
    return this->_rotatorPosition; 
}

void CCAARotator::setRotatorReverse(int reverse)
{
    this->_rotatorReverseDirection = (reverse >= 1);
    if (this->_rotatorReverseDirection) {
        this->_driver->enableInverseMotorDirection();
    } else {
        this->_driver->disableInverseMotorDirection();
    }
    LOG_DEBUG("setRotatorReverse", "Rotator direction set to: " << (this->_rotatorReverseDirection ? "Forward" : "Reverse"));
}

void CCAARotator::setRotatorSpeed(int speed)
{
    if (speed < ROTATOR_RATE_SLOW || speed > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorSpeed", "Invalid speed value: " << speed);
    }
    else
    {
        float speedInStepsPerSecond = ROTATOR_SPEED_RATE[speed] * this->_rotatorStepsPerRotation / 360.0;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
        
        this->_rotatorSpeed = speed;
        this->_stepper->setSpeedInStepsPerSecond(speedInStepsPerSecond);
        this->_stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        this->_stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        LOG_DEBUG("setRotatorSpeed", "Rotator speed set to: " << String(speedInStepsPerSecond) << " steps/second. Acceleration set to: " 
                    << String(accelerationInStepsPerSecond) << " steps/second^2");
    }
    return;
}
void CCAARotator::setRotatorAcceleration(int acceleration)
{
    if (acceleration < ROTATOR_RATE_SLOW || acceleration > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorAcceleration", "Invalid acceleration value: " << acceleration);
    }
    else
    {
        float speedInStepsPerSecond = ROTATOR_SPEED_RATE[this->_rotatorSpeed] * this->_rotatorStepsPerRotation / 360.0;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[acceleration] * speedInStepsPerSecond;
        
        this->_rotatorAcceleration = acceleration;
        this->_stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        this->_stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        LOG_DEBUG("setRotatorAcceleration", "Rotator acceleration set to: " << String(accelerationInStepsPerSecond) << " steps/second^2");
    }
    return;
}

void CCAARotator::setBacklash(int steps)
{
    if (steps < 0) {
        LOG_ERROR("setBacklash", "Invalid backlash value: " << steps);
        return;
    }
    
    this->_backlash = steps;
    LOG_DEBUG("setBacklash", "Backlash set to: " << steps << " steps");
}