// ******************************************************************
// CheapoCAA Dew Controller configuration and management
// Cheap and easy Camera Angle Adjuster
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

#include <Arduino.h>
#include <ArduinoJson.h>
#include "CCAADefines.h"
#include "CCAAEasyLogger.h"
#include "CCAACommon.h"
#include "CCAASetup.h"
#include "CCAARotator.h"

// Globals used in interrupt handler and callback
long targetBacklashOffsetSteps = 0L;
volatile bool limitSwitchTriggered = false; // Global flag to indicate if limit switch is triggered

void rotatorLimitSwitchInterruptHandler()
{
    theRotator->stepper->forceStop(); // Stop the stepper motor immediately
    limitSwitchTriggered = true; // Set the limit switch triggered flag
}

void CCAARotator::rotatorIsMovingCallback()
{
    if (this->_rotatorMoving && this->_rotatorEnabled)
    {
        this->_rotatorMoving = this->stepper->isRunning();

        if (!this->_rotatorMoving) {
            long targetSteps = this->stepper->getCurrentPosition() - targetBacklashOffsetSteps;
            long maxSteps = this->getRotatorStepsPerRotation();
 
            if (targetSteps < 0) {
                targetSteps += maxSteps;
            } else if (targetSteps > maxSteps) {
                targetSteps -= maxSteps;
            }
            
            this->stepper->setCurrentPosition(targetSteps);
            this->_rotatorPosition = this->_calculateCurrentPositionInDegrees(targetSteps);
        }
    }
}

CCAARotator::CCAARotator(void)
{
    // Initialize all rotator motor and driver as disabled
    LOG_DEBUG("CCAARotator::CAARotator", "Setup and configure rotator");
    this->_rotatorEnabled = false;
    this->stepperEngine = new FastAccelStepperEngine();
    this->stepperEngine->init(0);
    this->driver = new TMC2209();
    this->driver->disable();
    this->_DriverHoldCurrent = CCAA_DEFAULT_DRIVER_HOLD_CURRENT;
    this->_DriverRunCurrent = CCAA_DEFAULT_DRIVER_RUN_CURRENT;
    this->_dirPin = CCAA_DEFAULT_DRIVER_DIR_PIN;
    this->_dirPinLowHigh = CCAA_DEFAULT_DIR_PIN_LOW_HIGH;
    this->_stepPin = CCAA_DEFAULT_DRIVER_STEP_PIN;
    this->_enPin = CCAA_DEFAULT_DRIVER_EN_PIN;
    this->_msPin = CCAA_DEFAULT_MICRO_SWITCH_PIN; 
    this->_rotatorMode = (CCAA_ROTATOR_MODE)CCAA_DEFAULT_ROTATOR_MODE;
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
    this->_rotatorHomeOnPowerUp = CCAA_DEFAULT_ROTATOR_HOME_ON_POWER_UP;
    this->_rotatorHomingDirection = CCAA_DEFAULT_ROTATOR_HOMING_DIRECTION;
    this->_rotatorWrapPosition = CCAA_DEFAULT_ROTATOR_WRAP_POSITION;
    this->_rotatorWrapOffset = this->_degreesToSteps(this->_rotatorWrapPosition);
    this->_rotatorAbsolutePosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorAbsolutePositionOffset = 0L;
    this->_rotatorActiveDegrees = CCAA_DEFAULT_ROTATOR_ACTIVE_DEGREES; // Set the active degrees
    this->_calculateActiveZone();
    this->_lastMoveToPosition = CCAA_DEFAULT_ROTATOR_POSITION;
    this->_rotatorSpeed = CCAA_DEFAULT_ROTATOR_SPEED;
    this->_rotatorAcceleration = CCAA_DEFAULT_ROTATOR_ACCELERATION;
    this->_rotatorReverseDirection = CCAA_DEFAULT_ROTATOR_REVERSE_DIRECTION;
    this->_rotatorDisableOnStatusError = CCAA_DEFAULT_DISABLE_ON_STATUS_ERROR;
    this->_rotatorLastDirection = 0; // Initialize last direction to unknown
    this->_rotatorMoving = false; // Initialize moving flag to false
    this->_rotatorHoming = false; // Initialize homing flag to false
    this->_rotatorCalibrating = false; // Initialize calibrating flag to false
    this->_rotatorHomeNow = false; // Initialize home now flag to false

    // Set default temperature sensor pin
    this->_motorTemperatureAvailable = false;
    this->_motorTemperaturePin = CCAA_DEFAULT_MOTOR_TEMPERATURE_PIN;
    this->_motorTemperature = -127.0F; // Initialize motor temperature to invalid

}


void CCAARotator::setDisabled()
{
    this->_rotatorEnabled = false;
    // Make sure driver enable pin is defined then set driver disabled.
    if (this->_enPin >= 0) {
        this->driver->setHardwareEnablePin(this->_enPin);
        this->driver->disable();
    }
    LOG_DEBUG("setDisabled", "Rotator: disabling rotator.");
}

