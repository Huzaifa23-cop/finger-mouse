/*
 * Finger Mouse — v1.0
 * Wearable BLE mouse: ESP32 + MPU6050, tilt to move, buttons to click.
 *
 * Authors: Huzaifa Adi, Gyanesh Maurya, Md Ayan Ansari, Mohammad Ibaad Nadkar
 * License: MIT
 *
 * Hardware:
 *   ESP32 DevKit (WROOM-32)
 *   MPU6050 GY-521: VCC->3V3, GND->GND, SCL->GPIO22, SDA->GPIO21
 *   Left click button: GPIO19 -> GND
 *   Right click button: GPIO18 -> GND
 *
 * Libraries (Arduino Library Manager):
 *   BleMouse by T-vK
 *   Adafruit MPU6050 by Adafruit
 *   Adafruit Unified Sensor by Adafruit
 *
 * How to use:
 *   1. Upload, keep the finger flat for 2 seconds — gyro zeroes.
 *   2. Pair "Finger Mouse" over Bluetooth on your PC / phone.
 *   3. Tilt to move, press buttons to click.
 */

#include <BleMouse.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include "config.h"

BleMouse bleMouse(DEVICE_NAME, "Finger Mouse — open assistive tech", 100);
Adafruit_MPU6050 mpu;

// Smoothed gyro values (deg/s)
static float smoothX = 0, smoothY = 0;

// Button state for debounce
static bool lastLeft = HIGH, lastRight = HIGH;
static unsigned long lastLeftChange = 0, lastRightChange = 0;
static unsigned long bothPressedSince = 0;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Finger Mouse starting...");

  pinMode(PIN_BTN_LEFT, INPUT_PULLUP);
  pinMode(PIN_BTN_RIGHT, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  Wire.begin(21, 22);  // SDA, SCL on ESP32 DevKit

  if (!mpu.begin(MPU_I2C_ADDR)) {
    Serial.println("MPU6050 not found! Check wiring, I2C address 0x68.");
    // Blink fast to show the error, then keep trying in loop().
    while (true) {
      digitalWrite(PIN_LED, HIGH); delay(150);
      digitalWrite(PIN_LED, LOW);  delay(150);
    }
  }

  // Stable, low-noise settings for a finger-worn sensor.
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  bleMouse.begin();
  Serial.println("BLE started. Pair 'Finger Mouse' on your device.");
  Serial.println("Hold finger flat for 2 seconds to zero the sensor.");
  delay(2000);  // let the sensor settle, gyro zeroes on first reads
}

void loop() {
  // --- Read gyro ---
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Gyro Z = yaw-ish tilt for X, gyro X = tilt for Y.
  // Signs were tuned on a right-hand index-finger mount.
  // If your cursor moves backwards, flip the minus signs here.
  float rawX = -gyro.gyro.z * MOUSE_SENSITIVITY;
  float rawY =  gyro.gyro.x * MOUSE_SENSITIVITY;

  // Dead-zone: ignore tiny drift.
  if (fabs(rawX) < DEADZONE_DEG) rawX = 0;
  if (fabs(rawY) < DEADZONE_DEG) rawY = 0;

  // Exponential smoothing.
  smoothX = SMOOTHING * smoothX + (1.0f - SMOOTHING) * rawX;
  smoothY = SMOOTHING * smoothY + (1.0f - SMOOTHING) * rawY;

  if (bleMouse.isConnected()) {
    digitalWrite(PIN_LED, HIGH);
    int dx = (int)smoothX;
    int dy = (int)smoothY;
    if (dx != 0 || dy != 0) {
      bleMouse.move(dx, dy, 0);
    }
  } else {
    digitalWrite(PIN_LED, LOW);
  }

  handleButtons();

  delay(LOOP_DELAY_MS);
}

void handleButtons() {
  unsigned long now = millis();
  bool left = digitalRead(PIN_BTN_LEFT);
  bool right = digitalRead(PIN_BTN_RIGHT);

  // Left click: falling edge, debounced.
  if (left != lastLeft && now - lastLeftChange > DEBOUNCE_MS) {
    lastLeftChange = now;
    lastLeft = left;
    if (left == LOW && bleMouse.isConnected()) {
      bleMouse.click(MOUSE_LEFT);
      Serial.println("Left click");
    }
  }

  // Right click: falling edge, debounced.
  if (right != lastRight && now - lastRightChange > DEBOUNCE_MS) {
    lastRightChange = now;
    lastRight = right;
    if (right == LOW && bleMouse.isConnected()) {
      bleMouse.click(MOUSE_RIGHT);
      Serial.println("Right click");
    }
  }

  // Both buttons together for 1 second = re-centre (zero smoothing).
  if (left == LOW && right == LOW) {
    if (bothPressedSince == 0) bothPressedSince = now;
    if (now - bothPressedSince > RECENTRE_HOLD_MS) {
      smoothX = 0; smoothY = 0;
      bothPressedSince = 0;
      Serial.println("Re-centred");
      delay(300);  // avoid repeat triggers
    }
  } else {
    bothPressedSince = 0;
  }
}
