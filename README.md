# Finger Mouse

A low-cost, open-source wearable mouse for people with limited hand mobility.

Wear it on a finger. Move your hand to move the cursor. Tap / press to click.
No desk, no grip, no expensive assistive hardware.

Built with an ESP32, an MPU6050 / MPU9250 motion sensor, BLE HID, and 3D-printed parts.
It shows up on a phone, tablet, laptop or PC as a normal Bluetooth mouse — no app, no driver.

> **Status:** v1.0 open-source release. Working prototype firmware + hardware docs.
> Tested concept: ESP32 + MPU6050, BLE HID cursor control.
> This is a real college assistive-technology project, now cleaned up for anyone to build, use, and improve.

## Who is this for?

- People who cannot easily hold or move a normal mouse
- People with limited finger / wrist movement who can still move a hand or finger
- Students, makers, and clinics in India and elsewhere who need a mouse for under ₹1,500 in parts
- Anyone who wants a tiny, wearable, wireless mouse

Commercial assistive mice are often ₹8,000–₹25,000+ in India, and hard to find.
Finger Mouse is designed to be built from parts available at Lamington Road, Robu, Robodo, Amazon India, or any ESP32 shop.

## How it works

1. MPU6050 on the finger measures tilt / rotation.
2. ESP32 converts tilt into X / Y cursor movement, with smoothing and a dead-zone so the cursor does not drift.
3. ESP32 advertises itself over Bluetooth Low Energy as a HID mouse.
4. Your computer / phone pairs with "Finger Mouse" and moves the cursor.
5. A small push button = left click. A second button / long-press = right click. Hold still + tap = click (optional dwell mode, see `docs/usage.md`).

```
Finger + MPU6050 ── I2C ──► ESP32 ── BLE HID ──► Phone / PC / Laptop
        ▲                         │
   3D-printed mount          Button = click
                             Battery / USB power
```

## Quick start — build it in an afternoon

### Parts

See full list with Indian prices in [`hardware/bom.md`](hardware/bom.md).

| Part | Notes |
|---|---|
| ESP32 DevKit (WROOM-32) | Any ESP32 with BLE, e.g. ESP32-WROOM-32 |
| MPU6050 module (GY-521) | Or MPU9250 — same I2C wiring, see firmware notes |
| Push buttons x 2 | 6x6mm tactile, for left / right click |
| LiPo 3.7V 500–1000 mAh + TP4056 charger | Or run from USB for desktop testing |
| Jumper wires, small breadboard / perfboard | For the prototype |
| 3D-printed finger mount | `cad/finger-mount.scad` — print on any FDM printer, PLA, 0.2mm |

Estimated parts cost in Mumbai: **₹900–₹1,500**, excluding printer filament.

### Wiring

Full diagram in [`hardware/wiring.md`](hardware/wiring.md).

| MPU6050 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCL | GPIO 22 |
| SDA | GPIO 21 |
| INT | — (not used in v1) |

| Button | ESP32 |
|---|---|
| Left click | GPIO 19 → GND, `INPUT_PULLUP` |
| Right click | GPIO 18 → GND, `INPUT_PULLUP` |

### Firmware

Arduino / PlatformIO, see [`firmware/`](firmware/).

**Arduino IDE (easiest):**
1. Install ESP32 board support, install libraries: `BleMouse`, `Adafruit MPU6050`, `Adafruit Unified Sensor`.
2. Open `firmware/finger_mouse/finger_mouse.ino`
3. Board: ESP32 Dev Module. Upload.
4. On your PC/phone: Bluetooth → pair **Finger Mouse**.

**PlatformIO:**
```bash
cd firmware
pio run -t upload
pio device monitor
```

Calibrate on first use: hold the finger flat for 2 seconds on power-up. The firmware zeroes the gyro at start. Sensitivity, dead-zone and smoothing are in `config.h`.

## Usage

- Move: tilt your finger/hand slowly. Small movements = fine control.
- Click: press the left button once.
- Right-click: press the right button once.
- Recentre: hold flat for 2 seconds, or press both buttons together.
- Sensitivity: edit `MOUSE_SENSITIVITY` in `firmware/finger_mouse/config.h` — higher = faster cursor.

Full guide: [`docs/usage.md`](docs/usage.md)
Calibration and tuning: [`docs/calibration.md`](docs/calibration.md)
Troubleshooting: [`docs/troubleshooting.md`](docs/troubleshooting.md)

## Project layout

```
finger-mouse/
├── firmware/            Arduino + PlatformIO firmware (ESP32, MPU6050, BLE HID)
├── hardware/            wiring.md, bom.md with Indian sourcing
├── cad/                 finger-mount.scad — parametric 3D-printable mount
├── docs/                usage, calibration, troubleshooting, safety
├── examples/            serial-test — test the sensor without Bluetooth
├── .github/workflows/   CI: compile check on every push / PR
├── LICENSE              MIT — OSI-approved
├── CONTRIBUTING.md
└── CODE_OF_CONDUCT.md
```

## Safety

- This is an assistive prototype, not a medical device. It does not diagnose, treat, or replace clinical advice.
- Do not use while driving or operating machinery.
- LiPo batteries: use a TP4056 board with protection, do not puncture, charge, or short. Do not leave charging unattended.
- If the mount is uncomfortable, stop and re-print with a looser fit — see `cad/finger-mount.scad` for sizing.

## Authors

Original college project by:

- **Huzaifa Adi** — https://github.com/Huzaifa23-cop — Automation & Robotics, Vidya Prasarak Mandal College of Engineering, Mumbai
- **Gyanesh Maurya**
- **Md Ayan Ansari**
- **Mohammad Ibaad Nadkar**

This open-source release was prepared by Huzaifa Adi, with credit to all four co-authors. Please keep their names in any fork or derivative.

Other work by the same team: Real-Time Threat Detection Using AI for Industrial Networks, Vibration Measurement System using MPU6050 & Dual ESP32 via ESP-NOW.

## Contributing

We welcome fixes, especially:

- Better drift / calibration for MPU9250
- Dwell-click and gesture support
- Smaller / more comfortable 3D mount designs
- Tests on Android, iOS, Windows, Linux, macOS

Read [`CONTRIBUTING.md`](CONTRIBUTING.md) first — small PRs, one change at a time, test on real hardware if you can.

## License

MIT — see [`LICENSE`](LICENSE). Hardware designs (CAD) are also under MIT unless noted in the file. You can build, sell, and modify it, with attribution.

## Acknowledgements

- ESP32 BLE HID work by the `BleMouse` community
- Adafruit MPU6050 library
- Everyone who tests assistive tech and tells us what actually hurts to use — that feedback is the roadmap.
