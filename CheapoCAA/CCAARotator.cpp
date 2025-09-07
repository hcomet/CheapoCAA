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

// Error messages
const char rotatorNotReady[] = "Rotator is not ready.";
const char rotatorIsBusy[] = "Rotator is busy.";
const char invalidValue[] = "Invalid value: ";

void targetPositionReachedCallback(long steps)
{
    if (!theRotator->getRotatorHoming()) {
        long targetSteps = theRotator->stepper->getCurrentPositionInSteps();
        long maxSteps = theRotator->getRotatorStepsPerRotation();
        
        if (targetSteps < 0) {
            targetSteps += maxSteps;
            theRotator->stepper->setCurrentPositionInSteps(targetSteps);
            theRotator->stepper->setTargetPositionInSteps(targetSteps);
        } else if (targetSteps > maxSteps) {
            targetSteps -= maxSteps;
            theRotator->stepper->setCurrentPositionInSteps(targetSteps);
            theRotator->stepper->setTargetPositionInSteps(targetSteps);
        }
        theRotator->setRotatorNotMoving();
       //currentPosition = theRotator->getRotatorPosition();
    }
}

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
    this->_calculateAndSetMechanics();
    this->_rotatorHomeOffset = 0L;
    this->_rotatorHomeType = CCAA_DEFAULT_ROTATOR_HOME_TYPE;
    this->_rotatorHomeOnPowerUp = false;
    this->_rotatorHomingDirection = CCAA_DEFAULT_ROTATOR_HOMING_DIRECTION;
    this->_rotatorWrapPosition = CCAA_DEFAULT_ROTATOR_WRAP_POSITION;
    this->_rotatorWrapOffset = this->_stepsToDegrees(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]);
    this->_rotatorWrapAngle = CCAA_DEFAULT_ROTATOR_WRAP_ANGLE; // Set the wrap angle in degrees
    this->_rotatorPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_lastMoveToPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorSpeed = CCAA_DEFAULT_ROTATOR_SPEED;
    this->_rotatorAcceleration = CCAA_DEFAULT_ROTATOR_ACCELERATION;
    this->_rotatorReverseDirection = CCAA_DEFAULT_ROTATOR_REVERSE_DIRECTION;
    this->_rotatorLastDirection = 0; // Initialize last direction to unknown
    this->_rotatorMoving = false; // Initialize moving flag to false =
    this->_rotatorHoming = false; // Initialize homing flag to false
    this->_rotatorHomeNow = false; // Initialize home now flag to false
    this->_rotatorEnabled = false;

    this->driver->disable();
    this->stepper->disableDriver();

    // Set default temperature sensor pin
    this->_motorTemperatureAvailable = false;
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

    // recalculate mechanics
    this->_calculateAndSetMechanics();
    this->setRotatorSpeed(this->_rotatorSpeed);
    this->setRotatorAcceleration(this->_rotatorAcceleration);
    this->setRotatorWrapPosition(this->_rotatorWrapPosition);
    this->_calculateAndSetWrapZone();
    this->_rotatorWrapZoneEntry = 0;

    // Set the target reached callback
    this->stepper->registerTargetPositionReachedCallback(targetPositionReachedCallback);
    this->stepper->enableDriver();

    if (this->_rotatorHomeOnPowerUp)
    {
        LOG_DEBUG("setEnabled", "Rotator is set to home on power up.");
        this->_rotatorHomeNow = true; // Set home now flag to true
        this->homeRotator(); // Call homeRotator to ensure the rotator is homed on power up
    }
    else
    {
        LOG_DEBUG("setEnabled", "Rotator is not set to home on power up.");
        this->_rotatorHomeNow = false; // Set home now flag to false
        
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

        // Set the Wrap offset based on the selected wrap position
        this->_rotatorWrapOffset = this->_degreesToSteps(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]);
        // Set the current position and target position to the initial rotator position
        long setPositionInSteps = this->_calculateTargetPositionInSteps(this->_rotatorPosition);
        this->stepper->setCurrentPositionInSteps(setPositionInSteps);
        this->stepper->setTargetPositionInSteps(setPositionInSteps);
    }
    this->_lastMoveToPosition = this->_rotatorPosition; // Initialize last move to position
    
    LOG_DEBUG("setEnabled", "Rotator enabled with Stepper and TMC2209 configured");

    // Initialize the motor temperature sensor
    
    if (this->_motorTemperaturePin >= 0)
    {
        this->oneWire = new OneWire(this->_motorTemperaturePin);
        this->motorTemperatureSensor = new DallasTemperature(this->oneWire);
        this->motorTemperatureSensor->begin();
        this->motorTemperatureSensor->requestTemperatures();
        this->_motorTemperature = this->motorTemperatureSensor->getTempCByIndex(0);
        this->_motorTemperatureAvailable = true;
 
        LOG_DEBUG("setEnabled", "Motor temperature sensor initialized. Current temperature: " << String(this->_motorTemperature) << " °C");
    }
    
    return true;
}

