/*
This Program is commented and documented version of a combination of my previous codes. It is meant to be a base code for my future codes.
*/

#include <AccelStepper.h> //Include the AccelStepper Library
#include <Servo.h>        //Include the Servo Library

// Define all the Pins to be used in the program:
#define dir 5           //Direction - Pin 5
#define steps 2         //Steps - Pin 2
#define en 8            //Enable Motor - Pin 8
#define limit_switch 9  //Limit Switch - Pin 9
#define gripperservo 14      //Servo - Pin 14

Servo gripper;  //Initiate the 'gripper' object.

//Gripper Spots
int gripperopen = 100;
int gripperclose = 65;
int grippermin  = 60;
int grippermax = 120;

AccelStepper stepper(AccelStepper::DRIVER, steps, dir); //Initiates the 'stepper' object.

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
  //go_home();
}

void loop() {
  // Make the Servo move to the correct positions:
  gripper.write(grippermin);
  delay(1500);
  gripper.write(gripperclose);
  delay(1500);
  gripper.write(gripperopen);
  delay(1500);
  gripper.write(grippermax);
  delay(1500);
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
