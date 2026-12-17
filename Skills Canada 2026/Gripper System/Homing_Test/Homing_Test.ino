/*

This program is meant to home the stepper motor using a imit switch.

*/

#include <AccelStepper.h>

#define dir 5
#define steps 2
#define en 8
#define limit_switch 9

AccelStepper stepper(AccelStepper::DRIVER, steps, dir);

void setup() {
  // put your setup code here, to run once:
  pinMode(en, OUTPUT);   // Enable pin set to output
  digitalWrite(en, LOW); // Enable motor driver
  pinMode(limit_switch, INPUT_PULLUP);

  stepper.setMaxSpeed(20000);      // Max steps per second
  stepper.setAcceleration(10000);   // Steps per second squared

  Serial.begin(115200);
  stepper.moveTo(-80000);
  while (digitalRead(limit_switch) == 1){
    stepper.run();
  }
  Serial.println("X Limit Switch Pressed");
  stepper.setCurrentPosition(0); 
  Serial.println("Homing Complete");
}

void loop() {
  stepper.moveTo(200);
  while(stepper.distanceToGo() != 0){
    stepper.run();
  }
  delay(500);
  stepper.moveTo(1800);
  while(stepper.distanceToGo() != 0){
    stepper.run();
  }
  delay(500);
  stepper.moveTo(50);
  stepper.runToPosition();
  delay(500);
}

def 
