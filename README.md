# Dual Motor Peristaltic Pump Control System

Arduino-based pump controller using HiLetgo A4988 V3 CNC Shield with two stepper motors for synchronized inlet/outlet operation.

## 📋 Overview

This project provides precise control of a dual-motor peristaltic pump system:
- **Motor 1 (Outlet)**: Pumps water OUT via Y-axis connector (D3, D6)
- **Motor 2 (Inlet)**: Pumps water IN via X-axis connector (D2, D5)
- **Sequence**: Inlet → 2-second pause → Outlet (extended for chamber drying)

**Thermal optimized** for extended operation with heatsink-equipped A4988 drivers.

## 🔧 Hardware Requirements

- **Microcontroller**: Arduino Uno R3 (ATmega328P)
- **Motor Driver**: HiLetgo A4988 V3 CNC Shield
- **Motors**: 2× NEMA stepper motors (bipolar, 4-wire, 200 steps/rev)
- **Power**: 12-36V DC external power supply (separate from USB)
- **Connectors**: X-axis (Motor 1 outlet), Y-axis (Motor 2 inlet)

## 📌 Pinout

| Signal | Arduino Pin | Function |
|--------|-----------|----------|
| Motor 1 Step | D2 | X-axis step pulse |
| Motor 1 Dir | D5 | X-axis direction |
| Motor 2 Step | D3 | Y-axis step pulse |
| Motor 2 Dir | D6 | Y-axis direction |
| Enable | D8 | Shared enable (LOW=on) |
| GND | GND | Ground |
| 12-36V | Shield | External motor power |

## 🚀 Quick Start

### 1. Hardware Setup
- Connect 12-36V DC power supply to CNC Shield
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
| `pump` | Run full cycle: Inlet (450 steps) → Pause (2s) → Outlet (520 steps) |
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
#define STEP_DELAY 150          // Microseconds between steps (lower = faster)
#define STEPS_PER_REV 200       // Steps per motor revolution
#define PUMP_PAUSE 2000         // Pause between cycles (milliseconds)
```

**Current pump sequence:**
- Inlet duration: `STEPS_PER_REV * 450` steps
- Outlet duration: `STEPS_PER_REV * 520` steps (extended for drying)

## 🌡️ Thermal Management

The A4988 drivers with heatsinks can run hot during continuous operation:
- **STEP_DELAY = 150µs** provides 2x faster speed vs 300µs
- **Pump durations optimized** to balance flow with thermal load
- **Extended pause** between cycles allows cooling

Increase `STEP_DELAY` if drivers overheat, or reduce pump step counts.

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
- Check 12-36V power supply is connected
- Verify wiring matches pinout table
- Run `test` command to verify enable signal

**Motors move too slow:**
- Decrease `STEP_DELAY` (min ~100µs)
- Increase step counts in `pumpSequence()`

**Drivers overheating:**
- Increase `STEP_DELAY` (tradeoff: slower speed)
- Reduce pump step counts
- Increase `PUMP_PAUSE` for cooling time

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

**Hardware**: Arduino Uno R3 + HiLetgo A4988 V3 Shield  
**Firmware Size**: 6.7 KB  
**Serial Speed**: 9600 baud
