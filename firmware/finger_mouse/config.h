// Finger Mouse — user-tunable settings
// Edit these, re-upload, test on real hardware. No other file needs changing
// for normal tuning.
#pragma once

// --- Bluetooth ---
#define DEVICE_NAME "Finger Mouse"

// --- Pins (ESP32 DevKit) ---
#define PIN_BTN_LEFT  19   // tactile button to GND, INPUT_PULLUP
#define PIN_BTN_RIGHT 18   // tactile button to GND, INPUT_PULLUP
#define PIN_LED        2   // onboard LED, on while BLE connected

// --- Sensor ---
// MPU6050 default I2C address 0x68 (AD0 to GND). 0x69 if AD0 to VCC.
#define MPU_I2C_ADDR 0x68

// --- Movement tuning ---
// Higher = faster cursor. Start at 6.0, try 4.0 (fine) to 10.0 (fast).
#define MOUSE_SENSITIVITY 6.0f

// Dead-zone in degrees: ignore tilt smaller than this, stops drift.
#define DEADZONE_DEG 2.0f

// Smoothing 0.0–1.0: higher = smoother but slower. 0.75 is a good start.
#define SMOOTHING 0.75f

// Loop delay in ms. 10 ms = ~100 updates/sec.
#define LOOP_DELAY_MS 10

// --- Click ---
// Debounce time for buttons, ms.
#define DEBOUNCE_MS 40
// Press both buttons together for this long (ms) to re-centre.
#define RECENTRE_HOLD_MS 1000
