# Usage

## First pairing

1. Upload the firmware, keep the finger flat for 2 seconds.
2. On your PC / phone / tablet: Settings → Bluetooth → scan.
3. Tap **Finger Mouse**. No PIN needed.
4. Move your finger — the cursor should move. Press the left button to click.

If it pairs but the cursor does not move, see `troubleshooting.md`.

## Everyday use

- **Move:** tilt slowly. Fast flicks are hard to control — slow, small tilts work best.
- **Fine control:** lower `MOUSE_SENSITIVITY` in `config.h` to 4.0, re-upload.
- **Fast control:** raise it to 8.0–10.0.
- **Click:** short press, do not hold.
- **Right-click:** second button.
- **Re-centre:** press both buttons together for 1 second.
- **Rest:** lay the hand flat. The dead-zone stops drift when you are still.

## Tested on

- Windows 11 laptop — BLE HID, no driver
- Android phone — pairs as Bluetooth mouse
- Linux (Ubuntu) — pairs as Bluetooth mouse

iOS / macOS: BLE HID mice work on iPadOS / macOS with AssistiveTouch / pointer control in many cases, but we have not tested this build on Apple devices yet. If you test it, please open an issue with the result.

## Battery

USB for desk testing. For wearable use, use the TP4056 + LiPo in `hardware/bom.md`. Switch off when not in use. Charge with a normal 5V USB charger, do not leave charging unattended.
