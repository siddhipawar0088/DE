void setup() {
  Serial.begin(9600); // Initialize serial communication
}

void loop() {
  int sensorValue = analogRead(A0); // Read the ADC value
  Serial.print("ADC Value: ");
  Serial.println(sensorValue);
  delay(500); 
}
