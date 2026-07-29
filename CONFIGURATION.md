# Configuration Guide

Detailed parameter tuning for the dual motor pump system.

## Validated Configuration

The current known-good setup. Verified over a full `pump` cycle with drivers below 50 °C.

| Item | Value |
|------|-------|
| Controller | Arduino Uno R3 + CNC Shield V3 |
| Drivers | 2× TMC2209 (generic module) |
| Motor supply | 24 V (**TMC2209 max ~29 V — do not raise**) |
| Vref | 0.50 V, both drivers |
| `STEP_DELAY` | 1000 µs (~300 RPM) |
| `PUMP_PAUSE` | 5000 ms |
| Inlet (Motor 2, Y) | 450 revolutions ≈ 90 s |
| Outlet (Motor 1, X) | 520 revolutions ≈ 104 s |
| Full cycle | ~3.3 min |

The exact coil current at 0.50 V depends on the module's sense resistors, which are not
documented for this generic part (0.11 Ω is typical for the class). The setting is
validated empirically — it drives the pump reliably and runs cool — rather than derived
from a datasheet figure. If the pump later stalls under higher back-pressure, there is
ample thermal headroom to raise Vref.

## Motor Speed Control

### STEP_DELAY Parameter

The **full step period** in microseconds. `rotateSteps()` splits it into two halves
(`STEP_DELAY / 2` high, `STEP_DELAY / 2` low), so one step costs `STEP_DELAY` total.

**Location**: `src/main.cpp` line 24

```cpp
#define STEP_DELAY 1000  // Full step period in microseconds (~300 RPM)
```

**Speed**:

```
RPM = (1000000 / STEP_DELAY) / STEPS_PER_REV * 60
```

| STEP_DELAY | Steps/s | RPM | 450 rev takes | Notes |
|-----------|---------|-----|---------------|-------|
| 250 µs | 4000 | 1200 | 22 s | Will stall |
| 500 µs | 2000 | 600 | 45 s | Likely stalls under load |
| 1000 µs | 1000 | 300 | 90 s | **Current setting** |
| 1500 µs | 667 | 200 | 135 s | Conservative |
| 2000 µs | 500 | 150 | 180 s | Slow, high torque margin |

Add ~10-15 µs/step of real overhead (two `digitalWrite` calls plus the
`Serial.available()` check), so actual RPM runs a few percent under the table.

**Stalling is the thing to avoid.** A loaded NEMA 17 on a peristaltic head will not
track much above ~300-400 RPM. Past that the rotor stops following the field, the
pump moves no fluid, and the driver keeps delivering full chopper current into a
motor doing no work — the hottest possible operating point. If the motor buzzes or
whines without turning, **raise** STEP_DELAY.

**Recommendation**: Start at 1000 µs. Raise to 1500-2000 µs if the motor stalls or
skips; only lower it once you have confirmed the pump tracks reliably at 300 RPM.

## Pump Sequence Duration

### Current Configuration

```cpp
// Inlet motor (Motor 2, Y-axis)
rotateSteps(2, (long)STEPS_PER_REV * 450L, true);

// Outlet motor (Motor 1, X-axis)  - longer to ensure drying
rotateSteps(1, (long)STEPS_PER_REV * 520L, true);
```

### Duration Calculation

**The multiplier is revolutions, not steps.** `STEPS_PER_REV * 450` is 90,000 steps
= 450 full revolutions.

```
duration = revolutions × STEPS_PER_REV × STEP_DELAY
```

With STEP_DELAY = 1000 µs:

| Phase | Revolutions | Steps | Duration |
|-------|-------------|-------|----------|
| Inlet (Motor 2) | 450 | 90,000 | ~90 s |
| Pause | — | — | 5 s |
| Outlet (Motor 1) | 520 | 104,000 | ~104 s |
| **Total cycle** | | | **~3.3 min** |

