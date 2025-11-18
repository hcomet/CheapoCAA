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

// Globals used in interrupt handler and callback
long targetBacklashOffsetSteps = 0L;
bool limitSwitchTriggered = false; // Global flag to indicate if limit switch is triggered

void rotatorLimitSwitchInterruptHandler()
{
    theRotator->stepper->emergencyStop( true ); // Stop the stepper motor immediately
    limitSwitchTriggered = true; // Set the limit switch triggered flag
}

void targetPositionReachedCallback(long steps)
{
    if (!theRotator->getRotatorHoming()) {
        long targetSteps = steps; 
        long maxSteps = theRotator->getRotatorStepsPerRotation();

        if (targetBacklashOffsetSteps != 0L) {
            targetSteps -= targetBacklashOffsetSteps;
            targetBacklashOffsetSteps = 0L;
        }

        if (targetSteps < 0) {
            targetSteps += maxSteps;
        } else if (targetSteps > maxSteps) {
            targetSteps -= maxSteps;
        }

        theRotator->stepper->setCurrentPositionInSteps(targetSteps);
        theRotator->stepper->setTargetPositionInSteps(targetSteps);
        theRotator->setRotatorNotMoving();
    }
}

CCAARotator::CCAARotator(void)
{
    // Initialize all rotator motor and driver as disabled
    LOG_DEBUG("CCAARotator::CAARotator", "Setup and configure rotator");
    
    this->stepper = new ESP_FlexyStepper();
    this->stepper->startAsService(0); // Start the stepper service on core 0
    this->driver = new TMC2209();
    this->_DriverHoldCurrent = CCAA_DEFAULT_DRIVER_HOLD_CURRENT;
    this->_DriverRunCurrent = CCAA_DEFAULT_DRIVER_RUN_CURRENT;
    this->_dirPin = CCAA_DEFAULT_DRIVER_DIR_PIN;
    this->_stepPin = CCAA_DEFAULT_DRIVER_STEP_PIN;
    this->_enPin = CCAA_DEFAULT_DRIVER_EN_PIN;
    this->_msPin = CCAA_DEFAULT_MICRO_SWITCH_PIN; 
    this->_rotatorMode = CCAA_DEFAULT_ROTATOR_MODE;
    this->_backlash = CCAA_DEFAULT_ROTATOR_BACKLASH;
    this->_rotatorStepAdjustment = 0L;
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
    this->_rotatorAbsolutePositionOffset = 0L;
    this->_rotatorActiveDegrees = CCAA_DEFAULT_ROTATOR_ACTIVE_DEGREES; // Set the active degrees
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
    this->driver->clearReset();
    this->driver->clearDriveError();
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
    this->driver->enableStealthChop();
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
    this->_rotatorWrapZoneExit = 0;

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
    this->_calculateActiveZone();

    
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
    auto adjustStepRange = [this](long a) -> long {
        if (a <= 0L) {return a + this->_rotatorStepsPerRotation;}
        if (a >= this->_rotatorStepsPerRotation) {return a - this->_rotatorStepsPerRotation;}
        return a; 
    };

    if (this->isRotatorReady())
    {
        if (((targetSteps >= 0L) && (targetSteps <= this->_rotatorStepsPerRotation) && 
            (this->_testPositionInZone(targetSteps, this->_rotatorActiveZoneStart, this->_degreesToSteps(this->_rotatorActiveDegrees)))) ||
            (this->_rotatorMode == CCAA_ROTATOR_MODE_CONFIGURATION)) // Check target position is valid or in configure mode
        {
            long currentPosition = this->stepper->getCurrentPositionInSteps();
            long stepsToMove = abs(targetSteps - currentPosition);
            long moveDirection = (targetSteps > currentPosition) ? 1L : -1L;
            bool wrapZoneMove = false;

            if (stepsToMove == 0) {
                LOG_DEBUG("_performRotationTo", "Steps to move is zero. Return without moving.");
                return;
            }
            
            this->_rotatorMoving = true; // Set moving flag to true

            if ((stepsToMove > (this->_rotatorStepsPerRotation / 2L)) && (this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING)) {
                // If the distance to move is more than half a rotation, take the shorter path. Check for wrap issues later.
                LOG_DEBUG("_performRotationTo", "Take shortest path. Adjusting steps to move.");
                stepsToMove = (this->_rotatorStepsPerRotation - stepsToMove);
                moveDirection *= -1;
            }

            if ((this->_rotatorActiveDegrees > 360.0F) && (this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING)) {
                // Active zone is full rotation plus buffer need to handle wrap zones 
                // For active zone > 360, wrap zone goes from active end to start

                LOG_DEBUG("_performRotationTo", "Possible wrap zone move. ActiveStart: " << this->_rotatorActiveZoneStart
                            << ", activeEnd: " << this->_rotatorActiveZoneEnd << ", targetSteps: " << targetSteps << ", currentPosition: " << currentPosition <<
                            ", stepsToMove: " << stepsToMove << ", moveDirection: " << moveDirection << ", wrapZoneExit: " << this->_rotatorWrapZoneExit);
                if ((targetSteps >= this->_rotatorActiveZoneEnd) && (targetSteps <= this->_rotatorActiveZoneStart))
                {
                    // target is inside the wrap zone
                    if (this->_rotatorWrapZoneExit == 0)
                    {
                        // First time entering the wrap zone, set the exit direction
                        this->_rotatorWrapZoneExit = -1 * moveDirection;

                        LOG_DEBUG("_performRotationTo", "Entering wrap zone for the first time. Wrap zone exit: " << this->_rotatorWrapZoneExit);

                    } 

                    wrapZoneMove = true;
                
                } else if (this->_rotatorWrapZoneExit != 0)
                {
                    // Moving from inside the wrap zone to outside the wrap zone
                    LOG_DEBUG("_performRotationTo", "Exiting wrap zone. Wrap zone exit: " << this->_rotatorWrapZoneExit);
                    if (this->_rotatorWrapZoneExit != moveDirection) {
                        if (stepsToMove > this->_rotatorStepsPerRotation) {
                            stepsToMove -= this->_rotatorStepsPerRotation;
                        } else {
                            stepsToMove = this->_rotatorStepsPerRotation - abs(stepsToMove);
                        }
                        moveDirection *= -1;
                        LOG_DEBUG("_performRotationTo", "Exiting wrap zone, needed to be reversed, move direction now: " << moveDirection);
                    }
                    
                    this->_rotatorWrapZoneExit = 0;
                    wrapZoneMove = true;
                }

            }

            // Check to see if path crosses the wrap position and not a wrap zone move
            if ((!wrapZoneMove) && (this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING)) {
                if (this->_rotatorActiveZoneStart <= this->_rotatorActiveZoneEnd) {
                    if (((moveDirection == 1)) && (currentPosition <= this->_rotatorActiveZoneStart) && (targetSteps >= this->_rotatorActiveZoneEnd)) {
                        LOG_DEBUG("_performRotationTo", "Crossing wrap position (case 1). Adjusting steps to move.");
                        stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                        moveDirection = -1;
                    } else if (((moveDirection == -1)) && (currentPosition >= this->_rotatorActiveZoneEnd) && (targetSteps <= this->_rotatorActiveZoneStart)) {
                        LOG_DEBUG("_performRotationTo", "Crossing wrap position (case 2). Adjusting steps to move.");
                        stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                        moveDirection = 1;
                    }
                } else {
                    if (((moveDirection == 1)) && (currentPosition <= this->_rotatorActiveZoneEnd) && (targetSteps >= this->_rotatorActiveZoneStart)) {
                        LOG_DEBUG("_performRotationTo", "Crossing wrap position (case 3). Adjusting steps to move.");
                        stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                        moveDirection = -1;
                    } else if (((moveDirection == -1)) && (currentPosition >= this->_rotatorActiveZoneStart) && (targetSteps <= this->_rotatorActiveZoneEnd)) {
                        LOG_DEBUG("_performRotationTo", "Crossing wrap position (case 2). Adjusting steps to move.");
                        stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                        moveDirection = 1;
                    }
                }
            }
            

            // If the direction has changed, apply backlash compensation
            if ((this->_backlash != 0) && (this->_rotatorLastDirection !=0) && (moveDirection != this->_rotatorLastDirection))
            {
                LOG_DEBUG("_performRotationTo", "Applying backlash: " << String(this->_backlash) << " steps.");
                stepsToMove += this->_backlash;
                targetBacklashOffsetSteps = moveDirection * this->_backlash;
            }

            this->_rotatorLastDirection = moveDirection; // Update last direction
                
            this->stepper->setTargetPositionRelativeInSteps(moveDirection * abs(stepsToMove));

            LOG_DEBUG("_performRotationTo", "Current position: " << String(currentPosition) <<
                      "wrapOffset: " << String(this->_rotatorWrapOffset) << " steps, targetSteps: " << String(targetSteps) <<
                      " steps, stepsToMove: " << String(stepsToMove) << " steps), moving " << (moveDirection == 1 ? "forward" : "backward") );
        }
        else
        {
            LOG_ERROR("_performRotationTo", "Target postion out of bounds: " << targetSteps);
        }
    }
    else
    {
        LOG_ERROR("_performRotationTo", "Rotator is not ready. Cannot set move to position.");
    }
    
}

