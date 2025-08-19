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
    
    this->stepper = new ESP_FlexyStepper();
    this->stepper->startAsService(0); // Start the stepper service on core 0
    this->driver = new TMC2209();
    // this->oneWire = new OneWire(this->); move to setup
    this->_DriverHoldCurrent = CCAA_DEFAULT_DRIVER_HOLD_CURRENT;
    this->_DriverRunCurrent = CCAA_DEFAULT_DRIVER_RUN_CURRENT;
    this->_dirPin = CCAA_DEFAULT_DRIVER_DIR_PIN;
    this->_stepPin = CCAA_DEFAULT_DRIVER_STEP_PIN;
    this->_enPin = CCAA_DEFAULT_DRIVER_EN_PIN;
    this->_msPin = CCAA_DEFAULT_MICRO_SWITCH_PIN; 
    this->_backlash = CCAA_DEFAULT_ROTATOR_BACKLASH;
    this->_txPin = CCAA_DEFAULT_DRIVER_TX_PIN;
    this->_rxPin = CCAA_DEFAULT_DRIVER_RX_PIN;
    this->_microSteps = CCAA_DEFAULT_ROTATOR_MICRO_STEPS;
    this->_motorStepsPerRotation = CCAA_DEFAULT_ROTATOR_STEPPER_STEPS;
    this->_motorGearTeethCount = CCAA_DEFAULT_MOTOR_GEAR_TEETH_COUNT;
    this->_rotatorGearTeethCount = CCAA_DEFAULT_ROTATOR_GEAR_TEETH_COUNT;
    this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
    this->_rotatorStepsPerRotation = roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio);
    this->_rotatorStepsPerDegree = ((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) / 360.0F;
    this->_homePosition = CCAA_ROTATOR_HOME_IN_STEPS; // Set home position to 180 degrees in steps
    this->_wrapOffset = this->_rotatorStepsPerRotation / 2L; // Default home offset to 180 degrees
    this->_rotatorPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_lastMoveToPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorSpeed = CCAA_DEFAULT_ROTATOR_SPEED;
    this->_rotatorAcceleration = CCAA_DEFAULT_ROTATOR_ACCELERATION;
    this->_rotatorReverseDirection = CCAA_DEFAULT_ROTATOR_REVERSE_DIRECTION;
    this->_rotatorHomingDirection = (CCAA_DEFAULT_ROTATOR_HOME_DIRECTION == 1) ? -1 : 1;
    this->_rotatorLastDirection = 0; // Initialize last direction to unknown
    this->_rotatorHoming = false; // Initialize homing flag to false
    this->_rotatorHomeNow = false; // Initialize home now flag to false
    this->_rotatorEnabled = false;

    this->driver->disable();
    this->stepper->disableDriver();

    // Set default temperature sensor pin
    this->_motorTemperaturePin = CCAA_DEFAULT_MOTOR_TEMPERATURE_PIN;
    this->_motorTemperature = -127.0F; // Initialize motor temperature to invalid

}