void CCAARotator::setMoveToPosition(float position)
{
    if (this->isRotatorReady())
    {
        this->_performRotationTo( this->_calculateTargetPositionInSteps(position));
        
        this->_lastMoveToPosition = position; // Update last move to position
    }
    else
    {
        LOG_ERROR("setMoveToPosition", rotatorNotReady);
    }
}

void CCAARotator::_performRotationTo(long targetSteps)
{
    if (this->isRotatorReady())
    {
        if (targetSteps >= 0L && targetSteps <= this->_rotatorStepsPerRotation) 
        {
            long currentPosition = this->stepper->getCurrentPositionInSteps();
            long stepsToMove = targetSteps - currentPosition;
            long moveDirection = (targetSteps > currentPosition) ? 1L : -1L;

            if (stepsToMove == 0) {
                LOG_DEBUG("_performRotationTo", "Steps to move is zero. Return without moving.");
                return;
            }

            this->_rotatorMoving = true; // Set moving flag to true
            LOG_DEBUG("_performRotationTo", "Check for Wrap Zone target zone1: " << this->_rotatorWrapZone1 << " zone2: " << this->_rotatorWrapZone2);
            if ((targetSteps <= this->_rotatorWrapZone1) || (targetSteps >= this->_rotatorWrapZone2))
            {
                // target is inside the wrap zone
                if (this->_rotatorWrapZoneEntry == 0)
                {
                    this->_rotatorWrapZoneEntry = (targetSteps <= this->_rotatorWrapZone1) ? 1 : 2;
                    // Take shortest distance to wrap zone and set zone entry appropriately
                    if (abs(stepsToMove) > (this->_rotatorStepsPerRotation/2L)) {
                        stepsToMove = this->_rotatorStepsPerRotation - abs(stepsToMove);
                        moveDirection *= -1;
                        this->_rotatorWrapZoneEntry = (currentPosition <= (this->_rotatorStepsPerRotation/2L)) ? 1 : 2;
                    } else {
                        this->_rotatorWrapZoneEntry = (targetSteps <= this->_rotatorWrapZone1) ? 1 : 2;
                    }

                    LOG_DEBUG("setMoveToPosition", "Entering wrap zone for the first time. Wrap zone entry: " << this->_rotatorWrapZoneEntry);

                }
                else
                {
                    if (abs(stepsToMove) > this->_rotatorWrapZone1)
                    {
                        // target is in the other half of the wrap zone, recalculate the steps to move
                        if (moveDirection == 1)
                        {
                            // Moving from wrap zone 1 to wrap zone 2
                            LOG_DEBUG("setMoveToPosition", "Moving from wrap zone 1 to wrap zone 2");
                            stepsToMove = currentPosition + (this->_rotatorStepsPerRotation - targetSteps);
                        }
                        else
                        {
                            // Moving from wrap zone 2 to wrap zone 1
                            LOG_DEBUG("setMoveToPosition", "Moving from wrap zone 2 to wrap zone 1");
                            stepsToMove = (this->_rotatorStepsPerRotation - currentPosition) + targetSteps;
                        }
                        moveDirection *= -1;
                    }
                    
                }

            }
            else
            {
                // target is outside the wrap zone
                if (this->_rotatorWrapZoneEntry != 0)
                {
                    // Leaving a wrap zone but must exit through the same zone as entered
                    if ((currentPosition <= this->_rotatorWrapZone1) && (this->_rotatorWrapZoneEntry == 2))
                    {
                        // Must exit back through zone 2
                        stepsToMove = currentPosition + (this->_rotatorStepsPerRotation - targetSteps);
                        moveDirection = -1;
                    }
                    else if ((currentPosition >= this->_rotatorWrapZone2) && (this->_rotatorWrapZoneEntry == 1))
                    {
                        // Must exit back through zone 1
                        stepsToMove = (this->_rotatorStepsPerRotation - currentPosition) + targetSteps;
                        moveDirection = 1;
                    }
                    this->_rotatorWrapZoneEntry = 0;
                }

            }

            // If the direction has changed, apply backlash compensation
            if ((this->_backlash != 0) && (this->_rotatorLastDirection !=0) && (moveDirection != this->_rotatorLastDirection))
            {
                //int backlashSteps = (moveDirection * this->_backlash);
                LOG_DEBUG("setMoveToPosition", "Applying backlash: " << String(this->_backlash) << " steps.");
                //LOG_DEBUG("setMoveToPosition", "Current position before backlash: " << String(currentPosition) << " steps.");
                //LOG_DEBUG("setMoveToPosition", "New current position after backlash: " << String(currentPosition + backlashSteps) << " steps.");
                //this->stepper->setCurrentPositionInSteps(currentPosition + backlashSteps);
                //this->stepper->setTargetPositionInSteps(currentPosition + backlashSteps);
                stepsToMove += this->_backlash;
            }

            this->_rotatorLastDirection = moveDirection; // Update last direction
            
            //this->stepper->setTargetPositionInSteps(targetSteps);
            this->stepper->setTargetPositionRelativeInSteps(moveDirection * abs(stepsToMove));

            LOG_DEBUG("setMoveToPosition", "Current position: " << String(currentPosition) <<
                      "wrapOffset: " << String(this->_rotatorWrapOffset) << " steps, targetSteps: " << String(targetSteps) <<
                      " steps, stepsToMove: " << String(stepsToMove) << " steps), moving " << (moveDirection == 1 ? "forward" : "backward") );
        }
        else
        {
            LOG_ERROR("setMoveToPosition", "Target postion out of bounds: " << targetSteps);
        }
    }
    else
    {
        LOG_ERROR("setMoveToPosition", "Rotator is not ready. Cannot set move to position.");
    }
    
}