bool CCAARotator::setEnabled()
{
    TMC2209::Settings driverSettings;
    TMC2209::Status driverStatus;
    TMC2209::GlobalStatus driverGlobalStatus;
    bool tmc2209Error = false;
    this->_rotatorEnabled = true;
    LOG_DEBUG("setEnabled", "Rotator: enabling rotator.");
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
    // Verify TMC2209 driver communications is working
    if (!this->driver->isSetupAndCommunicating())
    {
        LOG_ERROR("setEnabled", "TMC2209 serial communications error.")
        if (this->_rotatorDisableOnStatusError == 1)
        {
            this->driver->disable();
            this->_rotatorEnabled = false;
            return false;
        }
    }
   
    
    // Set stepper configuration
    // enable pin controlled by the TMC2209 driver
    this->stepper = this->stepperEngine->stepperConnectToPin(this->_stepPin, FasDriver::RMT);
    this->stepper->setDirectionPin(this->_dirPin, (bool) this->_dirPinLowHigh, 0);
    this->stepper->enableOutputs();

    // recalculate mechanics
    this->_calculateAndSetMechanics();
    this->setRotatorSpeed(this->_rotatorSpeed);
    this->setRotatorAcceleration(this->_rotatorAcceleration);
    LOG_DEBUG("setEnabled", "Stepper speed set to: " << String(this->stepper->getSpeedInMilliHz()/1000L) << " steps/s, acceleration set to: " 
                << String(this->stepper->getAcceleration()) << " steps/s^2");
    this->setRotatorWrapPosition(this->_rotatorWrapPosition);
    this->_rotatorWrapZoneExit = 0;

    if ((this->_rotatorHomeOnPowerUp) && (cheapocaaResetReason == ESP_RST_POWERON))
    {
        LOG_DEBUG("setEnabled", "Rotator is set to home on power-up.");
        this->_rotatorHomeNow = true; // Set home now flag to true
        //this->homeRotator(); // Call homeRotator to ensure the rotator is homed on power-up
    }
    else
    {
        LOG_DEBUG("setEnabled", "Rotator is not set to home on power-up or not a power-up.");
        this->_rotatorHomeNow = false; // Set home now flag to false
        
        // Move 2 times microsteps back and forth to ensure the stepper is initialized
        LOG_DEBUG("setEnabled", "Energize and align motor. By moving: " << String(2 * this->_microSteps) << " Before position: " << String(this->stepper->getCurrentPosition()) << " steps ");
        this->stepper->move(2 * this->_microSteps);
        vTaskDelay(20);

        while (this->stepper->isRunning()) {
            vTaskDelay(10);
        }
        LOG_DEBUG("setEnabled", "Energize and align motor. Middle position: " << String(this->stepper->getCurrentPosition()) << " steps ");
        
        this->stepper->move(-2 * this->_microSteps);
        vTaskDelay(20);
        while (this->stepper->isRunning()) {
            vTaskDelay(10);
        }
        LOG_DEBUG("setEnabled", "Energize and align motor. After position: " << String(this->stepper->getCurrentPosition()) << " steps ");

        // Set the Wrap offset based on the selected wrap position
        this->_rotatorWrapOffset = this->_degreesToSteps(this->_rotatorWrapPosition);
        // Recover Absolute position
        this->setRotatorMode(CCAA_ROTATOR_MODE_CALIBRATION); // Temporarily in calibration mode
        this->setRotatorAbsolutePosition(this->_rotatorAbsolutePosition);
        this->setRotatorMode(CCAA_ROTATOR_MODE_OPERATING); // Set back to operating mode
    }

    // Now that some moves have been attempted, check driver status for errors
    driverSettings = this->driver->getSettings();
    driverStatus = this->driver->getStatus();
    driverGlobalStatus = this->driver->getGlobalStatus();

    tmc2209Error = !(driverSettings.is_communicating && driverSettings.is_setup && driverSettings.software_enabled);

    tmc2209Error = tmc2209Error || (bool) driverGlobalStatus.drv_err || (bool) driverStatus.over_temperature_warning ||
                    (bool) driverStatus.over_temperature_shutdown || (bool) driverStatus.short_to_ground_a ||
                    (bool) driverStatus.short_to_ground_b || (bool) driverStatus.low_side_short_a ||
                    (bool) driverStatus.open_load_b;

    
    if (tmc2209Error)
    {
        LOG_ERROR("setEnabled", "TMC2209 general error detected. Detailed settings and status follow.")

        LOG_ERROR("setEnabled", "Settings:\n" <<
            "  is_communicating = " << driverSettings.is_communicating << "\n" <<
            "  is_setup = " << driverSettings.is_setup << "\n" <<
            "  software_enabled = " << driverSettings.software_enabled << "\n" <<
            "  microsteps_per_step = " << driverSettings.microsteps_per_step << "\n" <<
            "  inverse_motor_direction_enabled = " << driverSettings.inverse_motor_direction_enabled << "\n" <<
            "  stealth_chop_enabled = " << driverSettings.stealth_chop_enabled << "\n" <<
            "  standstill_mode = " << driverSettings.standstill_mode << "\n" <<
            "  irun_percent = " << driverSettings.irun_percent << "\n" <<
            "  irun_register_value = " << driverSettings.irun_register_value << "\n" <<
            "  ihold_percent = " << driverSettings.ihold_percent << "\n" <<
            "  ihold_register_value = " << driverSettings.ihold_register_value << "\n" <<
            "  iholddelay_register_value = " << driverSettings.iholddelay_register_value << "\n" <<
            "  automatic_current_scaling_enabled = " << driverSettings.automatic_current_scaling_enabled << "\n" <<
            "  automatic_gradient_adaptation_enabled = " << driverSettings.automatic_gradient_adaptation_enabled << "\n" <<
            "  pwm_offset = " << driverSettings.pwm_offset << "\n" <<
            "  pwm_gradient = " << driverSettings.pwm_gradient << "\n" <<
            "  cool_step_enabled = " << driverSettings.cool_step_enabled << "\n" <<
            "  analog_current_scaling_enabled = " << driverSettings.analog_current_scaling_enabled << "\n" <<
            "  internal_sense_resistors_enabled = " << driverSettings.internal_sense_resistors_enabled << "\n"
        );

        LOG_ERROR("setEnabled", "Status:\n" << 
            "  over_temperature_warning = " << driverStatus.over_temperature_warning << "\n" <<
            "  over_temperature_shutdown = " << driverStatus.over_temperature_shutdown << "\n" <<
            "  short_to_ground_a = " << driverStatus.short_to_ground_a << "\n" <<
            "  short_to_ground_b = " << driverStatus.short_to_ground_b << "\n" <<
            "  low_side_short_a = " << driverStatus.low_side_short_a << "\n" <<
            "  open_load_b = " << driverStatus.open_load_b << "\n" <<
            "  over_temperature_120c = " << driverStatus.over_temperature_120c << "\n" <<
            "  over_temperature_143c = " << driverStatus.over_temperature_143c << "\n" <<
            "  over_temperature_150c = " << driverStatus.over_temperature_150c << "\n" <<
            "  over_temperature_157c = " << driverStatus.over_temperature_157c << "\n" <<
            "  reserved0 = " << driverStatus.reserved0 << "\n" <<
            "  current_scaling = " << driverStatus.current_scaling << "\n" <<
            "  reserved1 = " << driverStatus.reserved1 << "\n" <<
            "  stealth_chop_mode = " << driverStatus.stealth_chop_mode << "\n" <<
            "  standstill = " << driverStatus.standstill << "\n"
        );

        
        LOG_ERROR("setEnabled", "Global Status:\n" << 
            "  reset = " << driverGlobalStatus.reset << "\n" <<
            "  drv_err = " << driverGlobalStatus.drv_err << "\n" <<
            "  uv_cp = " << driverGlobalStatus.uv_cp << "\n" <<
            "  reserved = " << driverGlobalStatus.reserved << "\n" 
        );

        if (this->_rotatorDisableOnStatusError == 1)
        {
            this->driver->disable();
            this->_rotatorEnabled = false;
            return false;
        }
    }
    
    this->_lastMoveToPosition = this->_rotatorPosition; // Initialize last move to position
    if (!this->_calculateActiveZone()) {
        LOG_ERROR("setEnabled", "Active zone calculation failed with active degrees: " << String(this->_rotatorActiveDegrees));
    }
    
    LOG_DEBUG("setEnabled", "Rotator enabled with Stepper and TMC2209 configured");

    // Initialize the motor temperature sensor
    
    if (this->_motorTemperaturePin >= 0)
    {
        this->oneWire = new OneWire(this->_motorTemperaturePin);
        this->motorTemperatureSensor = new DallasTemperature(this->oneWire);
        this->motorTemperatureSensor->begin();
        if (!this->motorTemperatureSensor->requestTemperatures().result) {
            LOG_ERROR("setEnabled", "Failed to request initial temperature from motor temperature sensor. Setting to disabled.");
            this->_motorTemperatureAvailable = false;
        } else {
            LOG_DEBUG("setEnabled", "Motor temperature sensor initialized. Requesting temperature...");
        }
        vTaskDelay(750);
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
        if (position < 0.0F) {
            position += 360.0F; // Allow negative values to wrap around
        }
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
        if (a < 0L) {return a + this->_rotatorStepsPerRotation;}
        if (a >= this->_rotatorStepsPerRotation) {return a - this->_rotatorStepsPerRotation;}
        return a; 
    };

    if (this->isRotatorReady())
    {
        if (((targetSteps >= 0L) && (targetSteps <= this->_rotatorStepsPerRotation) && 
            (this->_testPositionInActiveZone(targetSteps, this->_rotatorActiveZoneStart, this->_degreesToSteps(this->_rotatorActiveDegrees)))) ||
            (this->_rotatorMode == CCAA_ROTATOR_MODE_CALIBRATION)) // Check target position is valid or in configure mode
        {
            long currentPosition = this->stepper->getCurrentPosition();
            long stepsToMove = abs(targetSteps - currentPosition);
            long moveDirection = (targetSteps > currentPosition) ? 1L : -1L;
            bool wrapZoneMove = false;

            if (stepsToMove == 0) {
                LOG_DEBUG("_performRotationTo", "Steps to move is zero. Return without moving.");
                return;
            }
            
            this->_rotatorMoving = true; // Set moving flag to true

            if ((this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING) && (stepsToMove > (this->_rotatorStepsPerRotation / 2L))) {
                // If the distance to move is more than half a rotation, take the shorter path. Check for wrap issues later.
                LOG_DEBUG("_performRotationTo", "Take shortest path. Adjusting steps to move.");
                stepsToMove = (this->_rotatorStepsPerRotation - stepsToMove);
                moveDirection *= -1;
            }

            LOG_DEBUG("_performRotationTo", "Start rotation. Current position: " << currentPosition << " steps, targetSteps: " << targetSteps <<
                      " steps, stepsToMove: " << stepsToMove << " steps, moveDirection: " << (moveDirection == 1 ? "forward" : "backward") <<
                      ", activeZoneStart: " << String(this->_rotatorActiveZoneStart) << ", activeZoneEnd: " << String(this->_rotatorActiveZoneEnd) <<
                      ", wrapPosition: " << String(this->_rotatorWrapPosition) << ", wrapOffset: " << String(this->_rotatorWrapOffset) <<
                      ", wrapZoneExit: " << String(this->_rotatorWrapZoneExit));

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
                long currentToWrap = adjustStepRange(this->_rotatorWrapOffset - currentPosition);
                long targetToWrap = adjustStepRange(this->_rotatorWrapOffset - targetSteps);
                long dirToWrap = (currentToWrap > this->_rotatorStepsPerRotation / 2L) ? -1L : 1L;

                if (currentToWrap > (this->_rotatorStepsPerRotation / 2L)) {
                    currentToWrap = abs(currentToWrap - this->_rotatorStepsPerRotation);
                }
                if (targetToWrap > (this->_rotatorStepsPerRotation / 2L)) {
                    targetToWrap = abs(targetToWrap - this->_rotatorStepsPerRotation);
                }

                LOG_DEBUG("_performRotationTo", "Current to wrap: " << currentToWrap << ", Target to wrap: " << targetToWrap << ", Steps to move: " << stepsToMove);
                if (abs(currentToWrap + targetToWrap - stepsToMove) <= 1) {
                    // Check for 180 move and make sure we don't move towards the wrap position
                    if (abs(stepsToMove - (this->_rotatorStepsPerRotation/2)) > 1)
                    {
                        LOG_DEBUG("_performRotationTo", "Crossing wrap position (1). Adjusting steps to move.");
                        stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                        moveDirection *= -1;
                    } else {
                        if (dirToWrap == moveDirection) {
                            LOG_DEBUG("_performRotationTo", "Crossing wrap position (2). Adjusting steps to move.");
                            stepsToMove = this->_rotatorStepsPerRotation - stepsToMove;
                            moveDirection *= -1;
                        }
                    }
                }
            }
            

            // If the direction has changed, apply backlash compensation if needed
            if ((this->_backlash != 0) && (this->_rotatorLastDirection !=0) && (moveDirection != this->_rotatorLastDirection))
            {
                LOG_DEBUG("_performRotationTo", "Applying backlash: " << String(this->_backlash) << " steps.");
                stepsToMove += this->_backlash;
                targetBacklashOffsetSteps = moveDirection * this->_backlash;
            }
            else
            {
                targetBacklashOffsetSteps = 0L;
            }

            this->_rotatorLastDirection = moveDirection; // Update last direction
                
            this->stepper->move(moveDirection * abs(stepsToMove));

            LOG_DEBUG("_performRotationTo", "Current position: " << currentPosition <<
                      " wrapOffset: " << String(this->_rotatorWrapOffset) << " steps, targetSteps: " << targetSteps <<
                      " steps, stepsToMove: " << stepsToMove << " steps), moving " << (moveDirection == 1 ? "forward" : "backward") );
        }
        else
        {
            LOG_ERROR("_performRotationTo", "Target position out of bounds: " << targetSteps);
        }
    }
    else
    {
        LOG_ERROR("_performRotationTo", "Rotator is not ready. Cannot set move to position.");
    }
    
}