void CCAARotator::setRotatorPosition(float position)
{
    if (!this->isRotatorBusy())
    {
        if (this->_rotatorEnabled)
        {
        // Calculate the offset from the absolute angle to position
            LOG_DEBUG("setRotatorPosition", "Rotator Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current absolute Offset: " << String(this->_rotatorAbsolutePositionOffset) << " steps");
            this->_rotatorAbsolutePositionOffset = this->stepper->getCurrentPositionInSteps() - this->_degreesToSteps(position);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << String(position) << " degrees (Offset:" << String(this->_rotatorWrapOffset) << " steps)");
        }
        else
        {
            // Use current Home Offset to set the position in steps
            long targetSteps = this->_calculateTargetPositionInSteps(position);
            LOG_DEBUG("setRotatorPosition", "Rotator NOT Enabled: Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current absolute Offset: " << String(this->_rotatorAbsolutePositionOffset) << " steps");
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
    bool previousDirection = this->_rotatorReverseDirection;

    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorReverse", rotatorIsBusy);
        return;
    }
    this->_rotatorReverseDirection = (reverse >= 1);
    if ((previousDirection != this->_rotatorReverseDirection) && this->_rotatorEnabled)
    {
        if (this->_rotatorReverseDirection) {
            this->driver->enableInverseMotorDirection();
        } else {
            this->driver->disableInverseMotorDirection();
        }

        // flip the homing direction
        this->_rotatorHomingDirection *= -1;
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
    long targetSteps = this->_degreesToSteps(position) + this->_rotatorAbsolutePositionOffset;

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
    float position = this->_stepsToDegrees(currentPositionInSteps - this->_rotatorAbsolutePositionOffset);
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
    CCAA_ROTATOR_WRAP_POSITION previousWrapPosition = this->_rotatorWrapPosition;

    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorWrapPosition", rotatorIsBusy);
        return;
    }
    if (wrapPosition < CCAA_ROTATOR_WRAP_0_DEGREES || wrapPosition > CCAA_ROTATOR_WRAP_270_DEGREES) {
        LOG_ERROR("setRotatorWrapPosition", invalidValue << wrapPosition);
        return;
    }   

    if ((wrapPosition == CCAA_ROTATOR_WRAP_0_DEGREES) && (this->_rotatorActiveDegrees < 360.0F)) {
        LOG_ERROR("setRotatorWrapPosition", "Wrap position cannot be set to 0 degrees when active degrees is less than 360 degrees.");
        return;
    }

    // Set the home offset in steps
    this->_rotatorWrapPosition = wrapPosition;
    this->_rotatorWrapOffset = this->_degreesToSteps(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]);

    if (!this->_calculateActiveZone()) {
        LOG_ERROR("setRotatorWrapPosition", "New wrap position cannot be set to: " << wrapPosition << " because active zone calculation failed");
        this->_rotatorWrapPosition = previousWrapPosition;
        this->_rotatorWrapOffset = this->_degreesToSteps(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]);
        this->_calculateActiveZone();
        return;
    }

    LOG_DEBUG("setRotatorWrapPosition", "Wrap offset set to: " << String(this->_rotatorWrapOffset) << " steps");
}