void CCAARotator::setRotatorPosition(float position)
{
    if (!this->isRotatorBusy())
    {
        if (this->_rotatorEnabled)
        {
        // Recalculate wrap offset to maintain wrap position
            LOG_DEBUG("setRotatorPosition", "Rotator Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current wrap Offset: " << String(this->_rotatorWrapOffset) << " steps");
            this->_rotatorWrapOffset = this->stepper->getCurrentPositionInSteps() - this->_degreesToSteps(position);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << String(position) << " degrees (Offset:" << String(this->_rotatorWrapOffset) << " steps)");
        }
        else
        {
            // Use current Home Offset to set the position in steps
            long targetSteps = this->_calculateTargetPositionInSteps(position);
            LOG_DEBUG("setRotatorPosition", "Rotator NOT Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current Wrap Offset: " << String(this->_rotatorWrapOffset) << " steps");
            this->stepper->setCurrentPositionInSteps(targetSteps);
            this->stepper->setTargetPositionInSteps(targetSteps);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << String(position) << " degrees (Target:" << String(targetSteps) << " steps)");
         
        }
    }
    else
    {
        LOG_ERROR("setRotatorPosition", rotatorIsBusy);
    }
    return;
}
bool CCAARotator::rotatorAbortMove()
{
    if (!this->_rotatorEnabled) {
        LOG_ERROR("rotatorAbortMove", "Rotator is not enabled");
        return false;
    }

    this->stepper->emergencyStop();
    this->_rotatorMoving = false;

    LOG_DEBUG("rotatorAbortMove", "Movement aborted");
    
    return true;
}
bool CCAARotator::getRotatorMoving()
{
    LOG_DEBUG("getRotatorMoving", "Rotator moving: " << ( this->_rotatorMoving ? "true" : "false"));
    
    return this->_rotatorMoving;
}

