/*
This Program is commented and documented version of a combination of my previous codes. It is meant to be a base code for my future codes.
*/

#include <AccelStepper.h> //Include the AccelStepper Library
#include <Servo.h>        //Include the Servo Library

// Define all the Pins to be used in the program:
#define dir 5           //Direction - Pin 5
#define steps 2         //Steps - Pin 2
#define en 8            //Enable Motor - Pin 8
#define limit_switch 9  //Limint Switch - Pin 9
#define gripperservo 14      //Servo - Pin 14

Servo gripper;  //Initiate the 'gripper' object.

//Servo Spots
int gripperopen = 100;
int gripperclose = 65;
int grippermin  = 47;
int grippermax = 130;

AccelStepper stepper(AccelStepper::DRIVER, steps, dir); //Initiates the 'stepper' object.

//Stepper Spots
int stepperup = 500;
int stepperdown = 1600;
int steppertopmost  = 100;
int stepperbottommost = 1600;

void setup() {
  // Pin Setup:
  pinMode(en, OUTPUT);   // Enable pin set to output
  digitalWrite(en, LOW); // Enable motor driver
  pinMode(limit_switch, INPUT_PULLUP);  // Limit Switch set to Input.
  
  // Gripper Setup
  gripper.attach(gripperservo);  //Set gripper to Pin 14
  
  // Stepper Setup:
  stepper.setMaxSpeed(2000);      // Max steps per second
  stepper.setAcceleration(1000);   // Steps per second squared

  // Initiate Serial Monitor:
  Serial.begin(115200);

  // Homing Function
  go_home();
}

void loop() {
  // Move the stepper up and down to findthe correct spots:
  stepper.moveTo(steppertopmost);
  stepper.runToPosition();
  delay(1000);
  stepper.moveTo(stepperup);
  stepper.runToPosition();
  delay(1000);
  stepper.moveTo(stepperdown);
  stepper.runToPosition();
  delay(1000);
  stepper.moveTo(stepperbottommost);
  stepper.runToPosition();
  delay(1000);
}

void go_home(){
  /* Sets the target to a large negative value and moves the stepper until the 
  limit switch is pressed and sets that position as 0. */
  stepper.moveTo(-80000);
  while (digitalRead(limit_switch) == 1){
    stepper.run();
  }
  stepper.setCurrentPosition(0); 
  Serial.println("Homing Complete");
}