void CCAARotator::setMotorStepsPerRotation(int steps)
{
    if (steps <= 0) {
        LOG_ERROR("setMotorStepsPerRotation", invalidValue << steps);
        return;
    }

    if (this->isRotatorBusy()) {
        LOG_ERROR("setMotorStepsPerRotation", rotatorIsBusy);
        return;
    }
    
    this->_motorStepsPerRotation = steps;
    LOG_DEBUG("setMotorStepsPerRotation", "Motor steps per rotation set to: " << steps);

    if (this->_rotatorEnabled)
    {
        this->_calculateAndSetMechanics();
        this->setRotatorWrapPosition(this->_rotatorWrapPosition);
        this->setRotatorSpeed(this->_rotatorSpeed);
        this->setRotatorAcceleration(this->_rotatorAcceleration);
    }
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
        LOG_DEBUG("getMotorTemperature", "Rotator is not enabled or temperature sensor is not initialized");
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

void CCAARotator::homeRotator()
{
    if (this->_rotatorHomeNow) {
        auto homeToTarget = [this](long steps, bool force = false) -> bool {
            
                limitSwitchTriggered = false; // Reset limit switch triggered flag
                if (!force) {
                    attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
                }
                this->stepper->releaseEmergencyStop();
                // Move to homing switch 
                LOG_DEBUG("homeRotator", "homeToTarget: " << steps << " steps with force = " << (force ? "true" : "false"));
                this->stepper->setTargetPositionRelativeInSteps(steps); 

                while (!limitSwitchTriggered) {
                    if (this->stepper->motionComplete()) {
                        LOG_DEBUG("homeRotator", "homeToTarget: Move completed " << (force ? "with force" : "without interrupt") );
                        break; // Exit loop if motion is complete
                    }
                    vTaskDelay(10);
                } 
                if (!force) {
                    detachInterrupt(this->_msPin);  
                }

                return limitSwitchTriggered || force;
            };
        float speedInStepsPerSecond = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] / 360.0F) * (float)this->_rotatorStepsPerRotation ;
        float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
        float homingSpeed = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] * (float)this->_rotatorStepsPerRotation / 360.0)/2.0;
        float homingAcceleration = homingSpeed/2.0;
        float fineHomingSpeed = homingSpeed/5.0; 
        float fineHomingAcceleration = fineHomingSpeed/2.0; 
        long homingMaxSteps = this->_rotatorStepsPerRotation + (this->_rotatorStepsPerRotation / 100L); // Set max steps to 101% of a rotation
        long startPosition = this->stepper->getCurrentPositionInSteps();
        long stepsToHome = 0L;
        long sumStepsToHome = 0L;
        long homingDirection = this->_rotatorHomingDirection;
        const long reverseDirection = -1L;
        const long zeroOffset = CCAA_DEFAULT_HOMING_ZERO_OFFSET; // Offset to move away from the switch when homing to zero
        int homingRepeats = 0;
        const int maxHomingRepeats = CCAA_DEFAULT_ROTATOR_HOMING_REPEATS;
        long homingRepeatResults[maxHomingRepeats];
        auto calculateStepsToHome = [&homingRepeatResults,&maxHomingRepeats]() -> long {
                double sum =0.0;
                double mean =0.0;
                double stddev =0.0;
                double zScore =0.0;
                for (int i=0; i<maxHomingRepeats; i++) {
                    sum += homingRepeatResults[i];
                }
                mean = sum / (double)maxHomingRepeats;
                LOG_DEBUG("homeRotator", "calculateStepsToHome: Mean steps to home: " << mean);
                sum =0.0;
                for (int i=0; i<maxHomingRepeats; i++) {
                    sum += ((double)homingRepeatResults[i] - mean) * ((double)homingRepeatResults[i] - mean);
                }
                stddev = sqrt(sum / (double)(maxHomingRepeats -1));
                LOG_DEBUG("homeRotator", "calculateStepsToHome: Standard deviation of steps to home: " << stddev);
                
                // Remove outliers using z-score method
                sum =0.0;   

                int count =0;
                for (int i=0; i<maxHomingRepeats; i++) {
                    if (stddev == 0.0) {
                        zScore = 0.0;
                    } else {
                        zScore = fabs((homingRepeatResults[i] - mean) / stddev);
                    }
                    if (zScore <= 1.0) { // Consider as non-outlier if z-score is less than or equal to 1
                        sum += homingRepeatResults[i];
                        count++;
                    } else {
                        LOG_DEBUG("calculateStepsToHome", "Excluding outlier: " << (i+1) << " = " << homingRepeatResults[i] << " steps (z-score: " << zScore << ")");
                    }
                }   
                if (count == 0) {
                    return (long)round(mean); // If all were outliers, return the mean
                }
                return (long)round(sum / (double)count); // Return mean of non-outliers 
            };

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
        LOG_DEBUG("homeRotator", "Start homing from position: " << startPosition << " steps.");
        this->stepper->setSpeedInStepsPerSecond(homingSpeed);
        this->stepper->setAccelerationInStepsPerSecondPerSecond(homingAcceleration);
        // move towards the limit switch at regular speed if it is not currently triggered
        if (digitalRead(this->_msPin) == HIGH) {
            // Move to homing switch based on homing direction
            LOG_DEBUG("homeRotator", "Move towards limit switch");
            // Move backwards to find the limit switch
            if (!homeToTarget(homingDirection* homingMaxSteps, false)) {
                LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
                this->_rotatorHoming = false; // Reset homing flag
                this->_rotatorHomeNow = false; // Reset home now flag
                return;
            }

            stepsToHome = startPosition - this->stepper->getCurrentPositionInSteps();
            LOG_DEBUG("homeRotator", "Steps to home after P1: " << stepsToHome << " steps");
        }

        // Set up for fine homing
        this->stepper->setSpeedInStepsPerSecond(fineHomingSpeed); 
        this->stepper->setAccelerationInStepsPerSecondPerSecond(fineHomingAcceleration);

        while (homingRepeats < maxHomingRepeats) {
            // Move off of the limit switch
            LOG_DEBUG("homeRotator", "Limit switch triggered, moving off the limit switch");
            LOG_DEBUG("homeRotator", "Limit switch state: " << (digitalRead(this->_msPin) == LOW ? "LOW" : "HIGH"));
            LOG_DEBUG("homeRotator", "Current position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
            
            // Move off the switch if still triggered
            if (digitalRead(this->_msPin) == LOW) {
                if (!homeToTarget(reverseDirection * homingDirection* homingMaxSteps, false)) {
                    LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
                    this->_rotatorHoming = false; // Reset homing flag
                    this->_rotatorHomeNow = false; // Reset home now flag
                    return;
                }
            }

            LOG_DEBUG("homeRotator", "P2: Moved off limit switch to " << String(this->stepper->getCurrentPositionInSteps()) << " in " << 
                        String ( startPosition + stepsToHome - this->stepper->getCurrentPositionInSteps() ) << " steps");

            // Move an additional 50 steps off the switch to ensure it is fully released
            homeToTarget(reverseDirection * homingDirection * zeroOffset, true);

            // Move back to the limit switch slowly
            if (!homeToTarget(homingDirection * homingMaxSteps, false)) {
                LOG_ERROR("homeRotator", "Limit switch was not triggered during homing");
                this->_rotatorHoming = false; // Reset homing flag
                this->_rotatorHomeNow = false; // Reset home now flag
                return;
            }

            homingRepeatResults[homingRepeats] = this->stepper->getCurrentPositionInSteps() - startPosition; // Calculate steps to home
            homingRepeats++;
            LOG_DEBUG("homeRotator", "P3: Loop: " << homingRepeats << " New steps to home: " << homingRepeatResults[homingRepeats-1] << " steps at position " << String(this->stepper->getCurrentPositionInSteps()));
        }

        // Calculate the average steps to home excluding outliers
        stepsToHome = calculateStepsToHome();

        // Now move to homing zeroOffset while adjusting for current position versus stepsToHome
        homeToTarget(homingDirection * (stepsToHome - homingRepeatResults[homingRepeats-1]) + (reverseDirection * homingDirection * zeroOffset), true);
        LOG_DEBUG("homeRotator", "P4: Moved to final home position at " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
        stepsToHome = abs(stepsToHome) - zeroOffset;
        
        // Restore normal speed/acceleration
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
                LOG_DEBUG("homeRotator", "Homing to offset: " << String(this->_rotatorHomeOffset) << " steps");
                break; 
            }
            case CCAA_ROTATOR_HOME_DETERMINE_OFFSET:
            {
                // Determine the homing offset based on the starting position
                LOG_DEBUG("homeRotator", "Homing to determine offset position");
                this->_rotatorHomeOffset = abs(stepsToHome);
                
                // If we approached the switch in the same direction as the last move, add backlash compensation (weird but correct)
                if (this->_rotatorLastDirection == homingDirection) {
                    this->_rotatorHomeOffset = this->_rotatorHomeOffset + this->_backlash;
                }   
                LOG_DEBUG("homeRotator", "Home offset set to: " << String(this->_rotatorHomeOffset) << " steps");
                this->_rotatorHomeType = CCAA_ROTATOR_HOME_TO_OFFSET; // Set home type to offset after determining it
                break;
            }
        }

        if (this->_rotatorHomeOffset != 0L) {
            homeToTarget(reverseDirection * homingDirection * this->_rotatorHomeOffset, true); // Move to home offset position
            LOG_DEBUG("homeRotator", "Moved to home offset position: " << String(this->stepper->getCurrentPositionInSteps()) << " steps");
        }
        this->_rotatorLastDirection = reverseDirection * homingDirection; // Update last direction

        this->_rotatorHoming = false; // Reset homing flag

        this->stepper->setCurrentPositionInSteps(0L); // Set current position to 0 steps
        this->stepper->setTargetPositionInSteps(0L); // Set target position to 0 steps
        this->_rotatorPosition = 0.0F; // Set current position to 0 degrees
        this->_rotatorAbsolutePositionOffset = 0.0F; // Reset absolute position offset

        this->setRotatorWrapPosition(this->_rotatorWrapPosition); 
        LOG_DEBUG("homeRotator", "**** Homing completed after moving: " << String(startPosition - this->stepper->getCurrentPositionInSteps()) << " steps.");
        LOG_DEBUG("homeRotator", "Homing completed, setting current position as home position");
        
        // Save the configuration after homing
        theSetup->setConfigUpdated();

    }
    else 
    {
        LOG_DEBUG("homeRotator", "Rotator home now flag is not set, skipping homing");
    }
    
}