float CCAARotator::getRotatorPosition() { 
    if (this->_rotatorHoming)
    {
        LOG_ERROR("getRotatorPosition", "Cannot get position while homing is in progress");
        return this->_rotatorPosition; // Return current position even if homing is in progress
    }
    float currentPosition = this->_calculateCurrentPositionInDegrees(this->stepper->getCurrentPositionInSteps());
    this->_rotatorPosition = roundf(currentPosition*100.0)/100.0;
    if (this->_rotatorPosition == 360.0) {
        this->_rotatorPosition= 0.0;
    }
    LOG_DEBUG("getRotatorPosition", "Current rotator position: " << String(this->_rotatorPosition) << " degrees");
    return this->_rotatorPosition; 
}

void CCAARotator::setRotatorReverse(int reverse)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorReverse", rotatorIsBusy);
        return;
    }
    this->_rotatorReverseDirection = (reverse >= 1);
    if (this->_rotatorEnabled)
    {
        if (this->_rotatorReverseDirection) {
            this->driver->enableInverseMotorDirection();
        } else {
            this->driver->disableInverseMotorDirection();
        }
    }   
    LOG_DEBUG("setRotatorReverse", "Rotator direction set to: " << (this->_rotatorReverseDirection ? "Forward" : "Reverse"));
}

void CCAARotator::setRotatorSpeed(int speed)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorSpeed", rotatorIsBusy);
        return;
    }
    if (speed < ROTATOR_RATE_SLOW || speed > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorSpeed", invalidValue << speed);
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
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorAcceleration", rotatorIsBusy);
        return;
    }
    if (acceleration < ROTATOR_RATE_SLOW || acceleration > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorAcceleration", invalidValue << acceleration);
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
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setBacklash", rotatorIsBusy);
        return;
    }
    if (steps < 0) {
        LOG_ERROR("setBacklash", invalidValue << steps);
        return;
    }
    
    this->_backlash = steps;
    LOG_DEBUG("setBacklash", "Backlash set to: " << steps << " steps");
}

long CCAARotator::_calculateTargetPositionInSteps(float position)
{
    long targetSteps = this->_degreesToSteps(position) + this->_rotatorWrapOffset;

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
    float position = this->_stepsToDegrees(currentPositionInSteps - this->_rotatorWrapOffset);
    LOG_DEBUG("_calculateCurrentPositionInDegrees", "Current position in steps: " << String(currentPositionInSteps) 
                << ", Wrap offset: " << String(this->_rotatorWrapOffset) << ", Calculated position: " << String(position) << " degrees");
    // Ensure position is within bounds
    if (position < CCAA_ROTATOR_MIN_POSITION) {
        position += CCAA_ROTATOR_MAX_POSITION;
    } else if (position >= CCAA_ROTATOR_MAX_POSITION) {
        position -= CCAA_ROTATOR_MAX_POSITION;
    }
    
    return position;
}

