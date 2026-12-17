int sensorValue = 0;

void setup() {
  Serial.begin(9600); // Initialize serial communication
}

void loop() {

  switch (sensorValue) {
    case 0:
      Serial.println("Very low light");
      delay(1000);
      sensorValue = 1;
      break;
    case 1:
      Serial.println("Low light");
      delay(1000);
      sensorValue = 2;
      break;
    case 2:
      Serial.println("Moderate light");
      delay(1000);
      sensorValue = 3;
      break;
    case 3:
      Serial.println("Bright light");
      delay(1000);
      sensorValue = 4;
      break;
    default:
      Serial.println("Light level out of expected range");
      break;
  }
  delay(1000); // Wait for a second before the next reading
}