bool CCAARotator::setEnabled()
{
    this->_rotatorEnabled = true;
    LOG_DEBUG("setEnabled", "Rotator enabling rotator.");
    // Set driver configuration
    this->driver->setup(this->_serialStream, CCAA_DEFAULT_DRIVER_SERIAL_BAUD, TMC2209::SERIAL_ADDRESS_0, this->_rxPin, this->_txPin);
    this->driver->setHardwareEnablePin(this->_enPin);
    this->driver->setMicrostepsPerStep(this->_microSteps);
    this->driver->setPowerDownDelay(10);
    this->driver->setHoldDelay(CCAA_DEFAULT_DRIVER_HOLD_DELAY);
    this->driver->setHoldCurrent(this->_DriverHoldCurrent);
    this->driver->setRunCurrent(this->_DriverRunCurrent);
    this->driver->setStandstillMode(TMC2209::NORMAL);
    this->driver->enableAutomaticCurrentScaling();
    this->driver->enableAnalogCurrentScaling();
    this->driver->enableAutomaticGradientAdaptation();
    this->driver->setCoolStepCurrentIncrement(TMC2209::CURRENT_INCREMENT_8);
    this->driver->setCoolStepMeasurementCount(TMC2209::MEASUREMENT_COUNT_1);
    this->driver->setCoolStepDurationThreshold(2000);
    this->driver->enableCoolStep(2, 2); 
    if (this->_rotatorReverseDirection) {
        this->driver->enableInverseMotorDirection();
    } else {
        this->driver->disableInverseMotorDirection();
    }
    this->driver->enable();
    
    // Set stepper configuration
    this->stepper->connectToPins(this->_stepPin, this->_dirPin);
    this->stepper->setEnablePin(this->_enPin);

    // Calculate Gear Ratio
    this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
    // Calculate the rotator steps per rotation based on the new gear ratio   
    this->_rotatorStepsPerRotation = roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio);
    // Calculate the steps per degree of the rotator
    this->_rotatorStepsPerDegree = ((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) / 360.0F;
    
    // Calculate and set speed and acceleration in steps per second
    float speedInStepsPerSecond = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] / 360.0F) * (float)this->_rotatorStepsPerRotation ;
    float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
    this->stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
    this->stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
    this->stepper->setSpeedInStepsPerSecond(speedInStepsPerSecond);

    // Move 2 times microsteps back and forth to ensure the stepper is initialized
    LOG_DEBUG("setEnabled", "Energize and align motor. Before position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps ");
    this->stepper->setTargetPositionRelativeInSteps(2 * this->_microSteps); 
    unsigned long nowMillis = millis();
    unsigned long littleDelay = 0;
    while (littleDelay < 1000ul) { 
        littleDelay = millis() - nowMillis;
    }
    LOG_DEBUG("setEnabled", "Energize and align motor. Middle position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps ");
    this->stepper->setTargetPositionRelativeInSteps(-2 * this->_microSteps);
    littleDelay = 0;
    nowMillis = millis();
    while (littleDelay < 1000ul) { 
        littleDelay = millis() - nowMillis;
    }
    LOG_DEBUG("setEnabled", "Energize and align motor. After position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps ");

    // Set the current position and target position to the initial rotator position
    long setPositionInSteps = this->_calculateTargetPositionInSteps(this->_rotatorPosition);
    this->stepper->setCurrentPositionInSteps(setPositionInSteps);
    this->stepper->setTargetPositionInSteps(setPositionInSteps);
    this->_lastMoveToPosition = this->_rotatorPosition; // Initialize last move to position
    
    this->stepper->enableDriver();
    LOG_DEBUG("setEnabled", "Rotator enabled with Stepper and TMC2209 configured");

    // Initialize the motor temperature sensor
    
    if (this->_motorTemperaturePin >= 0)
    {
        this->oneWire = new OneWire(this->_motorTemperaturePin);
        this->motorTemperatureSensor = new DallasTemperature(this->oneWire);
        this->motorTemperatureSensor->begin();
        this->motorTemperatureSensor->requestTemperatures();
        this->_motorTemperature = this->motorTemperatureSensor->getTempCByIndex(0);
        LOG_DEBUG("setEnabled", "Motor temperature sensor initialized. Current temperature: " << String(this->_motorTemperature) << " °C");
    }
    
    return true;
}