void CCAARotator::setRotatorWrapPosition(CCAA_ROTATOR_WRAP_POSITION wrapPosition)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorWrapPosition", rotatorIsBusy);
        return;
    }
    if (wrapPosition < CCAA_ROTATOR_WRAP_0_DEGREES || wrapPosition > CCAA_ROTATOR_WRAP_270_DEGREES) {
        LOG_ERROR("setRotatorWrapPosition", invalidValue << wrapPosition);
        return;
    }   
    // Set the home offset in steps
    this->_rotatorWrapPosition = wrapPosition;
    this->_rotatorWrapOffset = this->_degreesToSteps(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]);

    if (this->_rotatorEnabled) {
        // Adjust the position for the wrap offset
        long currentPositionInSteps = this->_calculateTargetPositionInSteps(this->_rotatorPosition);
        this->stepper->setCurrentPositionInSteps(currentPositionInSteps);
        this->stepper->setTargetPositionInSteps(currentPositionInSteps);
        LOG_DEBUG("setRotatorWrapPosition", "Wrap offset set to: " << String(this->_rotatorWrapOffset) << " steps, current position adjusted to: " 
                    << String(this->stepper->getCurrentPositionInSteps()) << " steps");
    }
    LOG_DEBUG("setRotatorWrapPosition", "Wrap offset set to: " << String(this->_rotatorWrapOffset) << " steps");
}

void CCAARotator::setMotorGearTeethCount(int count)
{
    if (count <= 0) {
        LOG_ERROR("setMotorGearTeethCount", invalidValue << count);
        return;
    }

    if (this->isRotatorBusy()) {
        LOG_ERROR("setMotorGearTeethCount", rotatorIsBusy);
        return;
    }
    
    this->_motorGearTeethCount = count;
    LOG_DEBUG("setMotorGearTeethCount", "Motor gear teeth count set to: " << count);

    if (this->_rotatorEnabled)
    {
        this->_calculateAndSetMechanics();
        this->setRotatorWrapPosition(this->_rotatorWrapPosition);
        this->_calculateAndSetWrapZone();
        this->setRotatorSpeed(this->_rotatorSpeed);
        this->setRotatorAcceleration(this->_rotatorAcceleration);
    }
}

void CCAARotator::setRotatorGearTeethCount(int count)
{
    if (count <= 0) {
        LOG_ERROR("setRotatorGearTeethCount", invalidValue << count);
        return;
    }
    
    if (this->isRotatorBusy()) {
        LOG_ERROR("setRotatorGearTeethCount", rotatorIsBusy);
        return;
    }

    this->_rotatorGearTeethCount = count;
    LOG_DEBUG("setRotatorGearTeethCount", "Rotator gear teeth count set to: " << count);

    if (this->_rotatorEnabled)
    {
        this->_calculateAndSetMechanics();
        this->setRotatorWrapPosition(this->_rotatorWrapPosition);
        this->_calculateAndSetWrapZone();
        this->setRotatorSpeed(this->_rotatorSpeed);
        this->setRotatorAcceleration(this->_rotatorAcceleration);
    }
}


void CCAARotator::setMotorTemperaturePin(int pin) 
{ 
    if (this->_motorTemperatureAvailable)
    {
        this->_motorTemperatureAvailable = (this->_motorTemperaturePin == pin);
    }
    this->_motorTemperaturePin = pin; 
}

void CCAARotator::updateMotorTemperature()
{
    if (this->_motorTemperatureAvailable && this->_rotatorEnabled) {
        this->motorTemperatureSensor->requestTemperatures();
        vTaskDelay(750);
        this->_motorTemperature = this->motorTemperatureSensor->getTempCByIndex(0);
        LOG_DEBUG("getMotorTemperature", "Current motor temperature: " << String(this->_motorTemperature) << " °C");
    } else {
        this->_motorTemperature = -127.0F; // Invalid temperature
        LOG_WARNING("getMotorTemperature", "Rotator is not enabled or temperature sensor is not initialized");
    }
}   

void CCAARotator::setRotatorHome(int reverse)
{
    
    if (this->_msPin < 0) {
        LOG_ERROR("setRotatorHome", "Micro switch pin not set, cannot go to home position");
        return;
    }

    if (!this->isRotatorReady())
    {
        LOG_ERROR("setRotatorHome", rotatorNotReady);
        return;
    }

    // Set the rotator home now flag
    this->_rotatorHomeNow = true;
}