void CCAARotator::setRotatorPosition(float position, bool force)
{
    if (!this->isRotatorBusy() || force)
    {
        if ((position < -360.0F) || (position > 360.0F)) {
            LOG_ERROR("setRotatorPosition", "Bad value: " << position);
            return;
        }
        if (position < 0.0F) {
            position = position + 360.0F;
        }
        if (this->_rotatorEnabled)
        {
        // Calculate the offset from the absolute angle to position
            LOG_DEBUG("setRotatorPosition", "Rotator Enabled: Current position: " << String(this->stepper->getCurrentPosition()) << " steps");
            LOG_DEBUG("setRotatorPosition", "Current absolute Offset: " << String(this->_rotatorAbsolutePositionOffset) << " steps");
            this->_rotatorAbsolutePositionOffset = this->_degreesToSteps( this->_stepsToDegrees( this->stepper->getCurrentPosition()) - position);
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << position << " degrees (Offset:" << String(this->_rotatorWrapOffset) << " steps)");
        }
        else
        {
           LOG_DEBUG("setRotatorPosition", "Rotator NOT Enabled: Current position: " << String(this->_rotatorPosition) << " degrees");
            // set rotator position for later use, cannot calculate absolute offset
            this->_rotatorPosition = position;
            LOG_DEBUG("setRotatorPosition", "New current position set to: " << position << " degrees.");
         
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
    long stoppedPosition = 0;

    if (!this->_rotatorEnabled) {
        LOG_ERROR("rotatorAbortMove", "Rotator is not enabled");
        return false;
    }

    this->stepper->forceStop();
    while (this->stepper->isRunning()) {
        vTaskDelay(10);
    }
    
    this->_rotatorMoving = false;
    this->_rotatorHoming = false;
    if (this->_rotatorCalibrating)
    {
        this->_rotatorCalibrating = false;
        this->_restorePostCalibrating();
    }

    stoppedPosition = this->stepper->getCurrentPosition();
    theRotator->_rotatorPosition = theRotator->_calculateCurrentPositionInDegrees(stoppedPosition);

    this->setRotatorSpeed(this->getRotatorSpeed());
    this->setRotatorAcceleration(this->getRotatorAcceleration());

    LOG_DEBUG("rotatorAbortMove", "Movement aborted");
    
    return true;
}
bool CCAARotator::getRotatorMoving()
{
    // Return true if moving or homing.
    LOG_DEBUG("getRotatorMoving", "Rotator moving: " << ( this->_rotatorMoving ? "true" : "false") << 
                "OR Rotator homing: " << ( this->_rotatorHoming ? "true" : "false"));
    
    return (this->_rotatorMoving || this->_rotatorHoming);
}

float CCAARotator::getRotatorPosition( bool force ) { 

    if (!this->_rotatorEnabled) {
        LOG_ERROR("getRotatorPosition", "Rotator is not enabled");
        return this->_rotatorPosition; // Return last known position even if rotator is not enabled
    }
    if ((this->_rotatorHoming || this->_rotatorCalibrating) && !force)
    {
        LOG_ERROR("getRotatorPosition", "Cannot get position while homing or calibrating is in progress");
        return this->_rotatorPosition; // Return current position even if homing is in progress
    }
        
    this->_rotatorPosition = this->_calculateCurrentPositionInDegrees(this->stepper->getCurrentPosition());
    
    if (this->_rotatorPosition == 360.0F) {
        this->_rotatorPosition= 0.0F;
    }
    LOG_DEBUG("getRotatorPosition", "Current rotator position: " << String(this->_rotatorPosition) << " degrees");
    return this->_rotatorPosition; 
}

// Rotator direction is controlled by the TMC2209 driver. This allows all the movement and position calculations to assume
// only a forward direction. The driver will invert the direction if needed.
void CCAARotator::setRotatorReverse(int reverse, bool force)
{
    bool previousDirection = this->_rotatorReverseDirection;

    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorReverse", rotatorIsBusy);
        return;
    }
    if ((reverse < ROTATOR_REVERSE_NORMAL) || (reverse > ROTATOR_REVERSE_REVERSE))
    {
        LOG_ERROR("setRotatorReverse", invalidValue << reverse);
        return;
    }
    this->_rotatorReverseDirection = (reverse == 1);
    if ((previousDirection != this->_rotatorReverseDirection) && this->_rotatorEnabled)
    {
        float savedPosition = this->getRotatorPosition( force );  // Save original position to sync after flip
        float newAbsolutePosition = 360.0F - this->getRotatorAbsolutePosition( force );
        float newWrapPosition = 360.0F - this->getRotatorWrapPosition();
        bool flipMode = (this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING);

        if (this->_rotatorReverseDirection) {
            this->driver->enableInverseMotorDirection();
        } else {
            this->driver->disableInverseMotorDirection();
        }
        
        // Flip everything mechanical relative to Home being physical Zero
        if (flipMode)
        {    
            this->setRotatorMode(CCAA_ROTATOR_MODE_CALIBRATION, force); // Temporarily in calibration mode if needed
        } 
        
        // Reset the mechanical position while in temporary calibration mode to prevent movement
        this->setRotatorAbsolutePosition(newAbsolutePosition, force);
        
        if (flipMode)
        {
            this->setRotatorMode(CCAA_ROTATOR_MODE_OPERATING, force); // Set back to operating mode if needed
        }

        // Move the Wrap position to align with the new mechanical raw position
        setRotatorWrapPosition( newWrapPosition, force );
        
        // Make sure rotator position synced with original position
        setRotatorPosition( savedPosition, force );

        // Also reverse the wrap zone exit direction
        this->_rotatorWrapZoneExit *= -1;

        // flip the homing direction
        this->_rotatorHomingDirection *= -1;
    }   
    LOG_DEBUG("setRotatorReverse", "Rotator direction set to: " << (this->_rotatorReverseDirection ? "Forward" : "Reverse"));
}

