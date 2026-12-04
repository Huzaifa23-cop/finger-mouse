# Contributing to Finger Mouse

Thanks for helping make a cheap wearable mouse better. Small, tested PRs are best.

## How to contribute

1. Fork the repo, create a branch: `git checkout -b fix/drift-calibration`
2. Make one change at a time. Keep the firmware buildable.
3. If you changed hardware, update `hardware/wiring.md` and `hardware/bom.md` in the same PR.
4. If you changed the mount, update `cad/finger-mount.scad` and note print settings.
5. Open a PR with: what you changed, what hardware you tested on, and a photo / video if you can.

## What we need most

- MPU9250 support and better drift handling
- Dwell-click, double-click timing, and sensitivity presets
- Comfort: smaller mount, strap options, left-hand version
- Tested reports: Android / iOS / Windows / Linux / macOS + ESP32 board used

## Code style

- Arduino C++: 2-space indent, clear names, comments for magic numbers (why 0.8 smoothing, why 2° dead-zone, etc.)
- No hard-coded Wi-Fi passwords, no personal data, no binary blobs in PRs.
- Keep `config.h` as the single place for user-tunable values.

## Safety

Do not submit anything that bypasses BLE pairing, spoofs another HID device, or logs keystrokes / movement without the user's consent. This is an assistive mouse, not a surveillance tool.

## Code of Conduct

Be kind, especially to first-time contributors and to users with disabilities testing the device. See `CODE_OF_CONDUCT.md`.