void CCAARotator::setRotatorHomeOffset(long offset)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorHomeOffset", rotatorIsBusy);
        return;
    }

    this->_rotatorHomeOffset = offset;
    LOG_DEBUG("setRotatorHomeOffset", "Rotator home offset set to: " << String(this->_rotatorHomeOffset) << " steps");
}

void CCAARotator::setRotatorHomeType(CCAA_ROTATOR_HOME_TYPE homeType)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorHomeType", rotatorIsBusy);
        return;
    }
    if (homeType < CCAA_ROTATOR_HOME_TO_ZERO || homeType > CCAA_ROTATOR_HOME_DETERMINE_OFFSET) {
        LOG_ERROR("setRotatorHomeType", invalidValue << homeType);
        return;
    }
    
    this->_rotatorHomeType = homeType;
    LOG_DEBUG("setRotatorHomeType", "Rotator home type set to: " << this->_rotatorHomeType);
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
        
        float speedInStepsPerSecond = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] / 360.0F) * (float)this->_rotatorStepsPerRotation ;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
        float homingSpeed = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] * (float)this->_rotatorStepsPerRotation / 360.0)/2.0;
        float homingAcceleration = homingSpeed/2.0;
        float fineHomingSpeed = homingSpeed/5.0; 
        float fineHomingAcceleration = fineHomingSpeed/2.0; 
        long homingMaxSteps = this->_rotatorStepsPerRotation + (this->_rotatorStepsPerRotation / 100L); // Set max steps to 101% of a rotation
        long startPosition = this->stepper->getCurrentPositionInSteps();
        long stepsToHome = 0L;
        long homingDirection = CCAA_ROTATOR_DIRECTION[this->_rotatorHomingDirection];
        const long reverseDirection = -1L;

        if (!this->isRotatorReady()) {
            LOG_ERROR("homeRotator", "Rotator not in ready state, cannot home rotator.");
            return;
        }

        if (this->_msPin < 0) {
            LOG_ERROR("homeRotator", "Micro switch pin not configured, cannot home rotator.");
            return;
        }

        this->_rotatorHomeNow = false; // Reset home now flag
        this->_rotatorHoming = true; // Set homing flag to true
        
        pinMode(this->_msPin, INPUT_PULLUP);
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
        LOG_DEBUG("homeRotator", "Start homing from position: " << startPosition << " steps.");
        this->stepper->setSpeedInStepsPerSecond(homingSpeed);
        this->stepper->setAccelerationInStepsPerSecondPerSecond(homingAcceleration);
        // move towards the limit switch at regular speed if it is not currently triggered
        if (digitalRead(this->_msPin) == HIGH) {
            limitSwitchTriggered = false; // Reset limit switch triggered flag
            // Move to homing switch based on homing direction
            LOG_DEBUG("homeRotator", "Move towards limit switch");
            this->stepper->setTargetPositionRelativeInSteps(homingDirection* homingMaxSteps); // Move backwards to find the limit switch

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
        limitSwitchTriggered = false; // Reset limit switch triggered flag
        // Move off homing switch. 
        this->stepper->releaseEmergencyStop();
        LOG_DEBUG("homeRotator", "Stop released, now moving off the limit switch");
        LOG_DEBUG("homeRotator", "Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
        stepsToHome = startPosition - this->stepper->getCurrentPositionInSteps();
        LOG_DEBUG("homeRotator", "Steps to home after P1: " << stepsToHome << " steps");
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
        this->stepper->setSpeedInStepsPerSecond(fineHomingSpeed); // Set speed for moving off the limit switch
        this->stepper->setAccelerationInStepsPerSecondPerSecond(fineHomingAcceleration);
        LOG_DEBUG("homeRotator", "Now moving off the limit switch");
        LOG_DEBUG("homeRotator", "Limit switch state: " << (digitalRead(this->_msPin) == LOW ? "LOW" : "HIGH"));
        this->stepper->setTargetPositionRelativeInSteps(reverseDirection * homingDirection* homingMaxSteps);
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
        LOG_DEBUG("homeRotator", "P2: Moved off limit switch to " << String(this->stepper->getCurrentPositionInSteps()) << " in " << 
                    String ( startPosition + stepsToHome - this->stepper->getCurrentPositionInSteps() ) << " steps");
        // Move back to the limit switch slowly for accurate homing
        LOG_DEBUG("homeRotator", "Moving back to the limit switch slowly for accurate homing");
        limitSwitchTriggered = false; // Reset limit switch triggered flag
        this->stepper->releaseEmergencyStop();
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
        this->stepper->setTargetPositionRelativeInSteps(homingDirection * homingMaxSteps); // Move back to find the limit switch again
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
        
        stepsToHome = this->stepper->getCurrentPositionInSteps() - startPosition; // Calculate steps to home
        LOG_DEBUG("homeRotator", "P3: New steps to home: " << String(stepsToHome) << " steps at position " << String(this->stepper->getCurrentPositionInSteps()));

        // Restore normal speed
        this->stepper->setSpeedInStepsPerSecond(speedInStepsPerSecond); 
        this->stepper->setAccelerationInStepsPerSecondPerSecond(accelerationInStepsPerSecond);
        this->stepper->releaseEmergencyStop();
        switch (this->_rotatorHomeType) {
            case CCAA_ROTATOR_HOME_TO_ZERO:
            {
                // Set home as Zero relative
                LOG_DEBUG("homeRotator", "Homing to zero position");
                this->_rotatorHomeOffset = 0L; // Reset home offset
                break;
            }
            case CCAA_ROTATOR_HOME_TO_OFFSET:
            {
                // Move to the home offset position
                LOG_DEBUG("homeRotator", "Home to offset set to: " << String(this->_rotatorHomeOffset) << " steps");
                break; 
            }
            case CCAA_ROTATOR_HOME_DETERMINE_OFFSET:
            {
                // Determine the homing offset based on the starting position
                LOG_DEBUG("homeRotator", "Homing to determine offset position");
                this->_rotatorHomeOffset = abs(startPosition - this->stepper->getCurrentPositionInSteps());
                LOG_DEBUG("homeRotator", "Home offset set to: " << String(this->_rotatorHomeOffset) << " steps");
                this->_rotatorHomeType = CCAA_ROTATOR_HOME_TO_OFFSET; // Set home type to offset after determining it
                break;
            }
        }

        if (this->_rotatorHomeOffset != 0L) {
            this->stepper->setTargetPositionRelativeInSteps(reverseDirection * homingDirection * this->_rotatorHomeOffset); // Move to home offset position
            while (!this->stepper->motionComplete()) {
                // Wait for the stepper to complete the motion
                //delay(10); // Small delay to prevent busy-waiting
                vTaskDelay(10);
            } 
        }

        this->_rotatorHoming = false; // Reset homing flag

        this->setRotatorPosition(0.0F); // Set the rotator position to 0 degrees
        this->setRotatorWrapPosition(this->_rotatorWrapPosition); 
        LOG_DEBUG("homeRotator", "**** Homing completed after moving: " << String(startPosition - this->stepper->getCurrentPositionInSteps()) << " steps.");
        LOG_DEBUG("homeRotator", "Homing completed, setting current position as home position");
        
        this->_rotatorHomeNow = false; // Reset home now flag
        theSetup->setConfigUpdated();

    }
    else 
    {
        LOG_DEBUG("homeRotator", "Rotator home now flag is not set, skipping homing");
    }
    
}

