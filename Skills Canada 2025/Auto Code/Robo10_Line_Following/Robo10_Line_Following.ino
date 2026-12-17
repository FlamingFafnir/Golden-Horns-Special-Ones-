/* Reading Inputs for Line Tracking Robot
Dhvanit Parekh
Campbell Collegiate 
1.5.2025
*/

#define Line_Sensor_Right A3    // Here we are defining the inputs and outputs. 
#define Line_Sensor_Middle A2   // Basically, we are telling arduino that when we use the Variable, it is corresponding the specific pin.
#define Line_Sensor_Left A1
#define Direction_Right 3
#define Direction_Left 4
#define Speed_Right 5
#define Speed_Left 6

//millis() setup
unsigned long readTime = 0;     // Millis is a varable on the arduino that works like a clock.
const unsigned long readInterval = 1; //We are using millis in a way that eliminates the use of delays and allows us to multitask.

int maxspeed = 180;   // This part of the code is for assigning the variables.
int stopspeed = 0;

int leftSensor;
int middleSensor;
int rightSensor;


void setup() {                          // Setup Area: Runs only once at the Start
  Serial.begin(9600);                   // Starting up the serial monitor
  pinMode(Line_Sensor_Right, INPUT);    // Defining the inputs and outputs
  pinMode(Line_Sensor_Middle, INPUT);
  pinMode(Line_Sensor_Left, INPUT);
  pinMode(Direction_Right, OUTPUT);
  pinMode(Direction_Left, OUTPUT);
  pinMode(Speed_Right, OUTPUT);
  pinMode(Speed_Left, OUTPUT);
}

void loop() {
  unsigned currentTime = millis();                  // Defining the variable as millis. Millis works in Milliseconds. 

  if (currentTime - readTime >= readInterval) {     //This part is basically saying that, if the time between right now and the previous interval
    readTime = currentTime;                         // is larger than the defined interval(we difined that in the beggining), then the code will 
                                                    // execute the function 'readSensors' and start a new interval.
    readSensors();
  }
  

  if (leftSensor == 1 && middleSensor == 1 && rightSensor == 1) {         // This part of the code is about conditions regarding the line sensors
    right();                                                              // It executes different functions according to what line sensors are 
  } else if (leftSensor == 0 && middleSensor == 1 && rightSensor == 0) {  // sensing a line. 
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

void readSensors() {                              // This functions reads the line sensors and prints them onthe serial monitor.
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

void forward() {                          // These functions are movemnt function that make the robot move. 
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
