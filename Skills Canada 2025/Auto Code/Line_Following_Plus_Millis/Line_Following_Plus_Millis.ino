 #include <PRIZM.h>
 PRIZM prizm;

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 1;

int middleSensor;
int rightSensor;

int maxspeed = 50;
int curvespeed = -15;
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

  unsigned currentTime = millis();

  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }

    if (middleSensor == 0 && rightSensor == 0) {
    
  } else if (middleSensor == 1 && rightSensor == 0) {
    curveleft();
  } else if (middleSensor == 0 && rightSensor == 1) {
    curveright();
  } else if (middleSensor == 1 && rightSensor == 1) {
    rightturn();
  }
}

void readSensors() {
  middleSensor= prizm.readLineSensor(3);
  rightSensor= prizm.readLineSensor(4);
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
  prizm.setMotorPowers(maxspeed,curvespeed);
}

void rightturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(50,-50);
  delay(550);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
  prizm.setMotorPowers(curvespeed,maxspeed);
}

void left() {
  prizm.setMotorPowers(maxreverse,maxspeed);
}

void curveleft() {
  prizm.setMotorPowers(curvespeed,maxspeed);
}

void leftturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(-50,50);
  delay(550);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
  prizm.setMotorPowers(maxspeed,curvespeed);
}