void CCAARotator::setRotatorSpeed(int speed, bool force )
{
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorSpeed", rotatorIsBusy);
        return;
    }
    if (speed < ROTATOR_RATE_SLOW || speed > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorSpeed", invalidValue << speed);
    }
    else
    {
        this->_rotatorSpeed = speed;

        if (this->_rotatorEnabled) {
            float speedInStepsPerSecond = ROTATOR_SPEED_RATE[speed] * (float)this->_rotatorStepsPerRotation / 360.0F;
            float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;

            this->stepper->setSpeedInHz(lroundf(speedInStepsPerSecond));
            this->stepper->setAcceleration(lroundf(accelerationInStepsPerSecond));
            this->stepper->applySpeedAcceleration();
            LOG_DEBUG("setRotatorSpeed", "Rotator speed set to: " << speedInStepsPerSecond << " steps/second. Acceleration set to: " 
                    << accelerationInStepsPerSecond << " steps/second^2");
        }
    }
    return;
}
void CCAARotator::setRotatorAcceleration(int acceleration, bool force )
{
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorAcceleration", rotatorIsBusy);
        return;
    }
    if (acceleration < ROTATOR_RATE_SLOW || acceleration > ROTATOR_RATE_FAST) {
        LOG_ERROR("setRotatorAcceleration", invalidValue << acceleration);
    }
    else
    {
        this->_rotatorAcceleration = acceleration;
        
        if (this->_rotatorEnabled) {
            float speedInStepsPerSecond = ROTATOR_SPEED_RATE[this->_rotatorSpeed] * (float)this->_rotatorStepsPerRotation / 360.0F;
            float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[acceleration] * speedInStepsPerSecond;

            this->stepper->setAcceleration(lroundf(accelerationInStepsPerSecond));
            this->stepper->applySpeedAcceleration();
            LOG_DEBUG("setRotatorAcceleration", "Rotator acceleration set to: " << accelerationInStepsPerSecond << " steps/second^2");
        }
        
    }
    return;
}

void CCAARotator::setRotatorBacklash(int steps, bool force )
{
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorBacklash", rotatorIsBusy);
        return;
    }
    // Validate backlash steps: must be non-negative and not exceed 10 degrees of rotation
    if ((steps < 0) || (steps > (this->_rotatorStepsPerRotation / 36L))) 
    {
        LOG_ERROR("setRotatorBacklash", invalidValue << steps);
        return;
    }
    
    this->_backlash = steps;
    LOG_DEBUG("setRotatorBacklash", "Backlash set to: " << steps << " steps");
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
    LOG_DEBUG("_calculateCurrentPositionInDegrees", "Current position in steps: " << currentPositionInSteps 
                << ", Wrap offset: " << String(this->_rotatorWrapOffset) << ", Calculated position: " << position << " degrees");
    // Ensure position is within bounds
    if (position < CCAA_ROTATOR_MIN_POSITION) {
        position += CCAA_ROTATOR_MAX_POSITION;
    } else if (position >= CCAA_ROTATOR_MAX_POSITION) {
        position -= CCAA_ROTATOR_MAX_POSITION;
    }
    
    return position;
}

void CCAARotator::setRotatorWrapPosition(float wrapPosition, bool force )
{
    float previousWrapPosition = this->_rotatorWrapPosition;

    LOG_DEBUG("setRotatorWrapPosition", "wrapPosition: " << wrapPosition);
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorWrapPosition", rotatorIsBusy);
        return;
    }
    if (wrapPosition < 0.0F || wrapPosition > 360.0F) {
        LOG_ERROR("setRotatorWrapPosition", invalidValue << wrapPosition);
        return;
    }   

    if (((wrapPosition == 0.0F) || (wrapPosition == 360.0F)) && (this->_rotatorActiveDegrees < 360.0F)) {
        LOG_ERROR("setRotatorWrapPosition", "Wrap position cannot be set to Home position when active degrees is less than 360 degrees.");
        return;
    }

    if (wrapPosition == 360.0F) {
        this->_rotatorWrapPosition = 0.0F; // Normalize wrap position to 0 degrees
    } else {
        this->_rotatorWrapPosition = wrapPosition;
    }
    
    this->_rotatorWrapOffset = this->_degreesToSteps(this->_rotatorWrapPosition);
    if (this->_rotatorEnabled) {
        if (!this->_calculateActiveZone()) {
            LOG_ERROR("setRotatorWrapPosition", "New wrap position cannot be set to: " << wrapPosition << " because active zone calculation failed");
            this->_rotatorWrapPosition = previousWrapPosition;
            this->_rotatorWrapOffset = this->_degreesToSteps(this->_rotatorWrapPosition);
            return;
        }

        LOG_DEBUG("setRotatorWrapPosition", "Wrap offset set to: " << String(this->_rotatorWrapOffset) << " steps");
    }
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

// Set updateNow = false to start slow temperature request, then true to update
void CCAARotator::updateMotorTemperature( bool updateNow )
{
    if (this->_motorTemperatureAvailable && this->_rotatorEnabled) {
        if (!updateNow)
        {
            this->motorTemperatureSensor->requestTemperatures();
            LOG_DEBUG("updateMotorTemperature", "Initiate Temperature request");
        }
        else
        {
            this->_motorTemperature = this->motorTemperatureSensor->getTempCByIndex(0);
            LOG_DEBUG("updateMotorTemperature", "Current motor temperature: " << String(this->_motorTemperature) << " °C");
        }      
    } else {
        this->_motorTemperature = -127.0F; // Invalid temperature
        LOG_DEBUG("getMotorTemperature", "Rotator is not enabled or temperature sensor is not initialized");
    }
}   

void CCAARotator::setRotatorHome(void)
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

void CCAARotator::setRotatorHomeOffset(long offset, bool force)
{
    long maxOffset = this->_rotatorStepsPerRotation - this->_degreesToSteps(CCAA_DEFAULT_MICRO_SWITCH_DEGREES);
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorHomeOffset", rotatorIsBusy);
        return;
    }
    if (this->_rotatorEnabled && ( offset > maxOffset))
    {
        LOG_ERROR("setRotatorHomeOffset", invalidValue << offset);
        return;
    }
    this->_rotatorHomeOffset = offset;
    LOG_DEBUG("setRotatorHomeOffset", "Rotator home offset set to: " << String(this->_rotatorHomeOffset) << " steps");
}

void CCAARotator::setRotatorHomeType(CCAA_ROTATOR_HOME_TYPE homeType, bool force )
{
    if (this->isRotatorBusy() && !force)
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
        this->_performHomeRotator();
        return;
    }
}

