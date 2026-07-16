# HiLetgo CNC Shield V3 + Arduino Uno Wiring Guide

## Power Supply Connection (CRITICAL!)
```
12-36V DC Power Supply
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
- [ ] 12-36V power supply plugged in
- [ ] Arduino connected via USB
- [ ] Wires not reversed
- [ ] Motor connected to X-axis (A+/A-/B+/B-) not Y or Z
- [ ] No loose connections
- [ ] A4988 heatsink in place (if installed)

## Test Commands (in Serial Monitor at 9600 baud)
```
test    → Verify power connection (2 sec enable/disable cycle)
pulse   → Send single step (verify motor wiring)
fwd     → Set forward direction
start   → Run pump for 5 revolutions
stop    → Stop immediately
```