void CCAARotator::setMoveToPosition(float position)
{
    if (this->_rotatorEnabled)
    {
        if (this->_rotatorHoming) {
            LOG_ERROR("setMoveToPosition","Cannot set Move to position when rotator is homing.");
            return;
        }
        if (position >= CCAA_ROTATOR_MIN_POSITION && position <= CCAA_ROTATOR_MAX_POSITION) 
        {
            // Convert position to steps adjust to home offset
            long targetSteps = this->_calculateTargetPositionInSteps(position);
            long currentPosition = this->stepper->getCurrentPositionInSteps();
            int moveDirection = (targetSteps > currentPosition) ? 1 : -1;

            moveDirection *= CCAA_ROTATOR_DIRECTION[(int)this->_rotatorReverseDirection];

            // If the direction has changed, apply backlash compensation
            if ((this->_backlash != 0) && (this->_rotatorLastDirection !=0) && (moveDirection != this->_rotatorLastDirection))
            {
                int backlashSteps = (moveDirection * this->_backlash);
                LOG_DEBUG("setMoveToPosition", "Applying backlash: " << backlashSteps << " steps.");
                LOG_DEBUG("setMoveToPosition", "Current position before backlash: " << String(currentPosition) << " steps.");
                LOG_DEBUG("setMoveToPosition", "New current position after backlash: " << String(currentPosition + backlashSteps) << " steps.");
                this->stepper->setCurrentPositionInSteps(currentPosition + backlashSteps);
                this->stepper->setTargetPositionInSteps(currentPosition + backlashSteps);
            }

            this->_rotatorLastDirection = moveDirection; // Update last direction
            this->_lastMoveToPosition = position; // Update last move to position
            this->stepper->setTargetPositionInSteps(targetSteps);
            LOG_DEBUG("setMoveToPosition", "homeOffset: " << String(this->_wrapOffset) << " steps, targetSteps: " << String(targetSteps) 
                        << " steps, currentPosition: " << String(currentPosition));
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
    if (!this->_rotatorHoming && !this->rotatorMoving())
    {
        if (this->_rotatorEnabled)
        {
        // Recalculate home offset
            LOG_DEBUG("setRotatorPosition", "Rotator Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current Home Offset: " << String(this->_wrapOffset) << " steps");
            this->_wrapOffset = this->stepper->getCurrentPositionInSteps() - this->_degreesToSteps(position);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << String(position) << " degrees (Offset:" << String(this->_wrapOffset) << " steps)");
        }
        else
        {
            // Use current Home Offset to set the position in steps
            long targetSteps = this->_calculateTargetPositionInSteps(position);
            LOG_DEBUG("setRotatorPosition", "Rotator NOT Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current Home Offset: " << String(this->_wrapOffset) << " steps");
            this->stepper->setCurrentPositionInSteps(targetSteps);
            this->stepper->setTargetPositionInSteps(targetSteps);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << String(position) << " degrees (Target:" << String(targetSteps) << " steps)");
         
        }
    }
    else
    {
        LOG_ERROR("setRotatorPosition", "Cannot set position while rotator is moving");
    }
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
    this->stepper->emergencyStop();
    this->_rotatorPosition = this->stepper->getCurrentPositionInSteps() * 360.0 / this->_rotatorStepsPerRotation;
    LOG_DEBUG("abortMove", "Movement aborted");
    
    return true;
}
bool CCAARotator::rotatorMoving()
{
    if (!this->_rotatorEnabled) {
        LOG_ERROR("rotatorMoving", "Rotator is not enabled");
        return false;
    }
    
    bool moving = (this->stepper->motionComplete() == false);
    LOG_DEBUG("rotatorMoving", "Rotator moving: " << ( moving ? "true" : "false"));
    
    return moving;
}

float CCAARotator::getRotatorPosition() { 
    if (this->_rotatorHoming)
    {
        LOG_ERROR("getRotatorPosition", "Cannot get position while homing is in progress");
        return this->_rotatorPosition; // Return current position even if homing is in progress
    }
    float currentPosition = this->_calculateCurrentPositionInDegrees(this->stepper->getCurrentPositionInSteps());
    this->_rotatorPosition = currentPosition;
    LOG_DEBUG("getRotatorPosition", "Current rotator position: " << String(this->_rotatorPosition) << " degrees");
    return this->_rotatorPosition; 
}

