/*
 * Stepper Motor Driver Control for Peristaltic Pump
 * Arduino Uno R3 with CNC Shield V3
 *
 * Drivers:      2x TMC2209 (generic module), Vref 0.50 V
 * Motor supply: 24 V  -- TMC2209 max is ~29 V. DO NOT RAISE.
 *                        (A4988 tolerates 35 V and DRV8825 45 V; this does not.)
 *
 * Driver history: docs originally described A4988, but the hardware in use was
 * DRV8825 running at Vref ~3.5 V -- a ~7 A limit on a 1.5 A part, which disabled
 * current limiting and caused repeated thermal shutdowns. Replaced with TMC2209.
 * See CONFIGURATION.md.
 *
 * STEP/DIR/ENABLE below are digital pins D2/D3/D5/D6/D8 -- not the analog port.
 */

#include <Arduino.h>

// CNC Shield V3 Pin Configuration for A4988 Stepper Driver
// Motor 1 - X-axis (pump IN)
#define STEP_PIN_M1  2    // X Step pin (D2)
#define DIR_PIN_M1   5    // X Direction pin (D5)

// Motor 2 - Y-axis (pump OUT)
#define STEP_PIN_M2  3    // Y Step pin (D3)
#define DIR_PIN_M2   6    // Y Direction pin (D6)

// Shared Enable pin (D8) - applies to all drivers
#define ENABLE_PIN   8    // Enable pin (D8)

// Motor speed parameters
//
// STEP_DELAY is the FULL step period in microseconds. rotateSteps() splits it
// into two halves (STEP_DELAY/2 high, STEP_DELAY/2 low), so one step costs
// STEP_DELAY total -- not 2x STEP_DELAY.
//
//   RPM = (1000000 / STEP_DELAY) / STEPS_PER_REV * 60
//
//   STEP_DELAY | RPM  | 450 rev takes
//   -----------|------|--------------
//      500 us  | 600  |  45 s   (likely stalls under pump load)
//     1000 us  | 300  |  90 s   <-- current setting
//     1500 us  | 200  | 135 s
//     2000 us  | 150  | 180 s
//
// A loaded NEMA 17 on a peristaltic head will not track much above ~300-400 RPM.
// A stalled motor still draws full chopper current while doing no work, which is
// the hottest possible operating point -- if the motor buzzes without turning,
// raise STEP_DELAY rather than lowering it.
//
// NOTE: driver temperature is set mainly by the A4988 Vref current pot and by
// total time energized, NOT by step rate. See CONFIGURATION.md.
#define STEP_DELAY 1000  // Full step period in microseconds (~300 RPM)
#define STEPS_PER_REV 200 // Standard stepper motor (NEMA 17)
#define PUMP_PAUSE 5000  // Pause between pump phases in milliseconds (driver cooling)

// Function prototypes
void enableMotor(int motor);    // motor: 1 or 2
void disableMotor(int motor);   // motor: 1 or 2
void setDirection(int motor, boolean forward);
void rotateSteps(int motor, long steps, boolean forward);
void testMotor();
void pumpSequence();  // Run pump in -> pause -> pump out

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  delay(1000); // Wait for serial to stabilize
  
  // Set pin modes for Motor 1 (X-axis)
  pinMode(STEP_PIN_M1, OUTPUT);
  pinMode(DIR_PIN_M1, OUTPUT);
  
  // Set pin modes for Motor 2 (Y-axis)
  pinMode(STEP_PIN_M2, OUTPUT);
  pinMode(DIR_PIN_M2, OUTPUT);
  
  // Set pin modes for shared Enable
  pinMode(ENABLE_PIN, OUTPUT);
  
  // Initialize pins to safe state
  digitalWrite(STEP_PIN_M1, LOW);
  digitalWrite(DIR_PIN_M1, LOW);
  digitalWrite(STEP_PIN_M2, LOW);
  digitalWrite(DIR_PIN_M2, LOW);
  disableMotor(1);
  disableMotor(2);
  
  Serial.println("\n========================================");
  Serial.println("Dual Motor Pump Control - CNC Shield V3");
  Serial.println("========================================");
  Serial.println("Commands:");
  Serial.println("  pump   - Run pump sequence (IN -> pause -> OUT)");
  Serial.println("  start  - Run motor 1 (X) continuously");
  Serial.println("  start2 - Run motor 2 (Y) continuously");
  Serial.println("  stop   - Stop all motors immediately");
  Serial.println("  fwd1   - Set motor 1 forward direction");
  Serial.println("  rev1   - Set motor 1 reverse direction");
  Serial.println("  fwd2   - Set motor 2 forward direction");
  Serial.println("  rev2   - Set motor 2 reverse direction");
  Serial.println("  test   - Test enable/disable");
  Serial.println("========================================\n");
  
  Serial.println("Motor 1 (X): Step=D2, Dir=D5");
  Serial.println("Motor 2 (Y): Step=D3, Dir=D6");
  Serial.println("Shared Enable: D8 (LOW=ON, HIGH=OFF)");
  Serial.println("Motor power: 24V DC required (TMC2209 max ~29V!)");
  Serial.println("========================================\n");
}

