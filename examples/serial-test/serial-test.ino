/*
 * Serial test — no Bluetooth, just check the MPU6050 works.
 * Upload, open Serial Monitor at 115200, tilt the sensor.
 * You should see gyro numbers change. If they stay at 0, check wiring.
 */
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(21, 22);
  if (!mpu.begin(0x68)) {
    Serial.println("MPU6050 not found!");
    while (true) delay(100);
  }
  Serial.println("MPU6050 found. Tilt the sensor:");
}

void loop() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  Serial.print("gyro X: "); Serial.print(g.gyro.x);
  Serial.print("  Y: "); Serial.print(g.gyro.y);
  Serial.print("  Z: "); Serial.println(g.gyro.z);
  delay(200);
}
