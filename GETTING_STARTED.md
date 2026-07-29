# Getting Started Guide

Step-by-step instructions for setting up and running the dual motor pump system.

## Prerequisites

- Windows, macOS, or Linux
- Arduino Uno R3
- CNC Shield V3 with 2× TMC2209 drivers (24V supply, max ~29V)
- 2× NEMA stepper motors (200 steps/rev)
- 24V DC power supply
- USB cable for Arduino programming
- Python 3.6+ (optional, for serial testing)

## Installation

### 1. Install PlatformIO

**Option A: VS Code Extension (Recommended)**
- Install Visual Studio Code
- Go to Extensions → Search "PlatformIO"
- Install "PlatformIO IDE"
- Restart VS Code

**Option B: Command Line**
```bash
pip install platformio
```

### 2. Clone/Download This Repository

```bash
git clone https://github.com/yourusername/motor_scheme.git
cd motor_scheme
```

Or download ZIP and extract.

### 3. Connect Hardware

1. **Connect Arduino to CNC Shield**
   - Align headers and press down firmly
   - Arduino USB port should face outward

2. **Connect Motors**
   - Motor 1 (outlet) → X-axis connector (A+, A-, B+, B-)
   - Motor 2 (inlet) → Y-axis connector (A+, A-, B+, B-)

3. **Connect Power Supply**
   - 24V (+) → Red screw terminal on shield
   - 24V (-) → Black screw terminal on shield
   - Power supply (-) → Arduino GND (common ground)

4. **Connect USB**
   - USB cable from Arduino → Computer

### 4. Identify COM Port

**Windows:**
```powershell
# In PowerShell or Device Manager
# Look for "Arduino Uno" or "COM5", "COM6", etc.
Get-WmiObject Win32_SerialPort | Select-Object Name, DeviceID
```

**macOS/Linux:**
```bash
ls /dev/ttyUSB* /dev/ttyACM*
# Usually /dev/ttyUSB0 or /dev/ttyACM0
```

Update `platformio.ini` if your COM port differs:
```ini
[env:uno]
upload_port = COM5  # Change this to your port
```

### 5. Build and Upload Firmware

**Using VS Code:**
1. Open project folder in VS Code
2. Click PlatformIO icon (alien head) in sidebar
3. Project Tasks → Build → Upload

**Using Command Line:**
```bash
cd motor_scheme
platformio run -e uno --target upload
```

Wait for `[SUCCESS]` message.

### 6. Open Serial Monitor

**Using VS Code:**
1. Click PlatformIO sidebar
2. Project Tasks → Monitor

**Using Command Line:**
```bash
platformio device monitor -p COM5 -b 9600
```

**Using Python:**
```python
import serial
ser = serial.Serial('COM5', 9600, timeout=1)
ser.write(b'pump\n')
```

## First Test

In serial monitor, type: `test`

You should see:
```
--- MOTOR TEST ---
Testing Enable/Disable...

Enabling both motors for 2 seconds...
Motor 1 ENABLED
Motor 2 ENABLED
Disabling both motors...
Motor 1 DISABLED
Motor 2 DISABLED

Test complete!
Did you hear/feel both motors electromagnet engage?
```

If you hear a clicking/vibration sound, wiring is correct!

## Run Pump Sequence

Type: `pump`

Expected output:
```
[PUMP SEQUENCE] Phase 1: INLET (Motor 2) - Pumping water IN...
Motor 2 ENABLED
Motor 2 DISABLED
Motor sequence complete

[PUMP SEQUENCE] Pausing for 2 seconds...

[PUMP SEQUENCE] Phase 2: OUTLET (Motor 1) - Pumping water OUT...
Motor 1 ENABLED
Motor 1 DISABLED
Motor sequence complete

[PUMP SEQUENCE] Complete! Chamber should be dry.
```

Both motors should spin during their respective phases.

## Common Issues

**"Port not found COM5"**
- Check Device Manager for correct port
- Update `platformio.ini` with actual port
- Try different USB cable

**"Motors not moving"**
- Verify 24V power supply is ON
- Check wiring against WIRING.md
- Run `test` command to verify enable signal

**"Motors move too slow"**
- Decrease `STEP_DELAY` in src/main.cpp (line ~24)
- Try 750 µs (400 RPM) instead of 1000 µs — watch for stalling

**"Motors buzz or whine but don't turn"**
- The motor is stalling. *Increase* `STEP_DELAY` to 1500-2000 µs
- A loaded pump head will not track much above ~300-400 RPM

**"Drivers getting hot"**
- Check the Vref current pot first — it sets coil current regardless of speed
- Increase `PUMP_PAUSE` to give the drivers cooling time
- Reduce revolution counts in pumpSequence() to shorten time energized
- Check heatsinks are making contact; add airflow

See [TROUBLESHOOTING.md](TROUBLESHOOTING.md) for detailed diagnostics.

## Next Steps

1. **Adjust Speed**: Edit `STEP_DELAY` in src/main.cpp
2. **Modify Pump Duration**: Change step counts in `pumpSequence()` function
3. **Test With Fluid**: Connect pump inlet/outlet and run with actual fluid
4. **Add Sensors**: Integrate flow sensors or pressure sensors
5. **Create Automation**: Build scripts to run pump on schedule

## Key Commands

| Command | Purpose |
|---------|---------|
| `pump` | Full cycle: Inlet → Pause → Outlet |
| `start` | Run Motor 1 (outlet) continuously |
| `start2` | Run Motor 2 (inlet) continuously |
| `stop` | Emergency stop all motors |
| `fwd1` / `rev1` | Control Motor 1 direction |
| `fwd2` / `rev2` | Control Motor 2 direction |
| `test` | Verify motors respond to enable signal |

## Performance Specs

- **Speed**: 1000 µs per step ≈ 300 RPM (adjustable)
- **Max Current**: ~1A per motor (depends on power supply)
- **Resolution**: 200 steps/revolution (standard NEMA)
- **Serial**: 9600 baud
- **Flash Used**: 6.9 KB / 32 KB
- **RAM Used**: 1.7 KB / 2 KB

## Getting Help

1. Check [TROUBLESHOOTING.md](TROUBLESHOOTING.md)
2. Review [WIRING.md](WIRING.md) for pinout verification
3. Search GitHub issues
4. Create new GitHub issue with:
   - Error message
   - Steps to reproduce
   - Hardware setup description

---

**Ready to pump?** Open serial monitor and send `pump` command! 🚀