bool CCAARotator::_homeToTarget(long steps, bool noLimit)
{
    limitSwitchTriggered = false; // Reset limit switch triggered flag
    if (!noLimit) {
        attachInterrupt(this->_msPin, rotatorLimitSwitchInterruptHandler, CHANGE);
    }
    
    // Move to homing switch 
    LOG_DEBUG("_homeToTarget", "Move: " << steps << " steps with noLimit = " << (noLimit ? "true" : "false"));
    
    if (!moveIsOk(this->stepper->move(steps))) {
        LOG_ERROR("_homeToTarget", "Move failed to start");
        if (!noLimit) {
            detachInterrupt(this->_msPin);
        }
        return false;
    }
    
    while (!limitSwitchTriggered) {
        if (!this->stepper->isRunning()) {
            LOG_DEBUG("_homeToTarget", "Move completed " << (noLimit ? "with noLimit" : "without interrupt") );
            break; // Exit loop if motion is complete
        }
        vTaskDelay(1);
    } 
    if (!noLimit) {
        detachInterrupt(this->_msPin);
        // Wait for the stepper to stop
        while (this->stepper->isRunning()) {
            vTaskDelay(1); 
        }
    }

    return limitSwitchTriggered || noLimit;
};

void CCAARotator::_savePreCalibrating()
{
    this->_saveRotatorHomeType = this->getRotatorHomeType();
    this->_saveRotatorHomeDirection = this->getRotatorHomingDirection();
    this->_saveRotatorHomeOffset = this->getRotatorHomeOffset();
    this->_saveRotatorDirection = this->getRotatorReverse();
    this->_saveRotatorBacklash = this->getBacklash();
    this->_saveRotatorStepAdjustment = this->getRotatorStepAdjustment();
}

void CCAARotator::_restorePostCalibrating()
{
    this->setRotatorReverse(this->_saveRotatorDirection, true);
    this->setRotatorHomeType(this->_saveRotatorHomeType, true);
    this->setRotatorHomingDirection(this->_saveRotatorHomeDirection, true);
    this->setRotatorHomeOffset(this->_saveRotatorHomeOffset, true);
    this->setRotatorBacklash(this->_saveRotatorBacklash, true);
    this->setRotatorStepAdjustment(this->_saveRotatorStepAdjustment, true);
}