void CCAARotator::setRotatorReverse(int reverse)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setRotatorReverse", "Cannot set rotator reverse direction while homing is in progress");
        return;
    }
    this->_rotatorReverseDirection = (reverse >= 1);
    if (this->_rotatorReverseDirection) {
        this->driver->enableInverseMotorDirection();
    } else {
        this->driver->disableInverseMotorDirection();
    }
    LOG_DEBUG("setRotatorReverse", "Rotator direction set to: " << (this->_rotatorReverseDirection ? "Forward" : "Reverse"));
}

void CCAARotator::setRotatorSpeed(int speed)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setRotatorSpeed", "Cannot set rotator speed while homing is in progress");
        return;
    }
    if (speed < ROTATOR_RATE_SLOW || speed > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorSpeed", "Invalid speed value: " << speed);
    }
    else
    {
        float speedInStepsPerSecond = ROTATOR_SPEED_RATE[speed] * this->_rotatorStepsPerRotation / 360.0;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
        
        this->_rotatorSpeed = speed;
        this->stepper->setSpeedInStepsPerSecond(speedInStepsPerSecond);
        this->stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        this->stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        LOG_DEBUG("setRotatorSpeed", "Rotator speed set to: " << String(speedInStepsPerSecond) << " steps/second. Acceleration set to: " 
                    << String(accelerationInStepsPerSecond) << " steps/second^2");
    }
    return;
}
void CCAARotator::setRotatorAcceleration(int acceleration)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setRotatorAcceleration", "Cannot set rotator acceleration while homing is in progress");
        return;
    }
    if (acceleration < ROTATOR_RATE_SLOW || acceleration > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorAcceleration", "Invalid acceleration value: " << acceleration);
    }
    else
    {
        float speedInStepsPerSecond = ROTATOR_SPEED_RATE[this->_rotatorSpeed] * this->_rotatorStepsPerRotation / 360.0;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[acceleration] * speedInStepsPerSecond;
        
        this->_rotatorAcceleration = acceleration;
        this->stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        this->stepper->setDecelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        LOG_DEBUG("setRotatorAcceleration", "Rotator acceleration set to: " << String(accelerationInStepsPerSecond) << " steps/second^2");
    }
    return;
}

void CCAARotator::setBacklash(int steps)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setBacklash", "Cannot set backlash while homing is in progress");
        return;
    }
    if (steps < 0) {
        LOG_ERROR("setBacklash", "Invalid backlash value: " << steps);
        return;
    }
    
    this->_backlash = steps;
    LOG_DEBUG("setBacklash", "Backlash set to: " << steps << " steps");
}

void CCAARotator::setCurrentAsHomePosition()
{
    // Cannot be done if rotator is moving
    if (!this->_rotatorHoming && !this->rotatorMoving()) 
    {
        // Set the current position as home position
        // Rotator will now only move 180 degrees in either direction from home
        long homeInSteps = (this->_rotatorStepsPerRotation / 2L); // 180 degrees in steps

        // First adjust home offset to match the current position
        this->_wrapOffset = this->_degreesToSteps(this->getRotatorPosition()) - homeInSteps;

        // Set both driver current postion and target as 180 degrees in steps
        this->stepper->setCurrentPositionInSteps(homeInSteps);
        this->stepper->setTargetPositionInSteps(homeInSteps);
        
        LOG_DEBUG("setCurrentAsHomePosition", "Home position set to current Rotator position.");
    }
    else
    {
        LOG_ERROR("setCurrentAsHomePosition", "Rotator is currently moving, cannot set home position");
    }
    return;
}

long CCAARotator::_calculateTargetPositionInSteps(float position)
{
    long targetSteps = this->_degreesToSteps(position) + this->_wrapOffset;

    if (targetSteps <0)
    {
        targetSteps += this->_rotatorStepsPerRotation;
    }
    else if (targetSteps > this->_rotatorStepsPerRotation)
    {
        targetSteps -= this->_rotatorStepsPerRotation;
    }
    // Convert position to steps and adjust to home offset
    return targetSteps;
}

