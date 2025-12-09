#include <Arduino.h>

// Define joystick pins
#define JOYSTICK_X 35  // Analog pin for X-axis
#define JOYSTICK_Y 34  // Analog pin for Y-axis
#define JOYSTICK_SW 25 // Digital pin for button

// Deadzone (same as receiver)
#define DEADZONE 150

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Configure joystick pins
  pinMode(JOYSTICK_X, INPUT);
  pinMode(JOYSTICK_Y, INPUT);
  pinMode(JOYSTICK_SW, INPUT_PULLUP);

  Serial.println("\n========================================");
  Serial.println("🎮 FULL VALUE DISPLAY - ALL STAGES");
  Serial.println("========================================");
  Serial.println("Shows: RAW → MAPPED → DEADZONE → MOTOR");
  Serial.println("========================================\n");
}

void loop() {
  // ===== STAGE 1: RAW ADC VALUES =====
  int rawX = analogRead(JOYSTICK_X);  // 0-4095
  int rawY = analogRead(JOYSTICK_Y);  // 0-4095
  bool btn = digitalRead(JOYSTICK_SW) == LOW;

  // ===== STAGE 2: MAPPED VALUES (like Transmitter) =====
  int16_t mappedX = map(rawX, 0, 4095, 1000, -1000);
  int16_t mappedY = map(rawY, 0, 4095, 1000, -1000);

  // ===== STAGE 3: AFTER DEADZONE (like Receiver) =====
  int16_t dzX = mappedX;
  int16_t dzY = mappedY;
  if (abs(dzX) < DEADZONE) dzX = 0;
  if (abs(dzY) < DEADZONE) dzY = 0;

  // ===== STAGE 4: MOTOR CALCULATION (like Receiver) =====
  int16_t motorA = dzY + dzX;  // Right motor
  int16_t motorB = dzY - dzX;  // Left motor
  motorA = constrain(motorA, -1000, 1000);
  motorB = constrain(motorB, -1000, 1000);
  int16_t pwmA = map(motorA, -1000, 1000, -255, 255);
  int16_t pwmB = map(motorB, -1000, 1000, -255, 255);

  // ===== DISPLAY ALL VALUES =====
  Serial.println("========================================");
  
  // Raw ADC
  Serial.printf("📊 RAW ADC:     X: %4d | Y: %4d", rawX, rawY);
  if (btn) Serial.print(" | BTN");
  Serial.println();
  
  // Mapped
  Serial.printf("📐 MAPPED:      X: %4d | Y: %4d\n", mappedX, mappedY);
  
  // After deadzone
  Serial.printf("🎯 DEADZONE:    X: %4d | Y: %4d", dzX, dzY);
  if (dzX == 0 && dzY == 0) Serial.print("  ← STOP ZONE");
  Serial.println();
  
  // Motor values
  Serial.printf("🚗 MOTOR PWM:   A: %4d | B: %4d\n", pwmA, pwmB);
  
  // Direction
  Serial.print("📍 DIRECTION:   ");
  if (dzX == 0 && dzY == 0) {
    Serial.println("⏹️  STOPPED");
  } else if (dzY > 0 && dzX == 0) {
    Serial.println("⬆️  FORWARD");
  } else if (dzY < 0 && dzX == 0) {
    Serial.println("⬇️  BACKWARD");
  } else if (dzX > 0 && dzY == 0) {
    Serial.println("➡️  RIGHT TURN");
  } else if (dzX < 0 && dzY == 0) {
    Serial.println("⬅️  LEFT TURN");
  } else if (dzY > 0 && dzX > 0) {
    Serial.println("↗️  FORWARD-RIGHT");
  } else if (dzY > 0 && dzX < 0) {
    Serial.println("↖️  FORWARD-LEFT");
  } else if (dzY < 0 && dzX > 0) {
    Serial.println("↘️  BACKWARD-RIGHT");
  } else if (dzY < 0 && dzX < 0) {
    Serial.println("↙️  BACKWARD-LEFT");
  }
  
  // Motor action
  Serial.print("⚙️  MOTORS:     ");
  Serial.printf("Right=%s(%d) Left=%s(%d)\n",
    pwmA > 0 ? "FWD" : (pwmA < 0 ? "REV" : "STOP"), abs(pwmA),
    pwmB > 0 ? "FWD" : (pwmB < 0 ? "REV" : "STOP"), abs(pwmB));
  
  Serial.println("========================================\n");
  delay(300);
}

