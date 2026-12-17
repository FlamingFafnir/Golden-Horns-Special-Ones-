 #include <PRIZM.h>
 PRIZM prizm;

int leftSensor;
int middleSensor;
int rightSensor;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  prizm.PrizmBegin();
  prizm.setMotorInvert(1,1);
}

void loop() {
  // put your main code here, to run repeatedly:
  //readSensors();
  forward();
  //delay(3000);
  //reverse();
  //stop();
  //left();
  //right();
  //delay(5000);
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
  prizm.setMotorPowers(80,80);
}
void reverse() {
  prizm.setMotorPowers(-70,-70);
}

void stop() {
  prizm.setMotorPowers(125,125);
}

void right() {
  prizm.setMotorPowers(70,-70);
}

void left() {
  prizm.setMotorPowers(-70,70);
}
