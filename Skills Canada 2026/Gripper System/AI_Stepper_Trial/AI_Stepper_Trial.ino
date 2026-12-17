#include <AccelStepper.h>

// RAMPS 1.4/1.6 Pin Definitions for X-Axis
#define X_STEP_PIN         54
#define X_DIR_PIN          55
#define X_ENABLE_PIN       38

// Define stepper interface type (1 = Driver with Step and Dir pins)
AccelStepper stepperX(AccelStepper::DRIVER, X_STEP_PIN, X_DIR_PIN);

void setup() {
  // The Enable Pin must be set to OUTPUT and written LOW to power the motor
  pinMode(X_ENABLE_PIN, OUTPUT);
  digitalWrite(X_ENABLE_PIN, LOW); 

  // Configure movement profiles
  stepperX.setMaxSpeed(800);      // Max steps per second
  stepperX.setAcceleration(400);   // Acceleration rate
  
  // Set initial target position (e.g., 200 steps forward)
  stepperX.moveTo(20);            
}

void loop() {
  // If the motor reaches the target position, flip to the opposite direction
  if (stepperX.distanceToGo() == 0) {
    stepperX.moveTo(-stepperX.currentPosition());
  }
  
  // Constantly processes steps (must run as fast as possible in loop)
  stepperX.run();
}