void CCAARotator::_performHomeRotator( bool force )
{
    float speedInStepsPerSecond = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] / 360.0F) * (float)this->_rotatorStepsPerRotation;
    float accelerationInStepsPerSecond = ROTATOR_ACCELERATION_RATE[this->_rotatorAcceleration] * speedInStepsPerSecond;
    // float homingSpeed = (ROTATOR_SPEED_RATE[this->_rotatorSpeed] * (float)this->_rotatorStepsPerRotation / 360.0F)/2.0F;
    float homingSpeed = (ROTATOR_SPEED_RATE[0] / 360.0F) * (float)this->_rotatorStepsPerRotation; // 5 degrees/sec
    float homingAcceleration = homingSpeed/2.0;
    float fineHomingSpeed = homingSpeed/5.0; // 1 degree/sec
    float fineHomingAcceleration = fineHomingSpeed/2.0;

    if (!(this->_rotatorHomeNow || force)) {
        return;
    }
            
    if (!(this->isRotatorReady() || force)) {
        LOG_ERROR("_performHomeRotator", "Rotator not in ready state, cannot home rotator.");
        this->_rotatorHomeNow = false; // Reset home now flag
        return;
    }

    if (this->_msPin < 0) {
        LOG_ERROR("_performHomeRotator", "Micro switch pin not configured, cannot home rotator.");
        this->_rotatorHomeNow = false; // Reset home now flag
        return;
    }

    if ((this->_rotatorMode == CCAA_ROTATOR_MODE_OPERATING) || force) {
        long homingMaxSteps = this->_rotatorStepsPerRotation + (this->_rotatorStepsPerRotation / 100L); // Set max steps to 101% of a rotation
        long startPosition = this->stepper->getCurrentPosition();
        long currentPosition = startPosition;
        long stepsToHome = 0L;
        long sumStepsToHome = 0L;
        long homingDirection = this->_rotatorHomingDirection;
        const long reverseDirection = -1L;
        
        const long zeroOffset = (long)((CCAA_DEFAULT_MICRO_SWITCH_DEGREES/360.0F) * (float)this->_rotatorStepsPerRotation); 
        const long switchReleaseSteps = CCAA_DEFAULT_HOMING_SWITCH_RELEASE_STEPS; // Offset to move away from the switch when homing to zero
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
                LOG_DEBUG("_performHomeRotator", "calculateStepsToHome: Mean steps to home: " << mean);
                sum =0.0;
                for (int i=0; i<maxHomingRepeats; i++) {
                    sum += ((double)homingRepeatResults[i] - mean) * ((double)homingRepeatResults[i] - mean);
                }
                stddev = sqrt(sum / (double)(maxHomingRepeats -1));
                LOG_DEBUG("_performHomeRotator", "calculateStepsToHome: Standard deviation of steps to home: " << stddev);
                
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
        
        this->_rotatorHomeNow = false; // Reset home now flag

        this->_rotatorHoming = true; // Set homing flag to true
        
        pinMode(this->_msPin, INPUT_PULLUP);
        LOG_DEBUG("_performHomeRotator", "Start homing from position (init): " << startPosition << " steps.");
        LOG_DEBUG("_performHomeRotator", "Start homing from position (now): " << this->stepper->getCurrentPosition() << " steps.");
        LOG_DEBUG("_performHomeRotator", "Rotator direction: " << (!this->_rotatorReverseDirection ? "Forward" : "Reverse") );
        LOG_DEBUG("_performHomeRotator", "Homing direction: " << (homingDirection == 1 ? "Same" : "Opposite") );
        
        this->stepper->setSpeedInHz(lroundf(homingSpeed));
        this->stepper->setAcceleration(lroundf(homingAcceleration));
        this->stepper->applySpeedAcceleration();
        // Move towards the limit switch at regular speed if it is not currently triggered
        if (digitalRead(this->_msPin) == HIGH) {
            // Move to homing switch based on homing direction
            LOG_DEBUG("_performHomeRotator", "Start Homing, move towards limit switch");
                        
            if (!this->_homeToTarget(homingDirection* homingMaxSteps, false)) {
                LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during homing");
                this->_rotatorHoming = false; // Reset homing flag
                this->_rotatorHomeNow = false; // Reset home now flag
                return;
            }
        }
        
        currentPosition = this->stepper->getCurrentPosition();
        stepsToHome = startPosition - currentPosition;
                    
        LOG_DEBUG("_performHomeRotator", "Steps to home after P1: " << stepsToHome << " steps");

        // Set up for fine homing
        this->stepper->setSpeedInHz(lroundf(fineHomingSpeed)); 
        this->stepper->setAcceleration(lroundf(fineHomingAcceleration));
        this->stepper->applySpeedAcceleration();

        while (homingRepeats < maxHomingRepeats) {
            LOG_DEBUG("_performHomeRotator", "Loop: " << homingRepeats << " Current position: " << currentPosition << " steps");
            LOG_DEBUG("_performHomeRotator", "Limit switch state: " << (digitalRead(this->_msPin) == LOW ? "LOW" : "HIGH"));

            // Move off the switch if still triggered
            if (digitalRead(this->_msPin) == LOW) {
                LOG_DEBUG("_performHomeRotator", "Limit switch triggered, moving off the limit switch");
                if (!this->_homeToTarget(reverseDirection * homingDirection* homingMaxSteps, false)) {
                    LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during homing");
                    this->_rotatorHoming = false; // Reset homing flag
                    this->_rotatorHomeNow = false; // Reset home now flag
                    return;
                }
                LOG_DEBUG("_performHomeRotator", "P2 Loop: " << homingRepeats << " Moved off limit switch to " << String(this->stepper->getCurrentPosition()) << " in " << 
                        String ( currentPosition - this->stepper->getCurrentPosition() ) << " steps");
            }

            // Move additional steps off the micro switch to ensure it is fully released
            this->_homeToTarget(reverseDirection * homingDirection * switchReleaseSteps, true);
            // => Check
            // currentPosition = this->stepper->getCurrentPosition();
            LOG_DEBUG("_performHomeRotator", "Moved additional offset to position: " << this->stepper->getCurrentPosition() << " steps");
            
            // Move back to the limit switch slowly
            if (!this->_homeToTarget(homingDirection * homingMaxSteps, false)) {
                LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during homing");
                this->_rotatorHoming = false; // Reset homing flag
                this->_rotatorHomeNow = false; // Reset home now flag
                return;
            }

            currentPosition = this->stepper->getCurrentPosition();
            homingRepeatResults[homingRepeats] = currentPosition - startPosition; // Calculate steps to home
            LOG_DEBUG("_performHomeRotator", "P3: Loop: " << homingRepeats << " New steps to home: " << homingRepeatResults[homingRepeats] << " steps at position " << currentPosition);
            homingRepeats++;
        }

        // Calculate the average steps to home excluding outliers
        stepsToHome = calculateStepsToHome();
        this->_rotatorRawStepsToHome = stepsToHome; // Used by Calibration mode 
        LOG_DEBUG("_performHomeRotator", "P4: Raw steps to home after averaging: " << stepsToHome << " steps");

        // Now move to homing zeroOffset while adjusting for current position versus stepsToHome
        this->_homeToTarget(homingDirection * (stepsToHome - homingRepeatResults[homingRepeats-1]) + (reverseDirection * homingDirection * zeroOffset), true);
        LOG_DEBUG("_performHomeRotator", "P5: Moved to final home position at " << String(this->stepper->getCurrentPosition()) << " steps");
        stepsToHome = abs(stepsToHome) - zeroOffset;
        LOG_DEBUG("_performHomeRotator", "P5: Final steps to home after zero offset: " << stepsToHome << " steps");
        
        // Restore normal speed/acceleration
        this->stepper->setSpeedInHz(lroundf(speedInStepsPerSecond)); 
        this->stepper->setAcceleration(lroundf(accelerationInStepsPerSecond));
        this->stepper->applySpeedAcceleration();

        switch (this->_rotatorHomeType) {
            case CCAA_ROTATOR_HOME_TO_ZERO:
            {
                // Set home as Zero relative
                LOG_DEBUG("_performHomeRotator", "Homing to zero position");
                this->_rotatorHomeOffset = 0L; // Reset home offset
                break;
            }
            case CCAA_ROTATOR_HOME_TO_OFFSET:
            {
                // Move to the home offset position
                LOG_DEBUG("_performHomeRotator", "Homing to offset: " << String(this->_rotatorHomeOffset) << " steps");
                break; 
            }
            case CCAA_ROTATOR_HOME_DETERMINE_OFFSET:
            {
                // Determine the homing offset based on the starting position
                LOG_DEBUG("_performHomeRotator", "Homing to determine offset position");
                this->_rotatorHomeOffset = abs(stepsToHome);
                
                // If we approached the switch in the same direction as the last move, add backlash compensation (weird but correct)
                if (this->_rotatorLastDirection == homingDirection) {
                    this->_rotatorHomeOffset = this->_rotatorHomeOffset + this->_backlash;
                }   
                LOG_DEBUG("_performHomeRotator", "Home offset set to: " << String(this->_rotatorHomeOffset) << " steps");
                this->_rotatorHomeType = CCAA_ROTATOR_HOME_TO_OFFSET; // Set home type to offset after determining it
                break;
            }
        }

        if (this->_rotatorHomeOffset != 0L) {
            this->_homeToTarget(reverseDirection * homingDirection * this->_rotatorHomeOffset, true); // Move to home offset position
            LOG_DEBUG("_performHomeRotator", "Moved to home offset position: " << String(this->stepper->getCurrentPosition()) << " steps");
        }
        this->_rotatorLastDirection = reverseDirection * homingDirection; // Update last direction

        this->stepper->setCurrentPosition(0L); // Set current position to 0 steps
        this->_rotatorPosition = 0.0F; // Set current position to 0 degrees
        this->_rotatorAbsolutePositionOffset = 0L; // Reset absolute position offset

        this->setRotatorWrapPosition(this->_rotatorWrapPosition, true); 
        LOG_DEBUG("_performHomeRotator", "**** Homing completed after moving: " << String(startPosition - this->stepper->getCurrentPosition()) << " steps.");
        LOG_DEBUG("_performHomeRotator", "Homing completed, setting current position as home position");
        
        this->_rotatorHoming = false; // Reset homing flag

        // Save the configuration after homing
        theSetup->setConfigUpdated();

    }
    else if (this->_rotatorMode == CCAA_ROTATOR_MODE_CALIBRATION) 
    {
        long stepTracker = 0L;
        long calibration1Steps = 0L;
        long calibration2Steps = 0L;
        long calibrationStepAdjustment = 0L;
        long zeroOffset;
        long fourDegreesInSteps = this->_degreesToSteps(4.0F);
        long twoDegreesInSteps = this->_degreesToSteps(2.0F);
        float autoBacklashA = 0.0F;
        float autoBacklashB = 0.0F;
        float autoBacklashValue = 0.0F;
        long autoBacklashDirection = 1;
        int autoBacklashCount = 1;
        int autoBacklashMaxCount = 3;
        int calibrationAutoBacklash = 0;

        this->_savePreCalibrating();
        
        this->_rotatorCalibrating = true;
        this->setRotatorHomeType(CCAA_ROTATOR_HOME_TO_ZERO, true); // Temporarily set home type to zero for Calibration mode
        this->setRotatorReverse( ROTATOR_REVERSE_NORMAL, true ); // Temporarily set direction to forward for Calibration mode
        this->setRotatorHomingDirection(ROTATOR_HOMING_SAME_DIRECTION, true); // Temporarily set homing direction to Same direction for Calibration mode 
        this->setRotatorBacklash(0, true); // Temporarily set backlash to 0 for Calibration mode
        this->setRotatorStepAdjustment(0L, true);

        zeroOffset = (long)((CCAA_DEFAULT_MICRO_SWITCH_DEGREES/360.0F) * (float)this->_rotatorStepsPerRotation); 

        LOG_DEBUG("_performHomeRotator", "Calibration mode: Start backlash calibration with Home to Zero.");
        
        // To calibrate backlash:
        // 1 -  home to zero for starting position
        // 2 - Move to limit switch
        // 3 - move out 4 degrees in steps
        // 4 - move into 2 degrees in steps
        // 5 - move to the limit switch and record steps A 
        // 6 - move out to 2 degrees in steps (same as before)
        // 7 - move to the limit switch and record steps B
        // 8 - abs(A -B)/2 is the backlash in steps
        // Loop steps 3 to 8 for autoBacklashMaxCount and average the result

        this->_performHomeRotator( true ); // 1 -  home to zero for starting position
        this->updateMotorTemperature();

        // 2 - Move to limit switch
        this->stepper->setSpeedInHz(lroundf(fineHomingSpeed)); 
        this->stepper->setAcceleration(lroundf(fineHomingAcceleration));
        this->stepper->applySpeedAcceleration();
           
        if (!this->_homeToTarget(this->_rotatorStepsPerRotation/4L, false)) {
            LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during auto backlash Step 2");
            this->_restorePostCalibrating();
            this->_rotatorCalibrating = false; // Reset calibration flag
            return;
        }

        while (autoBacklashCount <= autoBacklashMaxCount)
        {
            // 3 - move out 4 degrees in steps
            this->_homeToTarget(-1L * autoBacklashDirection * fourDegreesInSteps, true);
            this->updateMotorTemperature();

            // 4 - move into 2 degrees in steps
            this->_homeToTarget( autoBacklashDirection * twoDegreesInSteps, true);
            this->updateMotorTemperature();
            
            // 5 - move to the limit switch and record steps A
            if (!this->_homeToTarget(autoBacklashDirection * this->_rotatorStepsPerRotation/4L, false)) {
                LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during auto backlash Step 5");
                this->_restorePostCalibrating();
                this->_rotatorCalibrating = false; // Reset calibration flag
                return;
            }
            this->updateMotorTemperature();

            autoBacklashA = this->stepper->getCurrentPosition();
            LOG_DEBUG("_performHomeRotator", "Calibration mode: autoBacklashA: " << autoBacklashA);

            // 6 - move out to 2 degrees in steps (same as before)
            this->_homeToTarget( -1L * autoBacklashDirection * twoDegreesInSteps, true);
            this->updateMotorTemperature();

            // 7 - move to the limit switch and record steps B
            if (!this->_homeToTarget( autoBacklashDirection * this->_rotatorStepsPerRotation/4L, false)) {
                LOG_ERROR("_performHomeRotator", "Limit switch was not triggered during auto backlash Step 5");
                this->_restorePostCalibrating();
                this->_rotatorCalibrating = false; // Reset calibration flag
                return;
            }
            this->updateMotorTemperature();

            autoBacklashB = this->stepper->getCurrentPosition();
            LOG_DEBUG("_performHomeRotator", "Calibration mode: autoBacklashB: " << autoBacklashB);

            // 8 - abs(A -B)/2 is the backlash in steps
            autoBacklashValue = autoBacklashValue + (abs((float)autoBacklashA - (float)autoBacklashB)/2.0F);
            
            LOG_ALERT("_performHomeRotator", "Calibration mode: Auto Backlash round: " << autoBacklashCount << " abs(A/B)/2 abs(" << autoBacklashA << " - " <<
                autoBacklashB << ")/2 = " << (abs(autoBacklashA - autoBacklashB)/2));
            autoBacklashCount++;
        }
        
        calibrationAutoBacklash = (int)roundf(autoBacklashValue/(float)autoBacklashMaxCount);
        LOG_ALERT("_performHomeRotator", "Calibration mode: Auto Backlash final: " << calibrationAutoBacklash);
        
        this->stepper->setSpeedInHz(lroundf(speedInStepsPerSecond)); 
        this->stepper->setAcceleration(lroundf(accelerationInStepsPerSecond));
        this->stepper->applySpeedAcceleration();

        // Move back out for the 360 degree calibration
        this->_homeToTarget(-1L * autoBacklashDirection * zeroOffset, true);

        // Calibrate 360 degree rotation steps
        // 1 - home forward to zero to start (mswitch - zeroOffset = home)
        // 2 - Move forward 330 degrees and record position (stepTracker)
        // 3 - Home forward to zero again. (mswitch - zeroOffset = home)
        // 4 - 1st calibration (calibration1Steps) = 330 degree steps (stepTracker) + MSwitch steps (_rotatorRawStepsToHome) - zeroOffset
        // 5 - Set up for 2nd round in reverse direction
        //     - move forward 30 degrees past the microswitch 
        //     - set reverse direction
        //     - set homing to same direction
        // 6 - repeat 1 thru 4 to calculate 2nd calibration
        // 7- Take the average of the two calibrations and set the rotatorStepAdjustment based on it

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 1 - First homing to zero position.");
        
        this->_performHomeRotator( true ); // Call _performHomeRotator() to perform initial homing for known state;
        this->updateMotorTemperature();

        // Temporarily set mode to Calibration to move around 330 degrees.
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 2 - Move forward past limit switch to 330 degrees.");

        this->_homeToTarget(this->_calculateTargetPositionInSteps(330.0F), true);
        this->updateMotorTemperature();
        stepTracker = this->stepper->getCurrentPosition();

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 2 - Now at " << stepTracker << " steps, moving back to limit switch to determine offset.");
        this->_performHomeRotator( true );
        this->updateMotorTemperature();
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 3 - After second homing, starting steps(a): " << stepTracker);
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 3 - After second homing, steps to home(b): " << String(this->_rotatorRawStepsToHome));
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 3 - After second homing, zero offset(c): " << zeroOffset);
        calibration1Steps = stepTracker + this->_rotatorRawStepsToHome - zeroOffset;

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 4 - After second homing, final config steps a + b - c = " << calibration1Steps);
        LOG_ALERT("_performHomeRotator", "Calibration mode: Forward 360 degree calibration: " << calibration1Steps << " steps.");
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 5a - move to 30 past limit switch before setting 2nd stage parameters.");
        this->_homeToTarget(this->_calculateTargetPositionInSteps(30.0F), true);

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-1 Step 5b - Set to Reverse direction for 2nd configuration round.");
        this->setRotatorReverse( ROTATOR_REVERSE_REVERSE, true ); 
        this->setRotatorHomingDirection( ROTATOR_HOMING_SAME_DIRECTION, true);
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 1 - First homing to zero position.");
        
        this->_performHomeRotator( true ); // Call _performHomeRotator() to perform initial homing for known state;
        this->updateMotorTemperature();

        // Temporarily set mode to Calibration to move around 330 degrees.
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 2 - Move forward past limit switch to 330 degrees.");

        this->_homeToTarget(this->_calculateTargetPositionInSteps(330.0F), true);
        this->updateMotorTemperature();
        stepTracker = this->stepper->getCurrentPosition();

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 3 - Now at " << stepTracker << " steps, moving back to limit switch to determine offset.");
        
        this->_performHomeRotator( true );
        this->updateMotorTemperature();
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 3 - After second homing, starting steps(a): " << stepTracker);
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 3 - After second homing, steps to home(b): " << this->_rotatorRawStepsToHome);
        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 3 - After second homing, zero offset(c): " << zeroOffset);
        calibration2Steps = stepTracker + this->_rotatorRawStepsToHome - zeroOffset;
        calibrationStepAdjustment = ((calibration1Steps + calibration2Steps)/2L) - this->_rotatorStepsPerRotation;

        LOG_DEBUG("_performHomeRotator", "Calibration mode: 360-2 Step 4 - After second homing, final config steps a + b - c = " << calibration2Steps);
        LOG_ALERT("_performHomeRotator", "Calibration mode: Reverse 360 degree calibration: " << calibration2Steps << " steps.");
        LOG_ALERT("_performHomeRotator", "Calibration mode: Final calibration Rotator Step Adjustment = " << calibrationStepAdjustment << " steps.");
        LOG_ALERT("_performHomeRotator", "Calibration mode: Final calibration Error = " << abs(calibration1Steps - calibration2Steps)/2L << " steps.");
        
        this->_restorePostCalibrating();
        this->setRotatorStepAdjustment(calibrationStepAdjustment, true);
        this->setRotatorBacklash(calibrationAutoBacklash, true);
        this->setRotatorMode(CCAA_ROTATOR_MODE_CALIBRATION, true);

        this->_rotatorCalibrating = false;
        
    } 
}

