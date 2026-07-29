# Dual Motor Peristaltic Pump Control System

Arduino-based pump controller using a CNC Shield V3 with TMC2209 stepper drivers, running two stepper motors for synchronized inlet/outlet operation.

## 📋 Overview

This project provides precise control of a dual-motor peristaltic pump system:
- **Motor 1 (Outlet)**: Pumps water OUT via X-axis connector (D2, D5)
- **Motor 2 (Inlet)**: Pumps water IN via Y-axis connector (D3, D6)
- **Sequence**: Inlet → 5-second pause → Outlet (extended for chamber drying)

## 🔧 Hardware Requirements

- **Microcontroller**: Arduino Uno R3 (ATmega328P)
- **Shield**: CNC Shield V3
- **Motor Drivers**: 2× TMC2209 (generic module)
- **Motors**: 2× NEMA stepper motors (bipolar, 4-wire, 200 steps/rev)
- **Power**: 24V DC external power supply (separate from USB)
- **Connectors**: X-axis (Motor 1 outlet), Y-axis (Motor 2 inlet)

> ⚠️ **Do not exceed ~29V.** The TMC2209's maximum motor supply voltage is far lower
> than the A4988 (35V) or DRV8825 (45V) this project previously used. A supply that
> was safe for those will destroy a TMC2209.

## 📌 Pinout

| Signal | Arduino Pin | Function |
|--------|-----------|----------|
| Motor 1 Step | D2 | X-axis step pulse |
| Motor 1 Dir | D5 | X-axis direction |
| Motor 2 Step | D3 | Y-axis step pulse |
| Motor 2 Dir | D6 | Y-axis direction |
| Enable | D8 | Shared enable (LOW=on) |
| GND | GND | Ground |
| 24V | Shield | External motor power (max ~29V) |

## 🚀 Quick Start

### 1. Hardware Setup
- Connect 24V DC power supply to CNC Shield (max ~29V with TMC2209)
- Connect Motor 1 to X-axis connector (A+/A-/B+/B-)
- Connect Motor 2 to Y-axis connector (A+/A-/B+/B-)
- Connect Arduino Uno to CNC Shield
- Connect USB cable to Arduino for programming

### 2. Upload Firmware
```bash
# With PlatformIO installed:
platformio run -d . -e uno --target upload
```

### 3. Open Serial Monitor
```bash
platformio device monitor -p COM5 -b 9600
```

### 4. Run Commands

| Command | Action |
|---------|--------|
| `pump` | Run full cycle: Inlet (450 rev) → Pause (5s) → Outlet (520 rev), ~3.3 min |
| `start` | Run Motor 1 (outlet) continuously |
| `start2` | Run Motor 2 (inlet) continuously |
| `stop` | Stop all motors immediately |
| `fwd1` | Set Motor 1 forward direction |
| `rev1` | Set Motor 1 reverse direction |
| `fwd2` | Set Motor 2 forward direction |
| `rev2` | Set Motor 2 reverse direction |
| `test` | Test enable/disable (2s on, 1s off) |

## ⚙️ Configuration

Edit [src/main.cpp](src/main.cpp) to adjust:

```cpp
#define STEP_DELAY 1000         // Full step period in microseconds (~300 RPM)
#define STEPS_PER_REV 200       // Steps per motor revolution
#define PUMP_PAUSE 5000         // Pause between phases (milliseconds)
```

**Current pump sequence** (the multiplier is *revolutions*, not steps):
- Inlet: `STEPS_PER_REV * 450` = 450 rev = 90,000 steps ≈ 90 s
- Outlet: `STEPS_PER_REV * 520` = 520 rev = 104,000 steps ≈ 104 s (extended for drying)
- Full cycle ≈ 3.3 minutes

## 🌡️ Thermal Management

**Current status: resolved.** With TMC2209 drivers at Vref 0.50 V, the drivers measure
comfortably below 50 °C after a full `pump` cycle. The TMC2209 does not warn until
~120 °C and does not shut down until ~150 °C, so there is substantial margin.

Driver temperature is set mainly by the **Vref current-limit setting**, not by step
rate — the driver chops each coil to the Vref-set current regardless of how fast you
step it. Slowing the motor down mostly just lengthens the run. Check Vref first.

`STEP_DELAY` matters for a different reason: **stalling**. A loaded NEMA 17 will not
track much above ~300-400 RPM. Past that the motor pumps no fluid while drawing full
current — the hottest possible state. Note that the TMC2209's StealthChop mode is
near-silent, so you cannot rely on hearing a stall the way you could with an A4988 or
DRV8825.

Judge drivers and motors by different standards: a driver you cannot touch indicates a
problem, whereas stepper motors normally run at 60-80 °C and are rated for it.

See [CONFIGURATION.md](CONFIGURATION.md) for the full tuning procedure and the history
of the original overheating fault.

## 📂 Project Structure

```
motor_scheme/
├── README.md                    # This file
├── WIRING.md                    # Detailed wiring guide
├── TROUBLESHOOTING.md           # Common issues & solutions
├── platformio.ini               # PlatformIO configuration
├── src/
│   └── main.cpp                 # Arduino firmware (dual-motor control)
├── lib/                         # (empty - no external libraries)
└── .gitignore
```

## 🔍 Build Information

- **Flash Usage**: 6882 bytes / 32256 bytes (21.3%)
- **RAM Usage**: 1708 bytes / 2048 bytes (83.4%)
- **Compile Time**: ~5 seconds
- **Upload Time**: ~1 second

## 🐛 Troubleshooting

**Motors not moving:**
- Check 24V power supply is connected **and switched on**
- Verify wiring matches pinout table
- Run `test` command to verify enable signal

**Motors move too slow:**
- Decrease `STEP_DELAY` in 250 µs steps (practical floor ~500 µs / 600 RPM before stalling)
- Increase revolution counts in `pumpSequence()`

**Motor doesn't turn (stalling):**
- *Increase* `STEP_DELAY` to 1500-2000 µs
- Verify Vref — too little current also prevents rotation
- TMC2209 StealthChop is quiet, so a stall may be silent rather than buzzing

**Drivers overheating:**
- Check Vref first — this is the dominant factor by a wide margin
- Increase `PUMP_PAUSE` for cooling time
- Reduce revolution counts to shorten time energized
- Add airflow over the drivers

**Nothing moves at all:**
- Confirm the 24V supply is on — USB alone runs the Arduino and all serial output
  perfectly while the coils get nothing
- Time the `start` command: ~20 s means the Arduino is stepping correctly and the
  fault is downstream. See [TROUBLESHOOTING.md](TROUBLESHOOTING.md).

See [TROUBLESHOOTING.md](TROUBLESHOOTING.md) for detailed diagnostics.

## 📚 Documentation

- [WIRING.md](WIRING.md) - Pin connections and motor wiring
- [TROUBLESHOOTING.md](TROUBLESHOOTING.md) - Debugging guide
- [DIAGNOSTIC_CHECKLIST.md](DIAGNOSTIC_CHECKLIST.md) - Hardware verification

## 📝 License

MIT License - Free to use and modify

## 🎯 Use Case

Ideal for:
- Peristaltic pump fluid dosing systems
- Laboratory sample handling
- Automated water circulation
- Irrigation control systems
- Medical/analytical equipment

---

**Hardware**: Arduino Uno R3 + CNC Shield V3 + 2× TMC2209 @ 24V  
**Firmware Size**: 6.9 KB  
**Serial Speed**: 9600 baud
