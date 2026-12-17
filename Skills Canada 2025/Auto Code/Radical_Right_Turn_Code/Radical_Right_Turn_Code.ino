 #include <PRIZM.h>
 PRIZM prizm;

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 1;

int leftSensor;
int middleSensor;
int rightSensor;

int maxspeed = 20;
int curvespeed = 52;
int maxreverse = -20;
int stopspeed = 125;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  prizm.PrizmBegin();
  prizm.setMotorInvert(1,1);
}

void loop() {
  // put your main code here, to run repeatedly:

  unsigned currentTime = millis();

  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }

    if (middleSensor == 0 && rightSensor == 0) {
    right();
  } else if (middleSensor == 1 && rightSensor == 0) {
    stop();
  } else if (middleSensor == 0 && rightSensor == 1) {
    
  } else if (middleSensor == 1 && rightSensor == 1) {
    right();
  }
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

void right() {
  prizm.setMotorPowers(maxspeed,maxreverse);
}

void curveright() {
  prizm.setMotorPowers(curvespeed,maxspeed);
}

void rightturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(50,-50);
  delay(548);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
  prizm.setMotorPowers(curvespeed,maxspeed);
}

void left() {
  prizm.setMotorPowers(maxreverse,maxspeed);
}

void curveleft() {
  prizm.setMotorPowers(maxspeed,curvespeed);
}

void leftturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(-50,50);
  delay(548);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
  prizm.setMotorPowers(maxspeed,curvespeed);
}
