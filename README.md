# Arduino Bird Light Controller

A personal home automation project built to solve a real family need — a programmable light controller that simulates natural daylight cycles for a pet bird.

## The Story

A family member has a bird that depends on consistent light exposure to maintain healthy sleep and activity cycles. Leaving lights on manually was unreliable, and commercial timers lacked the gradual sunset effect that makes the transition natural.

So I built one from scratch with an Arduino.

The result: a standalone controller with a real-time clock, a 16x2 LCD interface, two buttons to configure everything on-device, and a motor driver powering an LED light. It turns on at a set time, runs at full brightness, and then — one hour before the configured off-time — begins a smooth 60-minute gradual dimming, simulating a natural sunset. Settings survive power cuts because they're stored in EEPROM.

The project went through several iterations over about two years:

| Version | File | Date | What changed |
|---------|------|------|--------------|
| v1 — Basic clock | `history/v1_clock.ino` | Jan 2023 | DS1302 RTC + LCD display only |
| v2 — Full scheduler | `history/v2_pai2.ino` | Oct 2023 | On/off scheduling, EEPROM persistence, dimming |
| v3 — Refined | `bird_light.ino` | Feb 2025 | Improved dimming logic, state tracking, bug fixes |
| **v4 — Better UX** | **`bird_light_v2.ino`** | **2025** | **State machine menu, always-visible status screen, fast-increment, hour+minute config, LightScheduler library** |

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
  ┌──────────┐       ┌─────────────────────────┐       ┌─────────────┐
  │  DS1302  │       │       Arduino Uno        │       │  LCD 16x2   │
  │  (RTC)   ├─D5───→ RST               SDA ───┼──────→│   (I2C)     │
  │          ├─D6───→ DAT               SCL ───┼──────→│             │
  │          ├─D7───→ CLK                      │       └─────────────┘
  └──────────┘       │                         │
                     │                D11 ─────┼──→ [Button 1]
                     │                D12 ─────┼──→ [Button 2]
                     │                         │
                     │          D2 (IN1) ──────┼──┐
                     │          D3 (IN2) ──────┼──┤    ┌──────────────────┐
                     │          D9 (ENA) ──────┼──┴───→│     L298N        │
                     └─────────────────────────┘       │                  │
                                               12V ───→│ VS          OUT+ ├──→ LED (+)
                                               GND ───→│ GND         OUT- ├──→ LED (-)
                                                        └──────────────────┘
```

| Pin | Component | Function |
|-----|-----------|----------|
| D2 | L298N IN1 | Motor direction |
| D3 | L298N IN2 | Motor direction |
| D9 | L298N ENA | PWM brightness control |
| D5 | DS1302 RST | RTC chip enable |
| D6 | DS1302 DAT | RTC data |
| D7 | DS1302 CLK | RTC clock |
| D11 | Button 1 | Menu / show time |
| D12 | Button 2 | Config / adjust |
| SDA/SCL | LCD (I2C) | Display |

## How It Works (v4)

**Idle screen** — always visible, no button needed:
```
08:00->22:00   🐦     ← ON time → OFF time
14:35:22   ON         ← current time + status (ON / OFF / 47%)
```

**Button flow:**
```
IDLE
  BTN1 short → Set clock
                 BTN1 = increment hour   BTN2 = confirm → next
                 BTN1 = increment minute BTN2 = confirm → back to idle
  BTN2 short → Set schedule
                 Set ON  hour  → BTN1 inc  BTN2 next
                 Set ON  min   → BTN1 inc  BTN2 next
                 Set OFF hour  → BTN1 inc  BTN2 next
                 Set OFF min   → BTN1 inc  BTN2 save → idle

Hold BTN1     → fast increment (accelerates after 800ms)
No input 8s   → auto-return to idle
```

**Light behaviour:**
```
ON time                OFF time           OFF time + 60 min
  │                       │                      │
  ├── full brightness ─────┤── gradual dim 255→0 ─┤── OFF until next day
```

## Features

- **Always-on status screen** — shows ON/OFF schedule and current state without pressing anything
- **Separate hour and minute setting** — no more incrementing minute by minute through 60 values to change the hour
- **Hold to fast-increment** — hold BTN1 to accelerate through values
- **State machine menu** — clean navigation without nested while loops
- **Gradual sunset dimming** — 60-minute smooth fade using [LightScheduler](https://github.com/IAMTorres/LightScheduler)
- **EEPROM persistence** — schedule survives power cuts
- **Real-time clock** — DS1302 with battery backup

## Libraries Required

- `Wire.h` — I2C communication (built-in)
- `DS1302.h` — RTC module driver ([Makuna/Rtc](https://github.com/Makuna/Rtc))
- `LiquidCrystal_I2C.h` — LCD via I2C ([johnrickman/LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C))
- `LightScheduler.h` — scheduling + dimming ([IAMTorres/LightScheduler](https://github.com/IAMTorres/LightScheduler))
- `EEPROM.h` — persistent storage (built-in)

## Project Structure

```
bird_light_v2.ino    # Current version — improved UX (2025)
bird_light.ino       # Previous version (Feb 2025)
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
