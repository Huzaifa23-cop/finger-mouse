# Firmware

ESP32 + MPU6050, BLE HID mouse.

## Arduino IDE

1. Boards Manager → install `esp32` by Espressif.
2. Library Manager → install `BleMouse`, `Adafruit MPU6050`, `Adafruit Unified Sensor`.
3. Open `finger_mouse/finger_mouse.ino`, board: **ESP32 Dev Module**, upload.
4. Pair **Finger Mouse** in Bluetooth settings.

## PlatformIO

```bash
pio run -t upload
pio device monitor
```

## Tuning

All user settings live in `finger_mouse/config.h`:
sensitivity, dead-zone, smoothing, pins. Start with the defaults, change one value at a time.

## MPU9250?

The MPU9250 uses the same I2C pins and address. The MPU6050 library will read accel/gyro, magnetometer is unused in v1. If you get it working well, please send a PR with your settings.
