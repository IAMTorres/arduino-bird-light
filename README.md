# Arduino Bird Light Controller

A personal home automation project built to solve a real family need — a programmable light controller that simulates natural daylight cycles for a pet bird.

## The Story

A family member has a bird that depends on consistent light exposure to maintain healthy sleep and activity cycles. Leaving lights on manually was unreliable, and commercial timers lacked the gradual sunset effect that makes the transition natural.

So I built one from scratch with an Arduino.

The result: a standalone controller with a real-time clock, a 16x2 LCD interface, two buttons to configure everything on-device, and a motor driver powering an LED light. It turns on at a set time, runs at full brightness, and then — one hour before the configured off-time — begins a smooth 60-minute gradual dimming, simulating a natural sunset. Settings survive power cuts because they're stored in EEPROM.

The project went through several iterations over about two years:

| Version | Date | What changed |
|---------|------|--------------|
| v1 — Basic clock | Jan 2023 | DS1302 RTC + LCD display only |
| v2 — Full scheduler | Oct 2023 | On/off scheduling, EEPROM persistence, dimming |
| v3 — Refined | Feb 2025 | Improved dimming logic, state tracking, bug fixes |

## Hardware

| Component | Purpose |
|-----------|---------|
| Arduino Uno | Main controller |
| DS1302 RTC module | Real-time clock (battery-backed) |
| 16x2 LCD (I2C) | Display current time and menu |
| 2x push buttons | Menu navigation and time setting |
| L298N motor driver | Controls LED power via PWM |
| External power supply | Powers the LED light independently |
| LED light | The actual bird lamp |

## Wiring

```
Arduino Pin 2   → L298N IN1  (motor direction)
Arduino Pin 3   → L298N IN2  (motor direction)
Arduino Pin 9   → L298N ENA  (PWM speed/brightness)
Arduino Pin 5   → DS1302 RST
Arduino Pin 6   → DS1302 DAT
Arduino Pin 7   → DS1302 CLK
Arduino Pin 11  → Button 1   (+ INPUT_PULLUP)
Arduino Pin 12  → Button 2   (+ INPUT_PULLUP)
SDA/SCL         → LCD I2C
```

## How It Works

```
Power on
  → Load saved on/off times from EEPROM
  → Show main menu on LCD

Main menu
  → Button 1: Show current date and time (Button 2 adjusts time)
  → Button 2: Enter scheduling config
      → Button 1: Set light-ON time
      → Button 2: Set light-OFF time
  → Settings auto-save to EEPROM

Every loop iteration
  → Read current time from RTC
  → If current time >= ON time  → full brightness (PWM 255)
  → If current time >= OFF time → begin 60-min gradual dimming (255 → 0)
  → After dimming completes   → light off until next day
```

## Features

- **Configurable on/off times** — set via two buttons directly on the device
- **Gradual sunset dimming** — 60-minute smooth fade from full brightness to off
- **EEPROM persistence** — schedule survives power cuts
- **Real-time clock** — DS1302 with battery backup keeps time without power
- **Live LCD display** — shows current date, time and day of week
- **State tracking** — prevents re-triggering dimming after it completes

## Libraries Required

- `Wire.h` — I2C communication (built-in)
- `DS1302.h` — RTC module driver ([Makuna/Rtc](https://github.com/Makuna/Rtc) or equivalent)
- `LiquidCrystal_I2C.h` — LCD via I2C ([johnrickman/LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C))
- `EEPROM.h` — persistent storage (built-in)

## Project Structure

```
bird_light.ino       # Current version (Feb 2025)
history/
  v1_clock.ino       # First prototype — basic RTC clock display (Jan 2023)
  v2_pai2.ino        # Second version — full scheduler with dimming (Oct 2023)
```

## What I Learned

- Arduino real-time clock integration (DS1302 via bit-banged protocol)
- L298N motor driver repurposed for PWM LED dimming control
- EEPROM read/write for persistent configuration storage
- Non-blocking timing with `millis()` to avoid `delay()` in control loops
- Custom LCD characters (the bird icon on the display)
- Designing a usable two-button menu interface on constrained hardware
