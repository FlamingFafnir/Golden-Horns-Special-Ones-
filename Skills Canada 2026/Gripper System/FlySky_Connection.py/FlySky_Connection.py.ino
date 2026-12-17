#include <IBusBM.h>

IBusBM IBus; // Create an IBusBM object

void setup() {
  // Use Serial1 if your board has multiple UARTs (e.g., Mega, Pro Micro, ESP32)
  // so you can still use Serial for PC debugging.
  Serial.begin(115200);
  IBus.begin(Serial1); 
}

void loop() {
  // Read the first 6 channels (indexed 0 to 5)
  for (int i = 0; i < 10; i++) {
    // Returns a value between 1000 and 2000 (or 0 if transmitter is off)
    int val = IBus.readChannel(i); 
    Serial.print("Ch");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(val);
    Serial.print("  ");
  }
  Serial.println();
  delay(50);
}
