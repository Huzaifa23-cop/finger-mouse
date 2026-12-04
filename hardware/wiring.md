# Wiring

## MPU6050 (GY-521) → ESP32 DevKit

| MPU6050 | ESP32 | Notes |
|---|---|---|
| VCC | 3V3 | 3.3V only, not 5V |
| GND | GND | |
| SCL | GPIO 22 | |
| SDA | GPIO 21 | |
| XDA / XCL | — | leave unconnected |
| AD0 | GND | = I2C address 0x68. To VCC = 0x69, update `config.h` |
| INT | — | not used in v1 |

## Buttons → ESP32

Buttons go from the GPIO pin to GND. No external resistor needed — firmware uses `INPUT_PULLUP`.

| Button | ESP32 |
|---|---|
| Left click | GPIO 19 |
| Right click | GPIO 18 |

Press = LOW = click. Debounce is 40 ms in firmware.

## Power

- **Desktop test:** USB cable to the ESP32, no battery needed.
- **Wearable:** 3.7V LiPo 500–1000 mAh → TP4056 charger board with protection → ESP32 VIN / 5V pin, or 3V3 via a regulated output. Do not connect LiPo directly to 3V3 without a regulator.
- **Runtime (approx):** 500 mAh ≈ 3–5 hours, 1000 mAh ≈ 6–9 hours, depending on board and BLE use. Measure your own board — cheap DevKits vary a lot.

## Tips

- Keep I2C wires short (<15 cm). Long wires = noisy gyro = drifting cursor.
- Twist SDA/SCL together, keep away from the battery wires.
- Mount the MPU6050 flat on the finger, chip facing up, X-axis along the finger. If the cursor is reversed, flip the signs in `finger_mouse.ino` (search for `rawX` / `rawY`).
- Add a small slide switch in the battery + wire so you can turn it off without unplugging.
