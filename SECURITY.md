# Security Policy

## Reporting a vulnerability

Open a private security advisory on GitHub, or open an issue with the label `security` and no exploit details in public. We will respond as soon as we can.

## Scope

Finger Mouse is a BLE HID mouse. It should:

- Only advertise as "Finger Mouse" and only connect when the user pairs it
- Never log, store, or transmit keystrokes, movement history, or personal data
- Never auto-connect to unknown hosts

If you find it doing otherwise, or find a way to spoof / hijack the BLE connection, please report it. Do not use the project to build a hidden input device.