void loop() {
  // Check for serial commands
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    
    Serial.print(">> Command: ");
    Serial.println(command);
    
    if (command == "pump") {
      Serial.println("Starting pump sequence...");
      pumpSequence();
    }
    else if (command == "start") {
      Serial.println("Starting motor 1 (X)...");
      rotateSteps(1, STEPS_PER_REV * 100, true);
    }
    else if (command == "start2") {
      Serial.println("Starting motor 2 (Y)...");
      rotateSteps(2, STEPS_PER_REV * 100, true);
    }
    else if (command == "stop") {
      Serial.println("Stopping all motors...");
      disableMotor(1);
      disableMotor(2);
    }
    else if (command == "fwd1") {
      setDirection(1, true);
      Serial.println("Motor 1: FORWARD");
    }
    else if (command == "rev1") {
      setDirection(1, false);
      Serial.println("Motor 1: REVERSE");
    }
    else if (command == "fwd2") {
      setDirection(2, true);
      Serial.println("Motor 2: FORWARD");
    }
    else if (command == "rev2") {
      setDirection(2, false);
      Serial.println("Motor 2: REVERSE");
    }
    else if (command == "test") {
      testMotor();
    }
    else if (command == "") {
      // Empty line, ignore
    }
    else {
      Serial.println("Unknown command. Type: pump, start, start2, stop, fwd1, rev1, fwd2, rev2, test");
    }
    Serial.println();
  }
}

/**
 * Enable the stepper motor
 * @param motor - 1 for Motor 1 (X), 2 for Motor 2 (Y)
 */
void enableMotor(int motor) {
  digitalWrite(ENABLE_PIN, LOW);  // A4988 enable is active LOW
  Serial.print("Motor ");
  Serial.print(motor);
  Serial.println(" ENABLED");
}

/**
 * Disable the stepper motor (stop current draw)
 * @param motor - 1 for Motor 1 (X), 2 for Motor 2 (Y)
 */
void disableMotor(int motor) {
  digitalWrite(ENABLE_PIN, HIGH);  // A4988 enable is active LOW
  Serial.print("Motor ");
  Serial.print(motor);
  Serial.println(" DISABLED");
}

/**
 * Set motor direction
 * @param motor - 1 for Motor 1 (X), 2 for Motor 2 (Y)
 * @param forward - true for forward, false for reverse
 */
void setDirection(int motor, boolean forward) {
  int dirPin = (motor == 1) ? DIR_PIN_M1 : DIR_PIN_M2;
  
  if (forward) {
    digitalWrite(dirPin, HIGH);
  } else {
    digitalWrite(dirPin, LOW);
  }
}

/**
 * Rotate by a specific number of steps
 * @param motor - 1 for Motor 1 (X), 2 for Motor 2 (Y)
 * @param steps - number of steps to rotate
 * @param forward - true for forward, false for reverse
 */
void rotateSteps(int motor, long steps, boolean forward) {
  int stepPin = (motor == 1) ? STEP_PIN_M1 : STEP_PIN_M2;
  
  setDirection(motor, forward);
  enableMotor(motor);
  
  for (long i = 0; i < steps; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(STEP_DELAY / 2);
    
    digitalWrite(stepPin, LOW);
    delayMicroseconds(STEP_DELAY / 2);
    
    // Check for serial input to stop
    if (Serial.available()) {
      String input = Serial.readStringUntil('\n');
      input.trim();
      input.toLowerCase();
      if (input == "stop") {
        disableMotor(motor);
        Serial.println("Motor sequence stopped");
        return;
      }
    }
  }
  
  disableMotor(motor);
  Serial.println("Motor sequence complete");
}

/**
 * Pump sequence: Inlet (Motor 2) -> Pause -> Outlet (Motor 1 - slightly longer to ensure dry)
 *
 * The multiplier is REVOLUTIONS, not steps:
 *   Motor 2 (Inlet):  450 rev = 90,000 steps  = ~90 s at STEP_DELAY 1000
 *   Motor 1 (Outlet): 520 rev = 104,000 steps = ~104 s at STEP_DELAY 1000
 *                     (~15% longer than inlet for better chamber drying)
 *
 * One full cycle is therefore ~3.3 minutes of near-continuous stepping. That
 * sustained energized time -- not the step rate -- is what heats the drivers.
 */
void pumpSequence() {
  // Pump IN: Motor 2 (inlet) forward
  Serial.println("\n[PUMP SEQUENCE] Phase 1: INLET (Motor 2) - Pumping water IN...");
  rotateSteps(2, (long)STEPS_PER_REV * 450L, true);  // 450 revolutions
  
  // Pause between pump cycles
  Serial.print("\n[PUMP SEQUENCE] Pausing for ");
  Serial.print(PUMP_PAUSE / 1000);
  Serial.println(" seconds...");
  delay(PUMP_PAUSE);
  
  // Pump OUT: Motor 1 (outlet) forward - slightly longer duration to ensure chamber is dry
  Serial.println("\n[PUMP SEQUENCE] Phase 2: OUTLET (Motor 1) - Pumping water OUT...");
  rotateSteps(1, (long)STEPS_PER_REV * 520L, true);  // 520 revolutions
  
  Serial.println("\n[PUMP SEQUENCE] Complete! Chamber should be dry.\n");
}

/**
 * Test motor enable/disable without actually running
 */
void testMotor() {
  Serial.println("\n--- MOTOR TEST ---");
  Serial.println("Testing Enable/Disable...\n");
  
  Serial.println("Enabling both motors for 2 seconds...");
  enableMotor(1);
  enableMotor(2);
  delay(2000);
  
  Serial.println("Disabling both motors...");
  disableMotor(1);
  disableMotor(2);
  delay(1000);
  
  Serial.println("\nTest complete!");
  Serial.println("Did you hear/feel both motors electromagnet engage?");
  Serial.println("If YES: Wiring is correct, motor power may be missing");
  Serial.println("If NO: Check wiring to pins 2, 5, 8 (Motor 1) and 3, 6, 8 (Motor 2)\n");
}
