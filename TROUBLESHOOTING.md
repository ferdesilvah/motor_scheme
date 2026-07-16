# Stepper Motor Troubleshooting Guide

## ⚠️ CRITICAL: Motor Won't Move - First Check This!

### 1. **Power Supply** (Most Common Issue!)
- [ ] Do you have a 12-36V DC power supply connected to the CNC Shield?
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
**Expected:** Motor electromagnet clicks/buzzes for 2 seconds
- **If YES:** Wiring is correct, but motor power is missing!
- **If NO:** Check Arduino pin wiring (D2, D5, D8)

#### Step 2: Send `pulse`  
```
>> pulse
```
**Expected:** You should hear/feel a single click from the motor
- **If YES:** Motor stepping works, speed needs adjustment
- **If NO:** Check motor wiring or power supply

#### Step 3: Send `fwd` then `start`
```
>> fwd
>> start
```
**Expected:** Motor spins smoothly for 5 revolutions
- **If YES:** Everything works! Adjust speed if needed
- **If NO:** Check motor power supply voltage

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
├─ Is 12-36V supply plugged into shield?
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

---

### 6. **Test with Single Pulses**

To verify the motor responds without running it fully:
```
>> pulse
>> pulse  
>> pulse
```

Each pulse = 1 step. Count clicks to verify motor is stepping.

---

## Serial Commands

| Command | Action |
|---------|--------|
| `test`  | Enable/disable test (2 seconds) - checks if motor gets power |
| `pulse` | Send single step pulse |
| `fwd`   | Set direction forward |
| `rev`   | Set direction reverse |
| `start` | Run pump (5 revolutions) |
| `stop`  | Stop immediately |

---

## Common Issues & Solutions

| Problem | Likely Cause | Solution |
|---------|-------------|----------|
| No response | Arduino not connected | Check USB cable, COM port |
| Motor doesn't move but Arduino works | No power supply | Connect 12-36V DC to shield |
| Clicking but no rotation | Motor wired wrong | Check A+/A-/B+/B- wire order |
| Motor too slow/fast | STEP_DELAY too high/low | Adjust STEP_DELAY constant |
| Motor "cogging" | Microstepping issue | Check DIP switch settings on shield |
| Motor overheating | Current too high | Reduce current pot on A4988 |

---

## Wiring Diagram Reference

```
12-36V Power Supply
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

1. Verify 12-36V DC supply voltage with multimeter
2. Check all solder joints on CNC Shield for cold connections
3. Verify stepper motor is not mechanically jammed
4. Try a different USB cable for Arduino connection
5. Double-check DIP switch settings on A4988 driver

Good luck! 🚀
