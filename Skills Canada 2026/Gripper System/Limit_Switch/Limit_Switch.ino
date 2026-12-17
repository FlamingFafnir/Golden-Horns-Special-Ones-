/*
30.10.2026

This code will just test the limit switch using the serial monitor.

*/

#define limit_switch 9

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(limit_switch, INPUT_PULLUP); 
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(limit_switch) == 0){
    Serial.println("X Limit Switch <pressed>");
  }
  else if(digitalRead(limit_switch) == 1){
    Serial.println("X Limit Switch Released");
  }

}