float CCAARotator::getRotatorAbsolutePosition( bool force )
{
    if (!this->isRotatorReady() && !force) {
        LOG_ERROR("getRotatorAbsolutePosition", rotatorIsBusy);
        return 0.0F;
    } else {
        float absolutePosition = this->_stepsToDegrees(this->stepper->getCurrentPosition());
        if (absolutePosition < 0.0F) {
            absolutePosition += 360.0F;
        } else if (absolutePosition >= 360.0F) {
            absolutePosition -= 360.0F;
        }
        LOG_DEBUG("getRotatorAbsolutePosition", "Current absolute position: " << absolutePosition << " degrees");
        return absolutePosition;
    }
}

void CCAARotator::setRotatorAbsolutePosition(float position, bool force )
{
    if (!this->_rotatorEnabled)
    {
        this->_rotatorAbsolutePosition = position;
        return;
    }
    if (this->isRotatorBusy() && !force)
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
        LOG_DEBUG("setRotatorAbsolutePosition", "Move to absolute position: " << position << " degrees (" << targetSteps << " steps)");
        this->_performRotationTo(targetSteps);
        this->_lastMoveToPosition = this->_calculateCurrentPositionInDegrees( targetSteps );
    } else {
        // Set the absolute position offset
        long positionInSteps = this->_degreesToSteps(position);
        theRotator->stepper->setCurrentPosition(positionInSteps);
        this->_rotatorAbsolutePositionOffset = this->_degreesToSteps(this->_stepsToDegrees(positionInSteps) - this->_rotatorPosition);
        LOG_DEBUG("setRotatorAbsolutePosition", "Absolute position set to: " << position << " degrees (" << positionInSteps << " steps)");
    }
}

float CCAARotator::getRotatorAbsoluteOffset() {
    return this->_stepsToDegrees(this->_rotatorAbsolutePositionOffset);
}

