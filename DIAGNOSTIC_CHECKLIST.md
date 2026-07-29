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

- [ ] Do you have a separate 24V DC power supply?
- [ ] Is the positive wire connected to CNC Shield **+VCC**?
- [ ] Is the negative wire connected to CNC Shield **GND**?

**❌ USB power alone will NOT work for the motor!**

### CHECKLIST 3: Microstepping Jumpers

Look for the jumper pins under each driver socket on the CNC Shield:
- [ ] Both driver sockets configured the same way
- [ ] Check they haven't been disturbed during a driver swap

### CHECKLIST 4: Vref

- [ ] Vref set on **both** drivers — they are independent, and a new module sits at
      whatever position the factory left it
- [ ] Measured with USB power **on** (Vref reads 0.00 V on an unpowered board)
- [ ] Correct formula for the driver actually fitted — A4988, DRV8825, and TMC2209 all
      differ, and a value carried across a swap will be wrong

## What to check FIRST:

1. **Is the 24V supply switched ON?** USB alone runs the Arduino, the serial banner,
   and step pulse generation perfectly while the coils get nothing.
2. **Time the `start` command** - ~20 s means the Arduino is stepping correctly and the
   fault is downstream. Instant return means step generation is broken.
3. **Check Pin D8 wire exists** - Is there actually a wire from Arduino D8 to ENABLE?
4. **Check motor is plugged in** - All 4 wires to the X-axis slot?

## Send me:
Tell me YES or NO for:
1. Is there a wire from Arduino D8 to the CNC Shield ENABLE pin?
2. Do you have a 24V DC power supply connected?
3. Is the stepper motor physically connected to the shield?