float CCAARotator::getRotatorAbsolutePosition()
{
    if (!this->isRotatorReady()) {
        LOG_ERROR("getRotatorAbsolutePosition", rotatorIsBusy);
        return 0.0F;
    } else {
        float absolutePosition = this->_stepsToDegrees(this->stepper->getCurrentPositionInSteps());
        if (absolutePosition < 0.0F) {
            absolutePosition += 360.0F;
        } else if (absolutePosition >= 360.0F) {
            absolutePosition -= 360.0F;
        }
        LOG_DEBUG("getRotatorAbsolutePosition", "Current absolute position: " << String(absolutePosition) << " degrees");
        return roundf(absolutePosition*100.0)/100.0;
    }
}

void CCAARotator::setRotatorAbsolutePosition(float position)
{
    if (!this->isRotatorReady())
    {
        LOG_ERROR("setRotatorAbsolutePosition", rotatorNotReady);
        return;
    }
    if (position < 0.0F || position > 360.0F) {
        LOG_ERROR("setRotatorAbsolutePosition", invalidValue << position);
        return;
    }

    // If rotator in configuration then reset absolute to position provided
    // else if in operating mode then move to the absolute position provided
    if (this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING) {
        // Move to the absolute position
        long targetSteps = this->_degreesToSteps(position);
        LOG_DEBUG("setRotatorAbsolutePosition", "Move to absolute position: " << String(position) << " degrees (" << String(targetSteps) << " steps)");
        this->_performRotationTo(targetSteps);
        this->_lastMoveToPosition = this->_calculateCurrentPositionInDegrees( targetSteps );
    } else {
        // Set the absolute position offset
        long positionInSteps = this->_degreesToSteps(position);
        theRotator->stepper->setCurrentPositionInSteps(positionInSteps);
        theRotator->stepper->setTargetPositionInSteps(positionInSteps);
        LOG_DEBUG("setRotatorAbsolutePosition", "Absolute position set to: " << String(position) << " degrees (" << String(positionInSteps) << " steps)");
    }
}

