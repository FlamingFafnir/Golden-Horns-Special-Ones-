/* This is a revamped version of my Robotics 10 Line FOllowing code.
This code is made to use for the Ark 2.0
Dhvanit Parekh
Campbell Collegiate 
20.11.2025
*/

#define Line_Sensor_Right A3
#define Line_Sensor_Middle A2
#define Line_Sensor_Left A1
#define Direction_Right 3
#define Direction_Left 4
#define Speed_Right 5
#define Speed_Left 6

//millis() setup
unsigned long readTime = 0;
const unsigned long readInterval = 1;

int maxspeed = 180;
int stopspeed = 0;

int leftSensor;
int middleSensor;
int rightSensor;


void setup() {
  Serial.begin(9600);
  pinMode(Line_Sensor_Right, INPUT);
  pinMode(Line_Sensor_Middle, INPUT);
  pinMode(Line_Sensor_Left, INPUT);
  pinMode(Direction_Right, OUTPUT);
  pinMode(Direction_Left, OUTPUT);
  pinMode(Speed_Right, OUTPUT);
  pinMode(Speed_Left, OUTPUT);
}

void loop() {
  unsigned currentTime = millis();

  if (currentTime - readTime >= readInterval) {
    readTime = currentTime;

    readSensors();
  }
  

  if (leftSensor == 1 && middleSensor == 1 && rightSensor == 1) {
    right();
  } else if (leftSensor == 0 && middleSensor == 1 && rightSensor == 0) {
    forward();
  } else if (leftSensor == 0 && middleSensor == 0 && rightSensor == 0) {
    stop();
  } else if (leftSensor == 0 && middleSensor == 1 && rightSensor == 1) {
    right();
  } else if (leftSensor == 0 && middleSensor == 0 && rightSensor == 1) {
    right();
  } else if (leftSensor == 1 && middleSensor == 0 && rightSensor == 0) {
    left();
  } else if (leftSensor == 1 && middleSensor == 1 && rightSensor == 0) {
    left();
  } else if (leftSensor == 1 && middleSensor == 0 && rightSensor == 1) {
    forward();
  }
}

void readSensors() {
  leftSensor= digitalRead(Line_Sensor_Left);
  middleSensor= digitalRead(Line_Sensor_Middle);
  rightSensor= digitalRead(Line_Sensor_Right);
  Serial.print("L : ");
  Serial.print(leftSensor);
  Serial.print(" | M : ");
  Serial.print(middleSensor);
  Serial.print(" | R : ");
  Serial.println(rightSensor);
}

void forward() {
  digitalWrite(Direction_Right, LOW);
  analogWrite(Speed_Right, maxspeed);
  digitalWrite(Direction_Left, HIGH);
  analogWrite(Speed_Left, maxspeed);
}

void reverse() {
  digitalWrite(Direction_Right, HIGH);
  analogWrite(Speed_Right, maxspeed);
  digitalWrite(Direction_Left, LOW);
  analogWrite(Speed_Left, maxspeed);
}

void stop() {
  digitalWrite(Direction_Right, HIGH);
  analogWrite(Speed_Right, stopspeed);
  digitalWrite(Direction_Left, LOW);
  analogWrite(Speed_Left, stopspeed);
}

void right() {
  digitalWrite(Direction_Right, HIGH);
  analogWrite(Speed_Right, maxspeed);
  digitalWrite(Direction_Left, HIGH);
  analogWrite(Speed_Left, maxspeed);
}

void left() {
  digitalWrite(Direction_Right, LOW);
  analogWrite(Speed_Right, maxspeed);
  digitalWrite(Direction_Left, LOW);
  analogWrite(Speed_Left, maxspeed);
}
