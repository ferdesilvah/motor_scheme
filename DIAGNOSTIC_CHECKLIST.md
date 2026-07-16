# Motor Not Responding - Diagnostic Checklist

## Your Situation:
✅ Arduino is communicating correctly
✅ All commands being received
❌ No sound from motor during enable test

## This means the signals are NOT reaching the motor. Check these in order:

### CHECKLIST 1: Physical Wiring (Most Critical)

**Arduino to CNC Shield pins:**
- [ ] Wire from **Arduino D8** → **CNC Shield ENABLE** pin
- [ ] Wire from **Arduino D2** → **CNC Shield X-STEP** pin  
- [ ] Wire from **Arduino D5** → **CNC Shield X-DIR** pin
- [ ] Wire from **Arduino GND** → **CNC Shield GND**

**Motor to CNC Shield:**
- [ ] 4-wire stepper connected to **X-axis slot** (A+, A-, B+, B-)
- [ ] Wires firmly inserted (not loose)

### CHECKLIST 2: Power Supply (Critical!)

- [ ] Do you have a separate 12-36V DC power supply?
- [ ] Is the positive wire connected to CNC Shield **+VCC**?
- [ ] Is the negative wire connected to CNC Shield **GND**?

**❌ USB power alone will NOT work for the motor!**

### CHECKLIST 3: DIP Switches

Look for 6 small switches on the A4988 driver on the CNC Shield:
- [ ] All switches should be in the **same position** (usually DOWN)
- [ ] Check they haven't been switched to different positions

## What to check FIRST:

1. **Check Pin D8 wire exists** - Is there actually a wire from Arduino D8 to ENABLE?
2. **Check 12-36V power** - Do you have an external power supply?
3. **Check motor is plugged in** - All 4 wires to the X-axis slot?

## Send me:
Tell me YES or NO for:
1. Is there a wire from Arduino D8 to the CNC Shield ENABLE pin?
2. Do you have a 12-36V DC power supply connected?
3. Is the stepper motor physically connected to the shield?