long CCAARotator::getRotatorRawStepsPosition()
{
    long rawSteps = 0L;
    if (!this->isRotatorReady())
    {
        LOG_ERROR("getRotatorRawStepsPosition", "Rotator is not ready");
    } else {
        rawSteps = this->stepper->getCurrentPositionInSteps();

        if (rawSteps < 0 ) {
        rawSteps += this->_rotatorStepsPerRotation;
        } else if ( rawSteps > this->_rotatorStepsPerRotation) {
        rawSteps -= this->_rotatorStepsPerRotation;
        }
    }
    return rawSteps;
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

bool CCAARotator::_calculateActiveZone()
{
    long wrapAngleInSteps = this->_degreesToSteps((this->_rotatorActiveDegrees)/2.0F);
    long ActiveMidPointInSteps = this->_degreesToSteps(CCAA_ROTATOR_WRAP_POSITION_DEGREES[this->_rotatorWrapPosition]) + (this->_rotatorStepsPerRotation/2L);
    long activeStartSteps = ActiveMidPointInSteps - wrapAngleInSteps;
    long activeEndSteps = ActiveMidPointInSteps + wrapAngleInSteps;
    long currentPosition = this->stepper->getCurrentPositionInSteps();

    if (activeStartSteps < 0) {
        activeStartSteps += this->_rotatorStepsPerRotation;
    } else if (activeStartSteps > this->_rotatorStepsPerRotation) {
        activeStartSteps -= this->_rotatorStepsPerRotation;
    }
    if (activeEndSteps < 0) {
        activeEndSteps += this->_rotatorStepsPerRotation;
    } else if (activeEndSteps > this->_rotatorStepsPerRotation) {
        activeEndSteps -= this->_rotatorStepsPerRotation;
    }

    if ((wrapAngleInSteps* 2L) > this->_rotatorStepsPerRotation) {
        long temp = activeStartSteps;
        activeStartSteps = activeEndSteps;  
        activeEndSteps = temp;
    }

    if (!this->_testPositionInZone(currentPosition, activeStartSteps, this->_degreesToSteps(this->_rotatorActiveDegrees))) {
        LOG_ERROR("_calculateActiveZone", "Current position: " << String(currentPosition) << " steps is outside the active zone: " 
                    << String(activeStartSteps) << " to " << String(activeEndSteps) << " steps");
        return false;
    }
    LOG_DEBUG("_calculateActiveZone", "Active zone calculated: " << String(activeStartSteps) << " to " << String(activeEndSteps) << " steps");
    this->_rotatorActiveZoneStart = activeStartSteps;
    this->_rotatorActiveZoneEnd = activeEndSteps;

    return true;
}

bool CCAARotator::_testPositionInZone(long position, long zoneStart, long zoneSize)
{
    if ((zoneSize >= this->_rotatorStepsPerRotation) || (this->_rotatorMode == CCAA_ROTATOR_MODE_CONFIGURATION)) {
        return true; // Entire rotation is active
    } else {
        long zoneEnd = zoneStart + zoneSize;
        if (zoneEnd > this->_rotatorStepsPerRotation) {
            zoneEnd -= this->_rotatorStepsPerRotation;
        }
        if ((position < zoneStart) && (position > zoneEnd)) {
            return false; // Position is outside the zone
        }
    }
    return true; // Position is within the zone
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
            this->setRotatorSpeed(this->_rotatorSpeed);
            this->setRotatorAcceleration(this->_rotatorAcceleration);
        }
    } else {
        LOG_ERROR("setMicroSteps", invalidValue << steps);
    }
}

