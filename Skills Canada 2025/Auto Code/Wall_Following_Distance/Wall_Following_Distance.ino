 #include <PRIZM.h>
 PRIZM prizm;

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 50;

int distance;
int distancef;
int turn;
int x;

int topspot = 0;
int bottomspot = 100;
int gripopen = 130;
int gripclose = 90;

int maxspeed = 40;
int curvespeed = 27;
int maxreverse = -50;
int stopspeed = 125;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  prizm.PrizmBegin();
  prizm.setMotorInvert(2,1);
  prizm.setServoSpeed(1,25);  // set servo 1 speed to 25%
  prizm.setServoSpeed(2,25);
  prizm.setServoPosition(1,topspot);
  prizm.setServoPosition(2,gripopen);
  turn = 0;
  x = 1;
  //delay(15000);
}

void loop() {
  // put your main code here, to run repeatedly:

  unsigned currentTime = millis();

  
  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }

  if (distance > 14 && distance < 50 ) {
    if (turn == 0) {
    rightforward();
    turn = 1;
    }
    if (distance > 15 && distance < 50 ) {
      forward();
    } 
    else if (distance > 13 && distance <= 15) {
      stop();
      leftforward();
      turn = 0;
    }
  }  else if (distance == 13) {
    forward();
  } else {
    stop();
  }
}


void readSensors() {
  distance= prizm.readSonicSensorCM(5);
  distancef= prizm.readSonicSensorCM(1);
  Serial.print("L : ");
  Serial.println(distance);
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

void rightforward() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,-300);
  prizm.setMotorTarget(2,360,300);
  delay(1000);
}

void leftforward() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,300);
  prizm.setMotorTarget(2,360,-300);
  delay(1000);
}