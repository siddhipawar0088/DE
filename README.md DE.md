# IoT & Embedded Systems Lab Practicals

**Institution:** School of Artificial Intelligence, MIT-ADT University (Rajbaug, Loni-Kalbhor, Pune)

**Name:** Siddhi Pawar

**Roll No.:** 78

This repository contains the source code, circuit connections, and expected outputs for the Arduino and ESP32 laboratory experiments.

## 📋 Index of Practicals

 1. [LED Blinking using Arduino UNO](#1-led-blinking-using-arduino-uno)

 2. [RGB LED Blinking](#2-rgb-led-blinking)

 3. [Interface Switch to Control LED](#3-interface-switch-to-control-led)

 4. [Interface Potentiometer to Read Analog Value](#4-interface-potentiometer-to-read-analog-value)

 5. [Interface Ultrasonic Sensor](#5-interface-ultrasonic-sensor)

 6. [Interface 16x2 LCD with 4-bit Data](#6-interface-16x2-lcd-with-4-bit-data)

 7. [TMP36 - Temperature Analog Read](#7-tmp36---temperature-analog-read)

 8. [MAX7219 4-in-1 LED Dot Matrix](#8-max7219-4-in-1-led-dot-matrix)

 9. [0.96 inch OLED Display](#9-096-inch-oled-display)

10. [MPU6050 Accel-Gyro to Display X, Y, and Z](#10-mpu6050-accel-gyro-to-display-x-y-and-z)

11. [LED Blinking using ESP32](#11-led-blinking-using-esp32)

## 1. LED Blinking using Arduino UNO

### 🎯 Objective

To interface a single LED with an Arduino UNO and blink it continuously at a 1-second interval.

### 🔌 Circuit Connections

* **LED Anode (+):** Connected to Digital Pin `8` (via a $220\Omega$ current-limiting resistor).

* **LED Cathode (-):** Connected to `GND`.

### 💻 Code

```
// C++ code
void setup()
{
  pinMode(8, OUTPUT);
}

void loop()
{
  digitalWrite(8, HIGH);
  delay(1000); // Wait for 1000 millisecond(s)
  digitalWrite(8, LOW);
  delay(1000); // Wait for 1000 millisecond(s)
}

```

### 📊 Output

The LED connected to Pin `8` turns **ON** for 1 second and turns **OFF** for 1 second repeatedly.

## 2. RGB LED Blinking

### 🎯 Objective

To cycle through Red, Yellow (or Green/Blue channels), and Green LEDs sequentially using digital output pins as both power and virtual ground.

### 🔌 Circuit Connections

* **Red LED:** Anode (+) to Pin `13`, Cathode (-) to Pin `10` (Virtual GND).

* **Yellow LED:** Anode (+) to Pin `12`, Cathode (-) to Pin `9` (Virtual GND).

* **Green LED:** Anode (+) to Pin `11`, Cathode (-) to Pin `8` (Virtual GND).
  *(Note: Use appropriate series resistors to protect the LEDs).*

### 💻 Code

```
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

```

### 📊 Output

The Red, Yellow, and Green LEDs light up one after another for 500 milliseconds each in a continuous loop.

## 3. Interface Switch to Control LED

### 🎯 Objective

To control an LED using a push-button switch utilizing the Arduino's internal pull-up resistor.

### 🔌 Circuit Connections

* **Push Button:** One terminal to Digital Pin `2`, the opposite terminal to `GND`.

* **LED:** Built-in LED on Pin `13` (or external LED Anode to Pin `13`, Cathode to `GND`).

### 💻 Code

```
const int buttonPin = 2; 
const int ledPin = 13;   

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Uses internal resistor
}

void loop() {
  int buttonState = digitalRead(buttonPin);
  
  // LOW means the button is pressed (due to pull-up)
  if (buttonState == LOW) { 
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

```

### 📊 Output

* **Button Pressed (`LOW`):** LED turns **ON**.

* **Button Released (`HIGH`):** LED turns **OFF**.

## 4. Interface Potentiometer to Read Analog Value

### 🎯 Objective

To read varying analog voltage from a potentiometer using the Arduino's 10-bit Analog-to-Digital Converter (ADC) and display it on the Serial Monitor.

### 🔌 Circuit Connections

* **Potentiometer Left Pin:** `5V`

* **Potentiometer Middle Pin (Wiper):** Analog Pin `A0`

* **Potentiometer Right Pin:** `GND`

### 💻 Code

```
void setup() {
  Serial.begin(9600); // Initialize serial communication
}

void loop() {
  int sensorValue = analogRead(A0); // Read the ADC value
  Serial.print("ADC Value: ");
  Serial.println(sensorValue);
  delay(500); 
}

```

### 📊 Output

Rotating the potentiometer knob prints real-time ADC values ranging from `0` (0V) to `1023` (5V) on the Serial Monitor every 500ms:

```
ADC Value: 0
ADC Value: 512
ADC Value: 1023

```

## 5. Interface Ultrasonic Sensor

### 🎯 Objective

To measure the distance to an obstacle in inches and centimeters using a 3-pin Ultrasonic Distance Sensor (PING)))).

### 🔌 Circuit Connections

* **VCC / 5V:** Arduino `5V`

* **GND:** Arduino `GND`

* **SIG (Signal):** Digital Pin `7`

### 💻 Code

```
const int pingPin = 7;

void setup() {
  // initialize serial communication:
  Serial.begin(9600);
}

void loop() {
  // establish variables for duration of the ping, and the distance result
  // in inches and centimeters:
  long duration, inches, cm;

  // The PING))) is triggered by a HIGH pulse of 2 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  pinMode(pingPin, OUTPUT);
  digitalWrite(pingPin, LOW);
  delayMicroseconds(2);
  digitalWrite(pingPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(pingPin, LOW);

  // The same pin is used to read the signal from the PING))): a HIGH pulse
  // whose duration is the time (in microseconds) from the sending of the ping
  // to the reception of its echo off of an object.
  pinMode(pingPin, INPUT);
  duration = pulseIn(pingPin, HIGH);

  // convert the time into a distance
  inches = microsecondsToInches(duration);
  cm = microsecondsToCentimeters(duration);

  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cm);
  Serial.print("cm");
  Serial.println();

  delay(100);
}

long microsecondsToInches(long microseconds) {
  return microseconds / 74 / 2;
}

long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}

```

### 📊 Output

The Serial Monitor continuously prints the live distance of the object in front of the sensor:

```
12in, 30cm
8in, 20cm

```

## 6. Interface 16x2 LCD with 4-bit Data

### 🎯 Objective

To interface a $16\times2$ alphanumeric LCD in 4-bit mode and display student name and roll number.

### 🔌 Circuit Connections

* **LCD RS:** Digital Pin `12`

* **LCD Enable (E):** Digital Pin `11`

* **LCD D4:** Digital Pin `5`

* **LCD D5:** Digital Pin `4`

* **LCD D6:** Digital Pin `3`

* **LCD D7:** Digital Pin `2`

* **LCD R/W & VSS:** `GND`

* **LCD VDD:** `5V`

* **LCD V0 (Contrast):** Connected to `GND` or middle pin of a $10\text{k}\Omega$ potentiometer.

### 💻 Code

```
#include <LiquidCrystal.h>

LiquidCrystal lcd_1(12, 11, 5, 4, 3, 2);

void setup()
{
  lcd_1.begin(16, 2); // Set up the number of columns and rows on the LCD.

  // Print your name on the first row (row 0)
  lcd_1.print("Piyush patil");

  // Set the cursor to column 0, line 1 (the second row)
  lcd_1.setCursor(0, 1);
  
  // Print your roll number
  lcd_1.print("71"); 
}

void loop()
{
  // The loop stays empty because the text does not need to update continuously
}

```

### 📊 Output

The $16\times2$ LCD screen displays:

```
Piyush patil
71

```

## 7. TMP36 - Temperature Analog Read

### 🎯 Objective

To measure ambient temperature using a TMP36 analog temperature sensor and trigger an LED alert when the temperature exceeds $25^\circ\text{C}$.

### 🔌 Circuit Connections

* **TMP36 Left Pin (+Vs):** `5V`

* **TMP36 Middle Pin (Vout):** Analog Pin `A0`

* **TMP36 Right Pin (GND):** `GND`

* **Alert LED Anode (+):** Digital Pin `7` (via $220\Omega$ resistor)

* **Alert LED Cathode (-):** `GND`

### 💻 Code

```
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

```

### 📊 Output

The Serial Monitor prints the temperature in Celsius every second. If the temperature rises above $25.0^\circ\text{C}$, the LED connected to Pin `7` turns **ON**; otherwise, it stays **OFF**.

```
Temperature: 24.41 C  --> [LED OFF]
Temperature: 27.83 C  --> [LED ON]

```

## 8. MAX7219 4-in-1 LED Dot Matrix

### 🎯 Objective

To study the internal architecture and daisy-chaining capability of the MAX7219 LED display driver IC and interface a 4-in-1 ($8\times32$) LED dot matrix module with Arduino using SPI and the `MD_Parola` library.

### 🔌 Circuit Connections

* **VCC:** Arduino `5V`

* **GND:** Arduino `GND`

* **DIN (Data In):** Arduino Digital Pin `11` (MOSI)

* **CS / LOAD (Chip Select):** Arduino Digital Pin `10`

* **CLK (Clock):** Arduino Digital Pin `13` (SCK)

### 💻 Code

```
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 10

MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  myDisplay.begin();
  myDisplay.setIntensity(5);
  myDisplay.displayClear();
  myDisplay.displayText("Hello World", PA_CENTER, 75, 0, PA_SCROLL_RIGHT, PA_SCROLL_RIGHT);
}

void loop() {
  if (myDisplay.displayAnimate()) {
    myDisplay.displayReset();
  }
}

```

### 📊 Output

The 4-in-1 ($8\times32$) LED dot matrix display animates `"Hello World"` scrolling across the matrix in a continuous loop.

## 9. 0.96 inch OLED Display

### 🎯 Objective

To interface a 0.96-inch monochrome $I^2C$ OLED display (SSD1306) with an Arduino UNO and display student details using the `Adafruit_GFX` and `Adafruit_SSD1306` libraries.

### 🔌 Circuit Connections

* **OLED VCC:** Arduino `5V` (or `3.3V` depending on module)

* **OLED GND:** Arduino `GND`

* **OLED SCL:** Arduino Analog Pin `A5` (SCL)

* **OLED SDA:** Arduino Analog Pin `A4` (SDA)

### 💻 Code

```
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 8);
  display.println("Name : Piyush Patil");

  display.setCursor(0, 28);
  display.println("Roll No. : 71");

  display.setCursor(0, 48);
  display.println("Class : FY B.Tech AI");

  display.display();
}

void loop() {
}

```

### 📊 Output

The $128\times64$ OLED screen renders the text lines cleanly:

```
Name : Piyush Patil
Roll No. : 71
Class : FY B.Tech AI

```

## 10. MPU6050 Accel-Gyro to Display X, Y, and Z

### 🎯 Objective

To interface the MPU6050 6-axis Inertial Measurement Unit (IMU) sensor with an Arduino UNO over the $I^2C$ bus and display real-time X, Y, and Z accelerometer and gyroscope values on the Serial Monitor.

### 🔌 Circuit Connections

* **MPU6050 VCC:** Arduino `5V` (or `3.3V`)

* **MPU6050 GND:** Arduino `GND`

* **MPU6050 SCL:** Arduino Analog Pin `A5` (SCL)

* **MPU6050 SDA:** Arduino Analog Pin `A4` (SDA)

### 💻 Code

```
#include <Wire.h>

constexpr uint8_t MPU_ADDR = 0x68;
constexpr float ACCEL_SCALE = 9.80665f / 16384.0f;
constexpr float GYRO_SCALE = 1.0f / 131.0f;

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission(true);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  writeReg(0x6B, 0x00); // Wake up MPU6050
  writeReg(0x1C, 0x00); // Configure accelerometer (+/-2g)
  writeReg(0x1B, 0x00); // Configure gyroscope (+/-250 deg/s)
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // Starting register for ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, static_cast<uint8_t>(14), static_cast<uint8_t>(true));

  if (Wire.available() == 14) {
    int16_t ax = (Wire.read() << 8) | Wire.read();
    int16_t ay = (Wire.read() << 8) | Wire.read();
    int16_t az = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read(); // Skip temperature registers
    int16_t gx = (Wire.read() << 8) | Wire.read();
    int16_t gy = (Wire.read() << 8) | Wire.read();
    int16_t gz = (Wire.read() << 8) | Wire.read();

    Serial.print(F("Acc [m/s^2]: "));
    Serial.print(ax * ACCEL_SCALE, 2); Serial.print(F(", "));
    Serial.print(ay * ACCEL_SCALE, 2); Serial.print(F(", "));
    Serial.print(az * ACCEL_SCALE, 2);

    Serial.print(F(" | Gyro [deg/s]: "));
    Serial.print(gx * GYRO_SCALE, 2); Serial.print(F(", "));
    Serial.print(gy * GYRO_SCALE, 2); Serial.println(gz * GYRO_SCALE, 2);
  }
  delay(100);
}

```

### 📊 Output

The Serial Monitor (at `115200` baud) prints real-time X, Y, and Z acceleration and gyroscope readings every $100\text{ ms}$ as the sensor tilts or moves:

```
Acc [m/s^2]: 0.12, -0.05, 9.81 | Gyro [deg/s]: 0.45, -0.12, 0.03

```

## 11. LED Blinking using ESP32

### 🎯 Objective

To study the architecture, pinout, and $3.3\text{V}$ logic specifications of the ESP32 development board and blink the onboard LED connected to GPIO 2 (`D2`) at 1-second intervals.

### 🔌 Circuit Connections

* **Onboard LED:** Internally connected to `GPIO2` (`D2`) on most ESP32 DevKit boards (no external wiring required for the onboard LED).

### 💻 Code

```
#define ONBOARD_LED 2

void setup() {
  pinMode(ONBOARD_LED, OUTPUT);
}

void loop() {
  digitalWrite(ONBOARD_LED, HIGH);
  delay(1000);
  digitalWrite(ONBOARD_LED, LOW);
  delay(1000);
}

```

### 📊 Output

The onboard LED on `GPIO2` (`D2`) of the ESP32 blinks **ON** for 1 second and **OFF** for 1 second continuously.