void CCAARotator::setRotatorStepAdjustment(long steps)
{
    if (this->isRotatorBusy())
    {
        LOG_ERROR("setRotatorStepAdjustment", rotatorIsBusy);
        return;
    }

    this->_rotatorStepAdjustment = steps;
    LOG_DEBUG("setRotatorStepAdjustment", "Rotator step adjustment set to: " << steps);

    if (this->_rotatorEnabled)
    {
        this->_calculateAndSetMechanics();
        this->setRotatorWrapPosition(this->_rotatorWrapPosition);
        this->setRotatorSpeed(this->_rotatorSpeed);
        this->setRotatorAcceleration(this->_rotatorAcceleration);
    }
}

void CCAARotator::_calculateAndSetMechanics()
{
    // Gear Ratio
    this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
    LOG_DEBUG("_calculateAndSetMechanics", "Gear Ratio: " << String(this->_gearRatio));
    // Recalculate the rotator steps per rotation based on the new gear ratio   
    this->_rotatorStepsPerRotation = (long)(roundf((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio)) + this->_rotatorStepAdjustment;
    LOG_DEBUG("_calculateAndSetMechanics", "Rotator Steps per Rotation: " << String(this->_rotatorStepsPerRotation));
    // Recalculate the steps per degree of the rotator
    this->_rotatorStepsPerDegree = (((float)(this->_motorStepsPerRotation * this->_microSteps) * this->_gearRatio) + (float)(this->_rotatorStepAdjustment)) / 360.0F;
    LOG_DEBUG("_calculateAndSetMechanics", "Rotator Steps per Degree: " << String(this->_rotatorStepsPerDegree));
}

void CCAARotator::setDriverRunCurrent(int current)
{
    if (current < 0 || current > 100)
    {
        LOG_ERROR("setDriverRunCurrent", invalidValue << current);
        return;
    }
    this->_DriverRunCurrent = current;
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
    this->_DriverHoldCurrent = current;
    theRotator->driver->setHoldCurrent(current);
    LOG_DEBUG("setDriverHoldCurrent", "Driver hold current set to: " << current << "%");
}

void CCAARotator::setRotatorHomingDirection(int direction) 
{
    if (direction == 0) {
        this->_rotatorHomingDirection = 1;
    } else if (direction == 1) {
        this->_rotatorHomingDirection = -1;
    } else {
        LOG_ERROR("setRotatorHomingDirection", invalidValue << direction);
    }
}

int CCAARotator::getRotatorHomingDirection() 
{
    return (this->_rotatorHomingDirection == 1) ? 0 : 1;
}

void CCAARotator::setRotatorActiveZone(float degrees) 
{
    float previousActiveDegrees = this->_rotatorActiveDegrees;

    if (this->isRotatorBusy()) {
        LOG_ERROR("setRotatorActiveDegrees", rotatorIsBusy);
        return;
    }

    if (degrees < CCAA_ROTATOR_MIN_ACTIVE_ZONE || degrees > CCAA_ROTATOR_MAX_ACTIVE_ZONE) {
        LOG_ERROR("setRotatorActiveDegrees", invalidValue << degrees);
        return;
    }

    this->_rotatorActiveDegrees = degrees;
    LOG_DEBUG("setRotatorActiveDegrees", "Rotator active degrees set to: " << String(degrees) << " degrees");

    if (this->_rotatorEnabled)
    {
        if (!this->_calculateActiveZone()) {
            LOG_ERROR("setRotatorActiveDegrees", "Active zone calculation failed with active degrees: " << String(degrees));
            this->_rotatorActiveDegrees = previousActiveDegrees; 
            this->_calculateActiveZone(); // Recalculate active zone
        }
    }
}