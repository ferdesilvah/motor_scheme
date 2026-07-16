# Configuration Guide

Detailed parameter tuning for the dual motor pump system.

## Motor Speed Control

### STEP_DELAY Parameter

Controls the microsecond delay between stepper pulses. Lower values = faster speed.

**Location**: `src/main.cpp` line 13

```cpp
#define STEP_DELAY 150   // Microseconds between steps
```

**Impact on Speed**:
- 100 µs: Very fast (6× original) - HIGH thermal load
- 150 µs: Fast (4× original) - Current setting
- 200 µs: Moderate (3× original) - Lower thermal
- 300 µs: Slow (2× original) - Coolest operation
- 500 µs: Very slow (1.2× original) - Minimum speed
- 1000 µs: Extremely slow (original) - Baseline reference

**Thermal vs Speed Trade-off**:
- Lower STEP_DELAY = Faster speed but hotter drivers
- Higher STEP_DELAY = Slower speed but cooler operation

**Recommendation**: Start at 150-200 µs, increase if thermal issues occur.

## Pump Sequence Duration

### Current Configuration

```cpp
// Inlet motor (Motor 2, Y-axis)
rotateSteps(2, (long)STEPS_PER_REV * 450L, true);

// Outlet motor (Motor 1, X-axis)  - longer to ensure drying
rotateSteps(1, (long)STEPS_PER_REV * 520L, true);
```

### Duration Calculation

Time for one cycle = (STEP_DELAY × 2) × step_count

Example with STEP_DELAY = 150 µs:
- Inlet: (150 × 2) × 450 = 135,000 µs = 0.135 seconds per 1 step

Actually per revolution:
- 200 steps/rev × 150 µs = 30 ms per revolution
- Inlet 450 steps = 2.25 revolutions ≈ 67.5 ms
- Outlet 520 steps = 2.6 revolutions ≈ 78 ms

### Adjusting Pump Duration

**Increase flow rate** (longer pump time):
```cpp
// Was: 450 and 520
rotateSteps(2, (long)STEPS_PER_REV * 550L, true);   // Inlet +100
rotateSteps(1, (long)STEPS_PER_REV * 650L, true);   // Outlet +130
```

**Decrease flow rate** (shorter pump time):
```cpp
// Was: 450 and 520
rotateSteps(2, (long)STEPS_PER_REV * 350L, true);   // Inlet -100
rotateSteps(1, (long)STEPS_PER_REV * 400L, true);   // Outlet -120
```

**Keep chamber drying ratio** (outlet ~15% longer):
```cpp
rotateSteps(2, (long)STEPS_PER_REV * X, true);      // Inlet
rotateSteps(1, (long)STEPS_PER_REV * (X * 1.15), true);  // Outlet 15% longer
```

## Pause Duration

Adjusts time between inlet and outlet phases.

**Location**: `src/main.cpp` line 12

```cpp
#define PUMP_PAUSE 2000  // Milliseconds between phases
```

**Values**:
- 1000 ms (1 sec): Quick cycle, minimal cooling
- 2000 ms (2 sec): Current setting, good balance
- 5000 ms (5 sec): Long pause for cooling
- 10000 ms (10 sec): Extended pause for heatsink cooling

**Trade-off**: Longer pause = cooler drivers but slower overall cycle time

## Motor Configuration

### Steps Per Revolution

**Location**: `src/main.cpp` line 14

```cpp
#define STEPS_PER_REV 200  // Standard NEMA 17
```

**Common stepper motors**:
- 200 steps/rev: Standard NEMA 17 (1.8°)
- 400 steps/rev: Half-step microstep (0.9°)

If using different motor, update this value.

## Temperature Management Strategy

### Thermal Zones

**Cool Operation** (recommended):
- STEP_DELAY: 250-300 µs
- Inlet steps: 350-400
- Outlet steps: 400-450
- Pause: 2-5 seconds

**Moderate Operation** (current):
- STEP_DELAY: 150 µs
- Inlet steps: 450
- Outlet steps: 520
- Pause: 2 seconds

**Performance Mode** (thermal risk):
- STEP_DELAY: 100 µs
- Inlet steps: 500+
- Outlet steps: 600+
- Pause: 1 second
- ⚠️ Requires active cooling (fan)

### Thermal Profile Example

Testing at 25°C ambient:

| STEP_DELAY | Flow Rate | Driver Temp | Heatsink Temp | Status |
|-----------|-----------|------------|---------------|---------|
| 500 µs | Slowest | 45°C | 35°C | ✓ Cool |
| 300 µs | Slow | 55°C | 45°C | ✓ Safe |
| 150 µs | Current | 68°C | 58°C | ⚠️ Monitor |
| 100 µs | Fast | 78°C | 68°C | ⚠️ Risky |

**Safe threshold**: Heatsink <60°C continuous

## Fine-Tuning for Your Pump

### Step 1: Baseline Test
```cpp
// Use these safe values to start
#define STEP_DELAY 250
rotateSteps(2, (long)STEPS_PER_REV * 400L, true);
rotateSteps(1, (long)STEPS_PER_REV * 450L, true);
```

### Step 2: Measure Flow Rate
Run pump sequence, measure fluid volume delivered per cycle. Calculate desired revolutions.

### Step 3: Optimize Speed
If too slow, decrease STEP_DELAY by 50 µs increments. Monitor thermal.

### Step 4: Optimize Duration
Adjust step counts to achieve target flow rate while maintaining thermal limits.

### Step 5: Final Tuning
Increase pause if drivers get hot during continuous operation.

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
