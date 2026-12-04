# Calibration and tuning

The sensor zeroes itself at power-up: **hold the finger flat for 2 seconds after upload / power-on.** That is the calibration. There is no app or extra step.

## If the cursor drifts when still

1. Increase `DEADZONE_DEG` in `config.h` from 2.0 to 3.0 or 4.0.
2. Increase `SMOOTHING` from 0.75 to 0.85.
3. Check wiring — long, loose I2C wires cause noise. Keep them under 15 cm.
4. Re-upload and hold flat for 2 seconds again.

## If the cursor is too slow / too fast

- Too slow: raise `MOUSE_SENSITIVITY` (6.0 → 8.0).
- Too fast / jumpy: lower it (6.0 → 4.0).
- Change one value at a time.

## If the cursor moves backwards

Flip the signs in `finger_mouse.ino`:

```cpp
float rawX = -gyro.gyro.z * MOUSE_SENSITIVITY;
float rawY =  gyro.gyro.x * MOUSE_SENSITIVITY;
```

Change `-gyro.gyro.z` to `gyro.gyro.z`, or `gyro.gyro.x` to `-gyro.gyro.x`, depending on which axis is reversed on your mount. Re-upload and test.

## If clicks double-fire

Increase `DEBOUNCE_MS` from 40 to 60–80. Check the button is wired to GND, not 3V3.
