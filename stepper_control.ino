/*
 * A4988 Stepper Motor Driver Control for Peristaltic Pump
 * Arduino Uno R3 with HiLetgo A4988 V3 Shield
 * 
 * This code enables/disables and controls a stepper motor
 * using Port A (analog pins) on the Arduino Uno
 */

// Define pins on Port A (using analog pins as digital I/O)
#define STEP_PIN   A0    // Step pulse pin
#define DIR_PIN    A1    // Direction pin
#define ENABLE_PIN A2    // Enable/Disable pin

// Motor speed parameters
#define STEP_DELAY 1000  // Microseconds between steps (adjust for speed)
#define STEPS_PER_REV 200 // Typical for NEMA 17 stepper (adjust if needed)

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Set pin modes
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  
  // Initialize pins to safe state
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(DIR_PIN, LOW);
  disableStepper(); // Start with motor disabled
  
  Serial.println("Stepper Motor Control Initialized");
  Serial.println("Commands: 'start' to run, 'stop' to disable, 'fwd'/'rev' for direction");
}

void loop() {
  // Check for serial commands
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.toLowerCase();
    command.trim();
    
    if (command == "start") {
      startStepper();
    } 
    else if (command == "stop") {
      stopStepper();
    } 
    else if (command == "fwd") {
      setDirection(true);  // Forward
      Serial.println("Direction: Forward");
    } 
    else if (command == "rev") {
      setDirection(false); // Reverse
      Serial.println("Direction: Reverse");
    }
    else {
      Serial.println("Unknown command. Use: start, stop, fwd, rev");
    }
  }
}

/**
 * Enable the stepper motor
 */
void enableStepper() {
  digitalWrite(ENABLE_PIN, LOW);  // A4988 enable is active LOW
  Serial.println("Motor ENABLED");
}

/**
 * Disable the stepper motor (stop current draw)
 */
void disableStepper() {
  digitalWrite(ENABLE_PIN, HIGH);  // A4988 enable is active LOW
  Serial.println("Motor DISABLED");
}

/**
 * Start continuous rotation of the stepper
 */
void startStepper() {
  enableStepper();
  
  // Run for a specific number of steps (5 revolutions as example)
  long totalSteps = STEPS_PER_REV * 5;
  
  for (long i = 0; i < totalSteps; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(STEP_DELAY / 2);
    
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(STEP_DELAY / 2);
    
    // Check for serial input to stop
    if (Serial.available()) {
      String input = Serial.readStringUntil('\n');
      if (input.toLowerCase() == "stop") {
        stopStepper();
        return;
      }
    }
  }
  
  disableStepper();
  Serial.println("Motor sequence complete");
}

/**
 * Stop the stepper motor immediately
 */
void stopStepper() {
  disableStepper();
  Serial.println("Motor STOPPED");
}

/**
 * Set motor direction
 * @param forward - true for forward, false for reverse
 */
void setDirection(boolean forward) {
  if (forward) {
    digitalWrite(DIR_PIN, HIGH);
  } else {
    digitalWrite(DIR_PIN, LOW);
  }
}

/**
 * Rotate by a specific number of steps
 * @param steps - number of steps to rotate
 * @param forward - true for forward, false for reverse
 */
void rotateSteps(long steps, boolean forward) {
  setDirection(forward);
  enableStepper();
  
  for (long i = 0; i < steps; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(STEP_DELAY / 2);
    
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(STEP_DELAY / 2);
  }
  
  disableStepper();
}
