# Stepper Motor Troubleshooting Guide

## ⚠️ CRITICAL: Motor Won't Move - First Check This!

### 1. **Power Supply** (Most Common Issue!)
- [ ] Do you have a 24V DC power supply connected to the CNC Shield?
- [ ] Is the power connected to the shield's GND and +VCC pins (NOT USB power)?
- [ ] USB power ALONE cannot drive the stepper motor - the shield needs dedicated power!

**What to check:**
- Positive wire from power supply → +VCC on shield
- Negative wire from power supply → GND on shield
- Motor wires connected to A+ A- B+ B- pins (bipolar stepper)

---

### 2. **Arduino Wiring** (CNC Shield V3 Standard)
The code expects these pins:
- **Pin 2 (D2)** = Step signal
- **Pin 5 (D5)** = Direction signal  
- **Pin 8 (D8)** = Enable/Disable (LOW = on, HIGH = off)

**Verify connections:**
```
Arduino → CNC Shield
  D2    → X-Axis STEP
  D5    → X-Axis DIR
  D8    → ENABLE
  GND   → GND
```

---

### 3. **Test the Motor** (Diagnostic Commands)

After uploading the new code, open Serial Monitor (COM5, 9600 baud) and send:

#### Step 1: Send `test`
```
>> test
```
**Expected:** Motors energize for 2 seconds — shafts become hard to turn by hand
- **If YES:** Enable path and current are working; check motor power if still no motion
- **If NO:** Check Arduino pin wiring (D2, D5, D8) and Vref

Note: with TMC2209 StealthChop this is **near-silent**. Judge it by holding torque, not
by sound. If the shaft is enclosed in a pump head, rest a finger on the motor *body* —
an energized stepper always vibrates slightly and warms up.

#### Step 2: Send `start` and time it
```
>> start
```
`start` runs Motor 1 for 100 revolutions = 20,000 steps.

**Expected:** returns `Motor sequence complete` after ~20 s (20000 × STEP_DELAY)
- **If ~20 s:** the Arduino is stepping correctly. The fault is downstream — motor
  power, Vref, driver orientation, or motor wiring. Stop debugging the firmware.
- **If instant:** step generation is broken. Check `STEP_DELAY` and `rotateSteps()`.

This works even when nothing moves, because the firmware reports success either way.

#### Step 3: Confirm current is actually flowing
With the shaft inaccessible, watch the **supply's current readout** during `start`:
- **Current jumps a few hundred mA** → coils are driven; any fault is mechanical
- **Current flat at idle** → nothing reaching the coils; check Vref and orientation

---

### 4. **Motor Not Spinning - Diagnosis Flowchart**

```
Motor not moving?
├─ Hear clicking sound?
│  └─ YES → Motor gets power, check motor wiring
│  └─ NO  → Go to next step
├─ Can you send commands?
│  └─ YES → Arduino works, check pins 2, 5, 8
│  └─ NO  → Check USB cable, check Arduino in Device Manager
├─ Is 24V supply plugged into shield?
│  └─ YES → Check voltage with multimeter
│  └─ NO  → THIS IS YOUR PROBLEM! Connect power supply!
```

---

### 5. **Adjust Motor Speed**

In `src/main.cpp`, change this line:
```cpp
#define STEP_DELAY 1000  // Change this number
```

- **Smaller = Faster** (e.g., 500)
- **Larger = Slower** (e.g., 2000)
- **Typical range:** 500-2000 microseconds

`STEP_DELAY` is the full step period, so `RPM = (1000000 / STEP_DELAY) / 200 * 60`.
At 1000 µs that is 300 RPM. Below ~500 µs (600 RPM) a loaded pump head will
usually stall — the motor buzzes, does not turn, and runs at its hottest.

---

### 6. **Confirm the Arduino Is Actually Stepping**

There is no `pulse` command — earlier versions of this document listed one, but it was
never implemented. The available commands are exactly those in the startup banner.

Instead, **time the `start` command**. It runs 100 revolutions (20,000 steps), so its
duration is a direct check on step generation:

```
expected duration = 20000 x STEP_DELAY
                  = 20 s at STEP_DELAY 1000
```

- **Takes ~20 s** → the Arduino is pulsing correctly. Any fault is downstream:
  motor supply, driver, Vref, or motor wiring. Stop debugging the firmware.
- **Returns instantly** → step generation is broken. Check `STEP_DELAY` and the
  `rotateSteps()` loop.

This isolates the Arduino from the hardware without a scope, and it works even when
nothing is moving — the firmware reports success regardless of whether the motor turns.

---

## Serial Commands

| Command | Action |
|---------|--------|
| `pump`  | Full cycle: inlet 450 rev → 5 s pause → outlet 520 rev (~3.3 min) |
| `test`  | Enable/disable test (2 seconds) - checks if motor gets power |
| `start` | Run Motor 1 (X, outlet) for 100 revolutions (~20 s) |
| `start2`| Run Motor 2 (Y, inlet) for 100 revolutions (~20 s) |
| `fwd1` / `rev1` | Set Motor 1 direction |
| `fwd2` / `rev2` | Set Motor 2 direction |
| `stop`  | Stop immediately (checked every step during a run) |

These are the complete set, matching the startup banner. There is no `pulse`, `fwd`, or
`rev` command despite earlier revisions of this document listing them.

---

## Common Issues & Solutions

| Problem | Likely Cause | Solution |
|---------|-------------|----------|
| No response | Arduino not connected | Check USB cable, COM port |
| Motor doesn't move but Arduino works | No power supply | Connect 24V DC to shield |
| Clicking but no rotation | Motor wired wrong | Check A+/A-/B+/B- wire order |
| Motor too slow/fast | STEP_DELAY too high/low | Adjust STEP_DELAY constant |
| Motor "cogging" | Microstepping issue | Check DIP switch settings on shield |
| Driver overheating | Vref too high | Reduce Vref; see CONFIGURATION.md |
| Motor warm (60-80°C) | Normal for steppers | Not a fault — judge drivers, not motors |

---

## Wiring Diagram Reference

```
24V Power Supply
    ├─ Positive → CNC Shield VCC
    └─ Negative → CNC Shield GND

Arduino Uno
    ├─ D2  → CNC Shield X-STEP
    ├─ D5  → CNC Shield X-DIR
    ├─ D8  → CNC Shield ENABLE
    └─ GND → CNC Shield GND

Stepper Motor (NEMA 17 typical)
    ├─ A+  (Red)    → CNC Shield A+
    ├─ A-  (Blue)   → CNC Shield A-
    ├─ B+  (Green)  → CNC Shield B+
    └─ B-  (Yellow) → CNC Shield B-
```

---

## Still Not Working?

1. Verify 24V DC supply voltage with multimeter
2. Check all solder joints on CNC Shield for cold connections
3. Verify stepper motor is not mechanically jammed
4. Try a different USB cable for Arduino connection
5. Double-check microstepping jumper settings under the driver

Good luck! 🚀
