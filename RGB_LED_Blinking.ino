// Positive (Anode) pins
const int redPin = 13;
const int yellowPin = 12;
const int greenPin = 11;

// Negative (Cathode) pins acting as Ground
const int redGnd = 10;
const int yellowGnd = 9;
const int greenGnd = 8;

void setup() {
  // Set all used pins as outputs
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  
  pinMode(redGnd, OUTPUT);
  pinMode(yellowGnd, OUTPUT);
  pinMode(greenGnd, OUTPUT);

  // Set the "ground" pins LOW permanently
  digitalWrite(redGnd, LOW);
  digitalWrite(yellowGnd, LOW);
  digitalWrite(greenGnd, LOW);
}

void loop() {
  // Turn Red ON
  digitalWrite(redPin, HIGH);
  delay(500);
  digitalWrite(redPin, LOW);

  // Turn Yellow ON
  digitalWrite(yellowPin, HIGH);
  delay(500);
  digitalWrite(yellowPin, LOW);

  // Turn Green ON
  digitalWrite(greenPin, HIGH);
  delay(500);
  digitalWrite(greenPin, LOW);
}
