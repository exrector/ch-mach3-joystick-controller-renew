# CH Products Mach 3 — USB HID Joystick

Convert a vintage **CH Products Mach 3** analog joystick (1980s gameport) to USB using a **Teensy 4.1**.
Works natively on macOS, Windows, Linux, and iPadOS 13+ — no drivers needed.

![CH Products Mach 3](https://upload.wikimedia.org/wikipedia/commons/thumb/b/b9/Ch_products_mach_3_joystick.jpg/320px-Ch_products_mach_3_joystick.jpg)

---

## Features

- USB HID Joystick — plug and play on any OS
- **Mouse mode** — axes move the cursor, buttons act as clicks
- Toggle between Joystick ↔ Mouse by holding both body buttons for 2 seconds
- Auto-calibration of center position on power-up
- Dead zone to prevent cursor drift

---

## Hardware

- **Teensy 4.1** (Teensyduino required)
- CH Products Mach 3 joystick (original wires, no PCB modification)

### Wiring

The joystick has 7 wires. The potentiometers originally had only 2 wires connected (GND + wiper) — the third leg was floating because the original gameport adapter supplied the reference voltage. Resolder to standard 3-wire configuration:

| Wire | Signal | Teensy 4.1 Pin |
|------|--------|----------------|
| Black | GND (pot + buttons common) | GND |
| Brown | X axis (wiper) | A0 (pin 14) |
| Green | Y axis (wiper) | A1 (pin 15) |
| Red | Button 1 — handle | pin 0 |
| White | Button 2 — body | pin 1 |
| Orange | Button 3 — body | pin 2 |
| New wire | VCC for potentiometers | 3.3V |

**Potentiometer pinout (left to right):**
1. Left leg → 3.3V (Teensy)
2. Middle leg (wiper) → signal wire (brown / green)
3. Right leg → GND (black wire, move from middle if originally soldered there)

---

## Button mapping

### Joystick mode
| Button | HID |
|--------|-----|
| Handle | Button 1 |
| Body left | Button 2 |
| Body right | Button 3 |

### Mouse mode
| Button | Action |
|--------|--------|
| Handle | Left click |
| Body left | Right click |
| Body right | Left click (duplicate of handle) |

---

## Build & Flash

Requires [Arduino CLI](https://arduino.github.io/arduino-cli/) and [Teensyduino](https://www.pjrc.com/teensy/teensyduino.html).

```bash
# Compile
arduino-cli compile --fqbn "teensy:avr:teensy41:usb=serialhid,speed=600,opt=o2std,keys=en-us" --output-dir build mach3-hid

# Flash — press Reset on Teensy first!
sudo teensy_loader_cli --mcu=TEENSY41 -w -v build/mach3-hid.ino.hex
```

---

## Calibration

On every power-up, hold the joystick in the **neutral (center) position** for ~1 second while the Teensy reads the resting values. This eliminates drift caused by potentiometer aging.

---

## License

MIT