float CCAARotator::_calculateCurrentPositionInDegrees(long currentPositionInSteps)
{
    // Convert steps to degrees and adjust for home offset
    float position = this->_stepsToDegrees(currentPositionInSteps - this->_wrapOffset);
    LOG_DEBUG("_calculateCurrentPositionInDegrees", "Current position in steps: " << String(currentPositionInSteps) 
                << ", Home offset: " << String(this->_wrapOffset) << ", Calculated position: " << String(position) << " degrees");
    
    // Ensure position is within bounds
    if (position < CCAA_ROTATOR_MIN_POSITION) {
        position += CCAA_ROTATOR_MAX_POSITION;
    } else if (position > CCAA_ROTATOR_MAX_POSITION) {
        position -= CCAA_ROTATOR_MAX_POSITION;
    }
    
    return position;
}

void CCAARotator::setWrapOffset(long offset)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setWrapOffset", "Cannot set home offset while homing is in progress");
        return;
    }
    // Set the home offset in steps
    this->_wrapOffset = offset;

    if (this->_rotatorEnabled) {
        // Adjust the position for the new home offset
        long currentPositionInSteps = this->_calculateTargetPositionInSteps(this->_rotatorPosition);
        this->stepper->setCurrentPositionInSteps(currentPositionInSteps);
        this->stepper->setTargetPositionInSteps(currentPositionInSteps);
        LOG_DEBUG("setWrapOffset", "Home offset set to: " << String(offset) << " steps, current position adjusted to: " 
                    << String(this->stepper->getCurrentPositionInSteps()) << " steps");
    }
    LOG_DEBUG("setWrapOffset", "Home offset set to: " << String(this->_wrapOffset) << " steps");
}

void CCAARotator::setMotorGearTeethCount(int count)
{
    if (count <= 0) {
        LOG_ERROR("setMotorGearTeethCount", "Invalid motor gear teeth count: " << count);
        return;
    }
    
    this->_motorGearTeethCount = count;
    LOG_DEBUG("setMotorGearTeethCount", "Motor gear teeth count set to: " << count);

    if (this->_rotatorEnabled)
    {
        // Recalculate Gear Ratio
        this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
        LOG_DEBUG("setMotorGearTeethCount", "Recalculated Gear Ratio: " << String(this->_gearRatio));
        // Recalculate the rotator steps per rotation based on the new gear ratio   
        this->_rotatorStepsPerRotation = roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio);
        LOG_DEBUG("setMotorGearTeethCount", "Recalculated Rotator Steps per Rotation: " << String(this->_rotatorStepsPerRotation));
        // Recalculate the steps per degree of the rotator
        this->_rotatorStepsPerDegree = ((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) / 360.0F;
        LOG_DEBUG("setMotorGearTeethCount", "Recalculated Rotator Steps per Degree: " << String(this->_rotatorStepsPerDegree));
    }
}

void CCAARotator::setRotatorGearTeethCount(int count)
{
    if (count <= 0) {
        LOG_ERROR("setRotatorGearTeethCount", "Invalid rotator gear teeth count: " << count);
        return;
    }
    
    this->_rotatorGearTeethCount = count;
    LOG_DEBUG("setRotatorGearTeethCount", "Rotator gear teeth count set to: " << count);

    if (this->_rotatorEnabled)
    {
        // Recalculate Gear Ratio
        this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
        LOG_DEBUG("setRotatorGearTeethCount", "Recalculated Gear Ratio: " << String(this->_gearRatio));
        // Recalculate the rotator steps per rotation based on the new gear ratio   
        this->_rotatorStepsPerRotation = roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio);
        LOG_DEBUG("setRotatorGearTeethCount", "Recalculated Rotator Steps per Rotation: " << String(this->_rotatorStepsPerRotation));
        // Recalculate the steps per degree of the rotator
        this->_rotatorStepsPerDegree = ((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) / 360.0F;
        LOG_DEBUG("setRotatorGearTeethCount", "Recalculated Rotator Steps per Degree: " << String(this->_rotatorStepsPerDegree));
    }
}

