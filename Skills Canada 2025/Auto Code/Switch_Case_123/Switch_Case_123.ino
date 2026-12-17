 #include <PRIZM.h>
 PRIZM prizm;

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 1;

int middleSensor;
int rightSensor;

int x;
int distancefront;
int distanceside;

int topspot = 0;
int bottomspot = 100;
int gripopen = 130;
int gripclose = 90;

int maxspeed = 50;
int curvespeed1 = -30;
int curvespeed2 = 125;
int maxreverse = -50;
int stopspeed = 125;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  prizm.PrizmBegin();
  prizm.setMotorInvert(2,1);
  prizm.setServoSpeed(1,25);  // set servo 1 speed to 25%
  prizm.setServoPosition(1,topspot);
  prizm.setServoPosition(2,gripopen);
  x = 1;
}

void loop() {
  // put your main code here, to run repeatedly:

  unsigned currentTime = millis();

  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }

  switch (x) {
    case 1:
      if (middleSensor == 0 && rightSensor == 0) {
        curveright1();
      } else if (middleSensor == 1 && rightSensor == 0) {
        curveleft1();
      } else if (middleSensor == 0 && rightSensor == 1) {
        //nothing
      } else if (middleSensor == 1 && rightSensor == 1) {
        rightturn();
        x = 2;
      }
      break;
    case 2:
      if (middleSensor == 0 && rightSensor == 0) {
        curveright2();
      } else if (middleSensor == 1 && rightSensor == 0) {
        curveleft2();
      } else if (middleSensor == 0 && rightSensor == 1) {
        //nothing
      } else if (middleSensor == 1 && rightSensor == 1) {
          prizm.resetEncoders();
          prizm.setMotorTarget(1,360,2277);
          prizm.setMotorTarget(2,360,2277);
          delay(2000);
          prizm.setMotorPowers(-50,50);
          delay(575);
          prizm.setMotorPowers(stopspeed,stopspeed);
          delay(500);
          x = 3;
      } 
      break;
     case 3:
      stop();
      prizm.resetEncoders();
      prizm.setMotorTarget(1,360,-1010);
      prizm.setMotorTarget(2,360,-1010);
      delay(100);
      prizm.setServoPosition(1,bottomspot);
      delay(2000);
      prizm.setServoPosition(2,gripclose);
      delay(500);
      prizm.setServoPosition(1,topspot);
      delay(500);
      prizm.setMotorPowers(-50,50);
      delay(1200);
      prizm.setMotorPowers(stopspeed,stopspeed);
      delay(500);
      x = 4;
      break;
    /*case 4:
      if (distancefront > 50){
        if (middleSensor == 0 && rightSensor == 0) {
          curveright2();
        } else if (middleSensor == 1 && rightSensor == 0) {
          curveleft2();
        }
      }   else {
        leftturn();
      }
      break;*/

      default:
        stop();
        break;
  }

}

void readSensors() {
  middleSensor= prizm.readLineSensor(3);
  rightSensor= prizm.readLineSensor(4);
  distancefront= prizm.readSonicSensorCM(1);
  Serial.print("D : ");
  Serial.print(distancefront);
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

void curveright1() {
  prizm.setMotorPowers(curvespeed2,maxspeed);
}

void curveright2() {
  prizm.setMotorPowers(curvespeed2,maxspeed);
}

void rightturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(-50,50);
  delay(575);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
}

void left() {
  prizm.setMotorPowers(maxreverse,maxspeed);
}

void curveleft1() {
  prizm.setMotorPowers(maxspeed,curvespeed1);
}

void curveleft2() {
  prizm.setMotorPowers(maxspeed,curvespeed2);
}

void leftturn() {
  prizm.resetEncoders();
  prizm.setMotorTarget(1,360,2277);
  prizm.setMotorTarget(2,360,2277);
  delay(2000);
  prizm.setMotorPowers(50,-50);
  delay(600);
  prizm.setMotorPowers(stopspeed,stopspeed);
  delay(500);
}