long CCAARotator::getRotatorRawStepsPosition()
{
    long rawSteps = 0L;
    if (!this->isRotatorReady())
    {
        LOG_ERROR("getRotatorRawStepsPosition", "Rotator is not ready");
    } else {
        rawSteps = this->stepper->getCurrentPosition();

        if (rawSteps < 0 ) {
        rawSteps += this->_rotatorStepsPerRotation;
        } else if ( rawSteps >= this->_rotatorStepsPerRotation) {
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
    long ActiveMidPointInSteps = this->_degreesToSteps(this->_rotatorWrapPosition) + (this->_rotatorStepsPerRotation/2L);
    long activeStartSteps = ActiveMidPointInSteps - wrapAngleInSteps;
    long activeEndSteps = ActiveMidPointInSteps + wrapAngleInSteps;
    long currentPosition;

    if (this->_rotatorEnabled) {
        currentPosition = this->stepper->getCurrentPosition();
    } else {
        currentPosition = this->_degreesToSteps(this->_rotatorAbsolutePosition);
    }
    
    LOG_DEBUG("_calculateActiveZone", "wrapAngleInSteps: " << wrapAngleInSteps << " ActiveMidPointInSteps: " << ActiveMidPointInSteps << 
                " activeStartSteps: " << activeStartSteps << " activeEndSteps: " << activeEndSteps << " currentPosition: " << currentPosition);

    if (activeStartSteps < 0) {
        activeStartSteps += this->_rotatorStepsPerRotation;
    } else if (activeStartSteps >= this->_rotatorStepsPerRotation) {
        activeStartSteps -= this->_rotatorStepsPerRotation;
    }
    if (activeEndSteps < 0) {
        activeEndSteps += this->_rotatorStepsPerRotation;
    } else if (activeEndSteps >= this->_rotatorStepsPerRotation) {
        activeEndSteps -= this->_rotatorStepsPerRotation;
    }

    if ((wrapAngleInSteps* 2L) > this->_rotatorStepsPerRotation) {
        long temp = activeStartSteps;
        activeStartSteps = activeEndSteps;  
        activeEndSteps = temp;
    }

    if (this->_rotatorActiveDegrees > 360.0F) {
        // Make sure wrap zone does not include home position (0L)
        // test active degrees based on area greater than 360 and start/end points swapped
        long testActiveDegrees = 720.0F - this->_rotatorActiveDegrees;
        if (!this->_testPositionInActiveZone(0L, activeStartSteps, this->_degreesToSteps(testActiveDegrees)))
        {
            LOG_ERROR("_calculateActiveZone", "Home position is inside the wrap zone: " 
                        << activeStartSteps << " to " << activeEndSteps << " steps");
            return false;
        }

    } else {
        // Make sure neither the current or home position is outside the active zone
        if ((!this->_testPositionInActiveZone(currentPosition, activeStartSteps, this->_degreesToSteps(this->_rotatorActiveDegrees))) 
            || (!this->_testPositionInActiveZone(0L, activeStartSteps, this->_degreesToSteps(this->_rotatorActiveDegrees)))) {
            LOG_ERROR("_calculateActiveZone", "Current position: " << currentPosition << " steps or Home position is outside the active zone: " 
                        << activeStartSteps << " to " << activeEndSteps << " steps");
            return false;
        }
    }
    LOG_DEBUG("_calculateActiveZone", "Active zone calculated: " << activeStartSteps << " to " << activeEndSteps << " steps");
    this->_rotatorActiveZoneStart = activeStartSteps;
    this->_rotatorActiveZoneEnd = activeEndSteps;

    return true;
}

// Return true if position is within the active zone
bool CCAARotator::_testPositionInActiveZone(long position, long zoneStart, long zoneSize)
{
    LOG_DEBUG("_testPositionInActiveZone", "Position: " << position << " Start: " << zoneStart << " Size: " << zoneSize);
    if ((zoneSize >= this->_rotatorStepsPerRotation) || (this->_rotatorMode == CCAA_ROTATOR_MODE_CALIBRATION)) {
        return true; // Entire rotation is active
    } else {
        long zoneEnd = zoneStart + zoneSize;
        if (zoneEnd > this->_rotatorStepsPerRotation) {
            zoneEnd -= this->_rotatorStepsPerRotation;
        }
        if (zoneStart < zoneEnd) {
            if ((position < zoneStart) || (position > zoneEnd)) {
                return false; // Position is outside the zone
            }
        } else if ((position < zoneStart) && (position > zoneEnd)) {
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

void CCAARotator::setRotatorStepAdjustment(long steps, bool force)
{
    if (this->isRotatorBusy() && !force)
    {
        LOG_ERROR("setRotatorStepAdjustment", rotatorIsBusy);
        return;
    }

    this->_rotatorStepAdjustment = steps;
    LOG_DEBUG("setRotatorStepAdjustment", "Rotator step adjustment set to: " << steps);

    if (this->_rotatorEnabled)
    {
        this->_calculateAndSetMechanics();
        this->setRotatorWrapPosition(this->_rotatorWrapPosition, force);
        this->setRotatorSpeed(this->_rotatorSpeed, force);
        this->setRotatorAcceleration(this->_rotatorAcceleration, force);
    }
}

void CCAARotator::_calculateAndSetMechanics()
{
    float motorStepsPerRotation = (float)this->_motorStepsPerRotation * (float)this->_microSteps;
    // Gear Ratio
    this->_gearRatio = (float)this->_rotatorGearTeethCount / (float)this->_motorGearTeethCount;
    LOG_DEBUG("_calculateAndSetMechanics", "Gear Ratio: " << String(this->_gearRatio));
    // Recalculate the rotator steps per rotation based on the new gear ratio   
    this->_rotatorStepsPerRotation = lroundf(motorStepsPerRotation * this->_gearRatio) + this->_rotatorStepAdjustment;
    LOG_DEBUG("_calculateAndSetMechanics", "Rotator Steps per Rotation: " << String(this->_rotatorStepsPerRotation));
    // Recalculate the steps per degree of the rotator
    this->_rotatorStepsPerDegree = ((motorStepsPerRotation * this->_gearRatio) + (float)(this->_rotatorStepAdjustment)) / 360.0F;
    this->_rotatorDegreesPerStep = 360.0 / (double)((motorStepsPerRotation * this->_gearRatio) + (float)(this->_rotatorStepAdjustment)); 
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

void CCAARotator::setRotatorHomingDirection(int direction, bool force) 
{
    if (this->isRotatorBusy() && !force) {
        LOG_ERROR("setRotatorHomingDirection", rotatorIsBusy);
        return;
    }
    // 0 = Direction same as rotator direction, 1 = Direction opposite to rotator direction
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
    LOG_DEBUG("setRotatorActiveDegrees", "Rotator active degrees set to: " << degrees << " degrees");

    if (this->_rotatorEnabled)
    {
        if (!this->_calculateActiveZone()) 
        {
            LOG_ERROR("setRotatorActiveDegrees", "Active zone calculation failed with active degrees: " << degrees);
            this->_rotatorActiveDegrees = previousActiveDegrees;
        }
    }
}

void CCAARotator::setRotatorMode(CCAA_ROTATOR_MODE mode, bool force )
{
    if (mode != CCAA_ROTATOR_MODE_OPERATING && mode != CCAA_ROTATOR_MODE_CALIBRATION) {
        LOG_ERROR("setRotatorMode", invalidValue << (int)mode);
        return;
    }

    if (this->isRotatorBusy() && !force) {
        LOG_ERROR("setRotatorMode", rotatorIsBusy);
        return;
    }

    this->_rotatorMode = mode;
    LOG_DEBUG("setRotatorMode", "Rotator mode set to: " << (mode == CCAA_ROTATOR_MODE_OPERATING ? "Operating" : "Calibration"));
}

void CCAARotator::setDisableOnStatusError(int setting)
{
    if ((setting < 0) || (setting > 1))
    {
        LOG_ERROR("setDisableOnStatusError", invalidValue << setting);
        return;
    }

    this->_rotatorDisableOnStatusError = setting;
    LOG_DEBUG("setDisableOnStatusError", "Disable on TMC2209 status error: " << setting);
}