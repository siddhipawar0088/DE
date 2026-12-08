const int tempPin = A0;  // TMP36 middle pin
const int ledPin = 7;    // LED connection

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Read the analog value from the sensor
  int reading = analogRead(tempPin);
  
  // Convert the reading to voltage (assuming 5V reference)
  float voltage = reading * (5.0 / 1024.0);
  
  // Convert the voltage to temperature in Celsius
  float temperatureC = (voltage - 0.5) * 100.0;
  
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" C");
  
  // Turn on the LED if the temperature is above 25 degrees Celsius
  if (temperatureC > 25.0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
  
  delay(1000); // Wait 1 second before the next reading
}
