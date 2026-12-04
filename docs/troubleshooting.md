# Troubleshooting

## "MPU6050 not found!" in Serial Monitor

- Check VCC → 3V3 (not 5V), GND → GND, SCL → GPIO 22, SDA → GPIO 21.
- Check AD0 → GND = address 0x68. If AD0 is floating, tie it to GND.
- Try another MPU6050 board — GY-521 clones fail often.

## Pairs, but cursor does not move

- Hold flat for 2 seconds on power-up, then tilt slowly.
- Open Serial Monitor at 115200 — you should see "BLE started".
- Check `bleMouse.isConnected()` — LED on GPIO 2 is on only when connected.
- Forget the device in Bluetooth settings and pair again.

## Cursor jumps / is very shaky

- Shorten I2C wires, keep them away from power wires.
- Increase smoothing to 0.85, increase dead-zone to 3.0.
- Lower sensitivity to 4.0.

## Does not show up in Bluetooth

- Check the ESP32 board is a BLE-capable ESP32 (not ESP32-C3 with old core, not ESP8266).
- In Arduino IDE, check the board is "ESP32 Dev Module" and the upload succeeded.
- Restart the ESP32, restart Bluetooth on the phone/PC, scan again.

## Battery dies fast

- Cheap DevKits draw 80–150 mA even idle. A 1000 mAh LiPo gives 6–9 hours, less in practice.
- Use a slide switch, turn off when not in use. Measure with a USB meter if you can.
