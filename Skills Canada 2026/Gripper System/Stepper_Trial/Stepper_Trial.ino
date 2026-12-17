/*

This program will use the AccelStepper library to run a basic test on the stepper motor.

*/

#include <AccelStepper.h>

#define dir 5
#define steps 2
#define en 8

AccelStepper stepper(AccelStepper::DRIVER, steps, dir);

void setup() {
  // put your setup code here, to run once:
  pinMode(en, OUTPUT);   // Enable pin set to output
  digitalWrite(en, LOW); // Enable motor driver

  stepper.setMaxSpeed(600);      // Max steps per second
  stepper.setAcceleration(500);   // Steps per second squared

  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  stepper.moveTo(800);
  while (stepper.distanceToGo() != 0) {
    stepper.run();
  }
  delay(1000);
  // Move to 0 steps
  stepper.moveTo(0);
  while (stepper.distanceToGo() != 0) {
    stepper.run();
  }
  delay(1000);
}
