# HiLetgo CNC Shield V3 + Arduino Uno Wiring Guide

## Power Supply Connection (CRITICAL!)
```
24V DC Power Supply
    │
    ├─ RED wire    → CNC Shield VCC (top right, marked +)
    └─ BLACK wire  → CNC Shield GND (bottom right)
```

## Arduino to CNC Shield
```
Arduino Uno          CNC Shield V3
    D2      ─────►  X-STEP (Step signal)
    D5      ─────►  X-DIR  (Direction)
    D8      ─────►  ENABLE (Enable/Disable)
    GND     ─────►  GND
```

## Stepper Motor (Bipolar - 4 wires)
Connect to CNC Shield X-axis slot:
```
Motor Wires        CNC Shield
   Red (A+)    ──► A+
   Blue (A-)   ──► A-
   Green (B+)  ──► B+
   Yellow (B-) ──► B-
```

## What Each Pin Does
- **Step (D2)**: Receives pulse signals - each HIGH→LOW = 1 step
- **Direction (D5)**: Controls rotation direction - HIGH=forward, LOW=reverse  
- **Enable (D8)**: Controls power to motor - LOW=enabled, HIGH=disabled
- **GND**: Ground for power supply and Arduino

## Peristaltic Pump Specific
For a peristaltic pump, you typically want:
- Smooth constant rotation (not microstepping)
- Consistent flow rate (adjust STEP_DELAY)
- Ability to reverse direction (for backflow)

## Verification Checklist
- [ ] 24V power supply plugged in **and switched on** (USB alone runs all serial
      output normally while the coils get nothing)
- [ ] Supply is 24V, not higher — TMC2209 maximum is ~29V
- [ ] Arduino connected via USB
- [ ] Wires not reversed
- [ ] Driver orientation matches the socket silkscreen (backwards = instant failure)
- [ ] Motor 1 on X-axis, Motor 2 on Y-axis (A+/A-/B+/B-)
- [ ] No loose connections
- [ ] Vref set on **both** drivers — they are independent

## Test Commands (in Serial Monitor at 9600 baud)
```
test    → Enable both motors 2 s, then disable (checks enable path)
start   → Run Motor 1 (X) for 100 revolutions, ~20 s
start2  → Run Motor 2 (Y) for 100 revolutions, ~20 s
fwd1    → Set Motor 1 forward direction
stop    → Stop immediately (checked every step during a run)
```

There is no `pulse` command. To confirm the Arduino is stepping, time `start`: ~20 s
means step generation is correct and any fault is downstream of the Arduino.
