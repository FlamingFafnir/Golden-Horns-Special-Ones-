/*
This Program is commented and documented version of a combination of my previous codes. It is meant to be a base code for my future codes.
*/

#include <AccelStepper.h> //Include the AccelStepper Library
#include <Servo.h>        //Include the Servo Library
#include <IBusBM.h>       //Include the IBUSBM Library

// Define all the Pins to be used in the program:
#define dir 5           //Direction - Pin 5
#define steps 2         //Steps - Pin 2
#define en 8            //Enable Motor - Pin 8
#define limit_switch 9  //Limint Switch - Pin 9
#define gripperservo 14      //Servo - Pin 14

Servo gripper;  //Instantiate the 'gripper' object.

//Servo Spots
int gripperopen = 100;
int gripperclose = 65;
int grippermin  = 47;
int grippermax = 130;

AccelStepper stepper(AccelStepper::DRIVER, steps, dir); //Instantiate the 'stepper' object.

//Stepper Spots
int stepperup = 500;
int stepperdown = 1850;
int steppertopmost  = 100;
int stepperbottommost = 2200;

IBusBM IBus;    //Instantiate the IBus object.

void setup() {
  // Pin Setup:
  pinMode(en, OUTPUT);   // Enable pin set to output
  digitalWrite(en, LOW); // Enable motor driver
  pinMode(limit_switch, INPUT_PULLUP);  // Limit Switch set to Input.
  
  // Gripper Setup
  gripper.attach(gripperservo);  //Set gripper to Pin 14
  
  // Stepper Setup:
  stepper.setMaxSpeed(20000);      // Max steps per second
  stepper.setAcceleration(10000);   // Steps per second squared

  // Initiate Serial Monitor and IBUS:
  Serial.begin(115200);
  IBus.begin(Serial1); 

  // Homing Function
  go_home();
}

void loop() {
  // Move the stepper up and down and make the gripper open and close:
  Serial.print(IBus.readChannel(5));
  Serial.println();
  if (IBus.readChannel(4) == 1000){
    movestepperup();
  }
  else {
    movestepperdown();
  }
  if (IBus.readChannel(5) == 1000){
    movegripperopen();
  }
  else {
    movegripperclose();
  }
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

void movestepperup(){
  stepper.moveTo(stepperup);
  if (stepper.distanceToGo() != 0){
    stepper.runToPosition();
  }
}

void movestepperdown(){
  stepper.moveTo(stepperdown);
  if (stepper.distanceToGo() != 0){
    stepper.runToPosition();
  }
}

void movegripperopen(){
  gripper.write(gripperopen);
}

void movegripperclose(){
  gripper.write(gripperclose);
}
