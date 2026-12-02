#include <Arduino.h>

// Define the pins for the X-axis
const int X_STEP_PIN = 2;
const int X_DIR_PIN = 5;

// Define the pin for enabling the stepper drivers
const int ENABLE_PIN = 8;

// Steps per revolution for the stepper motor
const int STEPS_PER_REV = 200;

void setup() {
  // Set the pin modes
  pinMode(X_STEP_PIN, OUTPUT);
  pinMode(X_DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);

  // Enable the stepper driver
  digitalWrite(ENABLE_PIN, LOW);
}

void loop() {
  // Move the motor 1 revolution in one direction
  digitalWrite(X_DIR_PIN, HIGH);
  for (int i = 0; i < STEPS_PER_REV; i++) {
    digitalWrite(X_STEP_PIN, HIGH);
    delayMicroseconds(500);
    digitalWrite(X_STEP_PIN, LOW);
    delayMicroseconds(500);
  }

  delay(1000);

  // Move the motor 1 revolution in the other direction
  digitalWrite(X_DIR_PIN, LOW);
  for (int i = 0; i < STEPS_PER_REV; i++) {
    digitalWrite(X_STEP_PIN, HIGH);
    delayMicroseconds(500);
    digitalWrite(X_STEP_PIN, LOW);
    delayMicroseconds(500);
  }

  delay(1000);
}