That sustained energized time is the dominant thermal load — see
[Temperature Management](#temperature-management-strategy).

### Adjusting Pump Duration

All values below are **revolutions**. At STEP_DELAY 1000 µs, each revolution is 0.2 s.

**Increase flow rate** (longer pump time):
```cpp
// Was: 450 and 520 revolutions
rotateSteps(2, (long)STEPS_PER_REV * 550L, true);   // Inlet  +100 rev (+20 s)
rotateSteps(1, (long)STEPS_PER_REV * 650L, true);   // Outlet +130 rev (+26 s)
```

**Decrease flow rate** (shorter pump time):
```cpp
// Was: 450 and 520 revolutions
rotateSteps(2, (long)STEPS_PER_REV * 350L, true);   // Inlet  -100 rev (-20 s)
rotateSteps(1, (long)STEPS_PER_REV * 400L, true);   // Outlet -120 rev (-24 s)
```

**Keep chamber drying ratio** (outlet ~15% longer):
```cpp
rotateSteps(2, (long)STEPS_PER_REV * X, true);      // Inlet
rotateSteps(1, (long)STEPS_PER_REV * (X * 1.15), true);  // Outlet 15% longer
```

## Pause Duration

Adjusts time between inlet and outlet phases.

**Location**: `src/main.cpp` line 26

```cpp
#define PUMP_PAUSE 5000  // Pause between pump phases in milliseconds (driver cooling)
```

**Values**:
- 1000 ms (1 sec): Quick cycle, minimal cooling
- 2000 ms (2 sec): Short pause
- 5000 ms (5 sec): Current setting, allows some driver cooling
- 10000 ms (10 sec): Extended pause for heatsink cooling

Both motors are de-energized during the pause (`disableMotor()` is called at the end
of every `rotateSteps()`), so this is genuine cooling time, not idle holding current.

**Trade-off**: Longer pause = cooler drivers but slower overall cycle time

## Motor Configuration

### Steps Per Revolution

**Location**: `src/main.cpp` line 25

```cpp
#define STEPS_PER_REV 200  // Standard NEMA 17
```

**Common stepper motors**:
- 200 steps/rev: Standard NEMA 17 (1.8°)
- 400 steps/rev: Half-step microstep (0.9°)

If using different motor, update this value.

## Temperature Management Strategy

### What actually drives driver temperature

STEP_DELAY is **not** the main lever, despite being the intuitive one. These drivers are
chopping current regulators: they drive each coil to whatever current Vref is set to,
largely independent of step rate. Slowing the motor down does not meaningfully reduce
instantaneous dissipation — and because it stretches the run, it *increases* total heat
per cycle.

In rough order of impact:

1. **Vref / current-limit pot** (hardware). Set it at or below the motor's rated phase
   current. This is the single biggest factor.

   **Current setting: Vref = 0.50 V on both drivers.** Validated over a full `pump`
   cycle with driver temperature below 50 °C.

   **The formula is driver-specific — never carry a Vref value across a driver swap.**

   | Driver | Formula (Rs = 0.1 Ω) | Vref for 1.0 A |
   |--------|---------------------|----------------|
   | A4988 | `I = Vref / (8 × Rs)` = `Vref × 1.25` | 0.80 V |
   | DRV8825 | `I = Vref / (5 × Rs)` = `Vref × 2` | 0.50 V |
   | TMC2209 | Vendor-specific (Rs typically 0.11 Ω) | See module docs |

   Measure between the trimpot wiper (the screw) and GND, **USB powered on**, motor
   supply off, motors unplugged. Vref is a divider output from the 5 V logic rail — it
   reads 0.00 V on an unpowered board, which is indistinguishable from a dead pot.
   Resistance checks are the opposite: power must be fully off.

### Why the drivers were overheating

The original fault. Recorded because none of it was visible from the firmware.

The unit ran **DRV8825 drivers at Vref ≈ 3.5 V**. On a DRV8825 with 0.1 Ω sense
resistors that implies a **7.0 A** limit against a 1.5 A bare / 2.2 A cooled rating —
so far above what the part can deliver that the chopper never tripped and current
limiting was **effectively disabled**. Repeated thermal shutdowns followed.

Two things made this hard to see:

- **The DRV8825 asserts no fault to the Arduino.** Its `FAULT` pin exists but the CNC
  Shield V3 does not route it. The firmware kept pulsing STEP straight through every
  thermal shutdown and printed `Motor sequence complete` regardless.
- **The step counts were misread as steps rather than revolutions**, so the documented
  cycle time was understated by roughly 200× — 70 ms where the real figure was 90 s.

Consequently, **any flow-rate measurement taken before this was corrected is invalid.**
Delivered volume varied per run with ambient temperature and shutdown timing.

**Resolution**: recalibrated Vref and replaced both DRV8825s with TMC2209s at 0.50 V.
The TMC2209's much lower Rds(on) dissipates considerably less at equal coil current.
Post-fix: below 50 °C after a full cycle, against a ~120 °C warning threshold and
~150 °C shutdown.

One casualty along the way: a DRV8825 trimpot was stripped against its end stop. Use
light torque, a correctly-sized driver, and confirm rotation direction with an
eighth-turn before committing to a direction.
2. **Time energized.** One full cycle is ~3.3 minutes of continuous stepping. If you
   run cycles back to back, the drivers never get a chance to shed heat.
3. **Stalling.** A stalled motor draws full current and does zero work. See
   [STEP_DELAY Parameter](#step_delay-parameter).
4. **Airflow / heatsinking.** Stock stick-on heatsinks need moving air to do much at
   this duty cycle.

> ⚠️ **Un-measured section.** This firmware has no temperature sensor, so the repo
> contains no recorded thermal data. A previous version of this file listed specific
> driver and heatsink temperatures per STEP_DELAY; those figures were not backed by any
> measurement in this project and have been removed. If you need thermal numbers, put a
> thermocouple or IR thermometer on the driver heatsink and record your own.

**Thresholds for the TMC2209 in use**: overtemperature prewarning ~120 °C, shutdown
~150 °C (junction). As a practical field test, a driver you can rest a finger on
indefinitely is below ~50 °C; one you must pull away from immediately is above ~70 °C
and worth investigating.

Judge motors by a different standard — stepper motors normally run at 60-80 °C and are
rated for it. A motor too hot to touch is usually fine; a driver too hot to touch is
not.

## Fine-Tuning for Your Pump

### Step 1: Baseline Test
```cpp
// Conservative starting point — verify the motor tracks without stalling
#define STEP_DELAY 1500                              // 200 RPM
rotateSteps(2, (long)STEPS_PER_REV * 400L, true);    // 400 revolutions
rotateSteps(1, (long)STEPS_PER_REV * 450L, true);    // 450 revolutions
```

### Step 2: Confirm No Stalling
Watch and listen through a full phase. Smooth continuous rotation is good; buzzing,
whining, or intermittent lurching means the motor is skipping steps — raise STEP_DELAY
by 500 µs and retest before tuning anything else.

### Step 3: Measure Flow Rate
Run the pump sequence, measure fluid volume delivered per cycle, and scale the
revolution counts to hit your target volume.

### Step 4: Optimize Speed
Only after Step 2 passes. Lower STEP_DELAY in 250 µs increments, rechecking for stall
at each step. Back off one increment from wherever stalling first appears.

### Step 5: Optimize Duration
Adjust the revolution counts to achieve target flow rate while maintaining thermal limits.

### Step 6: Final Tuning
Increase `PUMP_PAUSE` if drivers get hot during continuous operation, and re-check the
Vref current setting before assuming a speed change is the answer.

## Advanced Configuration

### Microstepping (Not Yet Implemented)

For smoother motion and lower current:
- Requires MS1/MS2 pin control (pins A0, A1)
- Enables 1/2, 1/4, 1/8, 1/16 stepping
- Would require firmware modification

### Variable Speed

For adaptive flow rate based on load:
- Requires sensors (pressure, flow)
- Would need dynamic STEP_DELAY adjustment

### Automated Thermal Control

For continuous operation:
- Monitor driver temperature
- Dynamically adjust STEP_DELAY
- Requires temperature sensor on heatsink

---

**Tuning Workflow**:
1. Edit src/main.cpp parameters
2. Save file
3. Run: `platformio run -e uno --target upload`
4. Test with `pump` command
5. Monitor thermal and performance
6. Repeat until optimal

**Need help?** Check TROUBLESHOOTING.md for common issues.
