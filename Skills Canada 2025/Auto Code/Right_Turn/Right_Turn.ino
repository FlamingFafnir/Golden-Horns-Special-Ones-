 #include <PRIZM.h>
 PRIZM prizm;

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 1;

int leftSensor;
int middleSensor;
int rightSensor;

int maxspeed = 50;
int curvespeed = 42;
int maxreverse = -50;
int stopspeed = 125;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  prizm.PrizmBegin();
  prizm.setMotorInvert(1,1);
}

void loop() {
  // put your main code here, to run repeatedly:

  /*unsigned currentTime = millis();

  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }*/

  prizm.setServoPosition(1,0);
  delay(500);
  //rightturn();
  rightturnonly();
  delay(3000);

  //setmotortargets();

}

void readSensors() {
  leftSensor= prizm.readLineSensor(2);
  middleSensor= prizm.readLineSensor(3);
  rightSensor= prizm.readLineSensor(4);
  Serial.print("L : ");
  Serial.print(leftSensor);
  Serial.print(" | M : ");
  Serial.print(middleSensor);
  Serial.print(" | R : ");
  Serial.println(rightSensor);
}

void forward() {
  prizm.setMotorPowers(maxspeed,maxspeed);
}
void reverse() {
  prizm.setMotorPowers(maxreverse,maxreverse);
}

void stop() {
  prizm.setMotorPowers(stopspeed,stopspeed);
}

void rightturn() {
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(3000);
  prizm.setMotorPowers(maxspeed,maxreverse);
  delay(548);
  prizm.setMotorPowers(stopspeed,stopspeed);
  prizm.resetEncoders();
}

void rightturnonly() {
  prizm.setMotorPowers(maxspeed,maxreverse);
  delay(625);
  prizm.setMotorPowers(stopspeed,stopspeed);
}

void left() {
  prizm.setMotorPowers(maxreverse,maxspeed);
}

void curveleft() {
  prizm.setMotorPowers(maxspeed,curvespeed);
}
