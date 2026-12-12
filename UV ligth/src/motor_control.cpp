#include "motor_control.h"
#include "config.h"
#include <FastAccelStepper.h>

FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper *stepper = NULL;

uint32_t currentSpeed = DEFAULT_SPEED_HZ;

void motorInit() {
    Serial.println("Initializing motor 17HE15-1504S...");
    
    pinMode(MOTOR_EN_PIN, OUTPUT);
    digitalWrite(MOTOR_EN_PIN, LOW);  // Enable driver
    
    engine.init();
    stepper = engine.stepperConnectToPin(MOTOR_STEP_PIN);
    
    if (stepper) {
        stepper->setDirectionPin(MOTOR_DIR_PIN);
        stepper->setEnablePin(MOTOR_EN_PIN);
        stepper->setAutoEnable(true);
        
        stepper->setSpeedInHz(currentSpeed);
        stepper->setAcceleration(ACCELERATION_HZ);
       
        // Настройки под 17HE15-1504S
        stepper->setSpeedInHz(currentSpeed);
        stepper->setAcceleration(ACCELERATION_HZ);
        
        // Для плавности на малых скоростях
        stepper->setDelayToDisable(50);  // мс
        stepper->setDelayToEnable(50);   // мс

        Serial.println("Motor initialized successfully");
        Serial.printf("Max speed: %d Hz, Acceleration: %d Hz/s²\n",MAX_SPEED_HZ, ACCELERATION_HZ);
    } 
    else {
        Serial.println("ERROR: Failed to initialize motor!");

         }
}

void motorMoveSteps(long steps, uint32_t speedHz) {
    if (!stepper) return;
    
    if (speedHz > MAX_SPEED_HZ)
    {
        Serial.printf("Warning: Speed %lu Hz exceeds max %d Hz, limiting\n", speedHz, MAX_SPEED_HZ);
        speedHz = MAX_SPEED_HZ;
    }
    
    motorSetSpeed(speedHz);
    stepper->move(steps);
    Serial.printf("Moving %ld steps at %lu Hz\n", steps, speedHz);
}

void motorMoveForward(uint32_t speedHz) {
    if (!stepper) return;
    
    motorSetSpeed(speedHz);
    stepper->runForward();
    Serial.printf("Moving forward at %lu Hz\n", speedHz);
}

void motorMoveBackward(uint32_t speedHz) {
    if (!stepper) return;
    
    motorSetSpeed(speedHz);
    stepper->runBackward();
    Serial.printf("Moving backward at %lu Hz\n", speedHz);
}

void motorStop() {
    if (!stepper) return;
    
    stepper->forceStop();
    Serial.println("Motor stopped");
}

bool motorIsRunning() {
    if (!stepper) return false;
    return stepper->isRunning();
}

long motorGetCurrentPosition() {
    if (!stepper) return 0;
    return stepper->getCurrentPosition();
}

void motorSetCurrentPosition(long pos) {
    if (!stepper) return;
    stepper->setCurrentPosition(pos);
}

void motorSetSpeed(uint32_t speedHz) {
    if (!stepper) return;
    
    if (speedHz > MAX_SPEED_HZ) speedHz = MAX_SPEED_HZ;
    if (speedHz < 100) speedHz = 100;
    
    currentSpeed = speedHz;
    stepper->setSpeedInHz(speedHz);
}

uint32_t motorGetSpeed() {
    return currentSpeed;
}