long CCAARotator::getRotatorRawStepsPosition()
{
  if (!this->isRotatorReady())
  {
    LOG_ERROR("getRotatorRawStepsPosition", "Rotator is not ready");
    return 0L;
  //} else {
    //long rawSteps = this->stepper->getCurrentPositionInSteps();

    //if (rawSteps < 0 ) {
    //    rawSteps += this->_rotatorStepsPerRotation;
    // } else if ( rawSteps > this->_rotatorStepsPerRotation) {
    //    rawSteps -= this->_rotatorStepsPerRotation;
    // }
    // return rawSteps;
  }
  return this->stepper->getCurrentPositionInSteps();
}

void CCAARotator::setRotatorRawStepsPosition(long steps)
{
  if (!this->isRotatorReady())
  {
    LOG_ERROR("setRotatorRawStepsPosition", rotatorNotReady);
    return;
  }
  // Move to the raw step position
  this->_performRotationTo(steps);
  this->_lastMoveToPosition = this->_calculateCurrentPositionInDegrees( steps );
}

void CCAARotator::_calculateAndSetWrapZone() 
{
    long wrapAngleInSteps = this->_degreesToSteps(this->_rotatorWrapAngle);
    this->_rotatorWrapZone1 = wrapAngleInSteps;
    this->_rotatorWrapZone2 = this->_rotatorStepsPerRotation - wrapAngleInSteps;
    LOG_DEBUG("_calculateAndSetWrapZone", "Wrap angle: " << String(this->_rotatorWrapAngle) << " degrees, Zone1: " << String(this->_rotatorWrapZone1) 
                << " steps, Zone2: " << String(this->_rotatorWrapZone2) << " steps");
}