void CCAARotator::updateMotorTemperature()
{
    if ((this->_motorTemperaturePin >= 0) && this->_rotatorEnabled && this->motorTemperatureSensor) {
        this->motorTemperatureSensor->requestTemperatures();
        this->_motorTemperature = this->motorTemperatureSensor->getTempCByIndex(0);
        LOG_DEBUG("getMotorTemperature", "Current motor temperature: " << String(this->_motorTemperature) << " °C");
    } else {
        this->_motorTemperature = -127.0F; // Invalid temperature
        LOG_ERROR("getMotorTemperature", "Rotator is not enabled or temperature sensor is not initialized");
    }
}   

void CCAARotator::setRotatorHome(int reverse)
{
    if (this->_rotatorHoming)
    {
        LOG_ERROR("setRotatorHome", "Cannot set rotator home while homing is in progress");
        return;
    }
    if (!this->_rotatorEnabled) {
        LOG_ERROR("setRotatorHome", "Rotator is not enabled");
        return;
    }

    if (this->_msPin < 0) {
        LOG_ERROR("setRotatorHome", "Micro switch pin not set, cannot go to home position");
        return;
    }

    // Set the rotator home now flag
    this->_rotatorHomeNow = true;
    this->_rotatorHomingDirection = (reverse == 1) ? -1 : 1; // Set homing direction based on reverse flag
}

bool limitSwitchTriggered = false; // Global flag to indicate if limit switch is triggered

void rotatorLimitSwitchInterruptHandler()
{
    theRotator->stepper->emergencyStop( true ); // Stop the stepper motor immediately
    limitSwitchTriggered = true; // Set the limit switch triggered flag
    //LOG_DEBUG("rotatorLimitSwitchInterruptHandler", "Rotator limit switch triggered");
}

