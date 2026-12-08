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