void CCAARotator::setMicroSteps(int steps)
{ 
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setMicroSteps", rotatorIsBusy);
        return;
    }

    if ((steps == 16) || (steps == 8) || (steps == 4) || (steps == 2) || (steps == 1) 
        || (steps == 32) || (steps == 64) || (steps == 128)  || (steps == 256))
    { 
        int oldMicroSteps = this->_microSteps;

        this->_microSteps = steps;
        LOG_DEBUG("setMicroSteps", "Microsteps set to: " << steps);

        if (this->_rotatorEnabled)
        {
            long stepFactor = (long)(this->_microSteps/oldMicroSteps);
            
            this->_calculateAndSetMechanics();
            this->setRotatorWrapPosition(this->_rotatorWrapPosition);
            this->_calculateAndSetWrapZone();
            this->setRotatorSpeed(this->_rotatorSpeed);
            this->setRotatorAcceleration(this->_rotatorAcceleration);
        }
    } else {
        LOG_ERROR("setMicroSteps", invalidValue << steps);
    }
}

void CCAARotator::_calculateAndSetMechanics()
{
    // Gear Ratio
    this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
    LOG_DEBUG("_calculateAndSetMechanics", "Gear Ratio: " << String(this->_gearRatio));
    // Recalculate the rotator steps per rotation based on the new gear ratio   
    this->_rotatorStepsPerRotation = roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio);
    LOG_DEBUG("_calculateAndSetMechanics", "Rotator Steps per Rotation: " << String(this->_rotatorStepsPerRotation));
    // Recalculate the steps per degree of the rotator
    this->_rotatorStepsPerDegree = ((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) / 360.0F;
    LOG_DEBUG("_calculateAndSetMechanics", "Rotator Steps per Degree: " << String(this->_rotatorStepsPerDegree));
}

void CCAARotator::setDriverRunCurrent(int current)
{
    if (current < 0 || current > 100)
    {
        LOG_ERROR("setDriverRunCurrent", invalidValue << current);
        return;
    }
    theRotator->driver->setRunCurrent(current);
    LOG_DEBUG("setDriverRunCurrent", "Driver run current set to: " << current << "%");
}


void CCAARotator::setDriverHoldCurrent(int current)
{
    if (current < 0 || current > 100)
    {
        LOG_ERROR("setDriverHoldCurrent", invalidValue << current);
        return;
    }
    theRotator->driver->setHoldCurrent(current);
    LOG_DEBUG("setDriverHoldCurrent", "Driver hold current set to: " << current << "%");
}