void CCAARotator::homeRotator()
{
    if (this->_rotatorHomeNow) {
        float fineHomingSpeed = this->_rotatorStepsPerRotation / 250.0F; // Set homing speed to 1/250th of a rotation per second
        long homingMaxSteps = this->_rotatorStepsPerRotation + (this->_rotatorStepsPerRotation / 100L); // Set max steps to 101% of a rotation
        long startPosition = this->stepper->getCurrentPositionInSteps();
        long stepsToHome = 0L;

        if (this->_rotatorHoming) {
            LOG_ERROR("homeRotator", "Rotator is already homing");
            return;
        }
        if (!this->_rotatorEnabled) {
            LOG_ERROR("homeRotator", "Rotator is not enabled");
            return; 
        }
        if (this->_msPin < 0) {
            LOG_ERROR("homeRotator", "Micro switch pin not set, cannot home rotator");
            return;
        }

        this->_rotatorHomeNow = false; // Reset home now flag
        this->_rotatorHoming = true; // Set homing flag to true
        
        pinMode(this->_msPin, INPUT_PULLUP);
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);

        // move towards the limit switch at regular speed if it is not currently triggered
        if (digitalRead(this->_msPin) == LOW) {
            limitSwitchTriggered = false; // Reset limit switch triggered flag
            // Move to homing switch. Always backwards.
            LOG_DEBUG("homeRotator", "Move towards limit switch");
            this->stepper->setTargetPositionRelativeInSteps(-1L * homingMaxSteps); // Move backwards to find the limit switch

            while (!limitSwitchTriggered) {
                if (this->stepper->motionComplete()) {
                    LOG_DEBUG("homeRotator", "Homing completed without limit switch being triggered");
                    break; // Exit loop if motion is complete
                }
                //delay(10); // Small delay to prevent busy-waiting
                vTaskDelay(10);
            } 
            detachInterrupt(this->_msPin);  
            //delay(25); // Small delay to ensure the limit switch state is stable

            if (!limitSwitchTriggered) {
                LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
                this->_rotatorHoming = false; // Reset homing flag
                this->_rotatorHomeNow = false; // Reset home now flag
                
                return;
            }
        }


        // Move off of the limit switch
        LOG_DEBUG("homeRotator", "Limit switch triggered, moving off the limit switch");
        LOG_DEBUG("homeRotator", "Limit switch state: " << (digitalRead(this->_msPin) == LOW ? "LOW" : "HIGH"));
        stepsToHome = this->stepper->getCurrentPositionInSteps() - startPosition; // Calculate steps to home
        LOG_DEBUG("homeRotator", "Steps to home: " << String(stepsToHome) << " steps");
        limitSwitchTriggered = false; // Reset limit switch triggered flag
        // Move off homing switch. 
        this->stepper->releaseEmergencyStop();
        LOG_DEBUG("homeRotator", "Stop released, now moving off the limit switch");
        LOG_DEBUG("homeRotator", "Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
        this->stepper->setSpeedInStepsPerSecond(fineHomingSpeed); // Set speed for moving off the limit switch
        this->stepper->setTargetPositionRelativeInSteps(homingMaxSteps);
        LOG_DEBUG("homeRotator", "Now moving off the limit switch");
        LOG_DEBUG("homeRotator", "Limit switch state: " << (digitalRead(this->_msPin) == LOW ? "LOW" : "HIGH"));
        while (!limitSwitchTriggered) {
            if (this->stepper->motionComplete()) {
                LOG_DEBUG("homeRotator", "Homing completed without limit switch being triggered");
                break; // Exit loop if motion is complete
            }
            //delay(10); // Small delay to prevent busy-waiting
            vTaskDelay(10);
        } 
        detachInterrupt(this->_msPin);  
        //delay(25); // Small delay to ensure the limit switch state is stable

        if (!limitSwitchTriggered) {
            LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
            this->_rotatorHoming = false; // Reset homing flag
            this->_rotatorHomeNow = false; // Reset home now flag
            return;
        }
        LOG_DEBUG("homeRotator", "Moved off limit switch in " << String(this->stepper->getCurrentPositionInSteps() - (startPosition - abs(stepsToHome))) << " steps");
        // Move back to the limit switch slowly for accurate homing
        LOG_DEBUG("homeRotator", "Moving back to the limit switch slowly for accurate homing");
        limitSwitchTriggered = false; // Reset limit switch triggered flag
        this->stepper->releaseEmergencyStop();
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
        this->stepper->setTargetPositionRelativeInSteps(-1L * (homingMaxSteps / 2L)); // Move backwards to find the limit switch again
        while (!limitSwitchTriggered) {
            if (this->stepper->motionComplete()) {
                LOG_DEBUG("homeRotator", "Homing completed without limit switch being triggered");
                break; // Exit loop if motion is complete
            }
            //delay(10); // Small delay to prevent busy-waiting
            vTaskDelay(10);
        }
        detachInterrupt(this->_msPin);

        if (!limitSwitchTriggered) {
            LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
            this->_rotatorHoming = false; // Reset homing flag
            this->_rotatorHomeNow = false; // Reset home now flag
            return;
        }

        this->stepper->setSpeedInStepsPerSecond(ROTATOR_SPEED_RATE[this->_rotatorSpeed] * this->_rotatorStepsPerRotation / 360.0); // Restore normal speed
        this->_rotatorHoming = false; // Reset homing flag
        this->_rotatorHomeNow = false; // Reset home now flag
        LOG_DEBUG("homeRotator", "**** Homing completed after moving: " << String(startPosition - this->stepper->getCurrentPositionInSteps()) << " steps.");
        LOG_DEBUG("homeRotator", "Homing completed, setting current position as home position");
        this->setRotatorPosition(0.0F); // Set current position as home position (0 degrees)
        this->stepper->releaseEmergencyStop();

    }
    else 
    {
        LOG_DEBUG("homeRotator", "Rotator home now flag is not set, skipping homing");
    }
    
}