#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>

// Servo Pin Definitions
#define SERVO1_PIN 18  // Servo 1
#define SERVO2_PIN 19  // Servo 2

// BTS7960 Motor Driver Pin Definitions
// Motor A (Right Motor)
#define RPWM_A 27  // Motor A Reverse PWM
#define LPWM_A 26  // Motor A Forward PWM

// Motor B (Left Motor)
#define RPWM_B 33  // Motor B Reverse PWM
#define LPWM_B 25  // Motor B Forward PWM

// Note: R_EN and L_EN pins are connected to VCC (always enabled)

// PWM Configuration for ESP32
#define PWM_FREQ 1000      // 1 KHz PWM frequency
#define PWM_RESOLUTION 8   // 8-bit resolution (0-255)

// PWM Channels (ESP32 has 16 channels)
#define PWM_CHANNEL_LPWM_A 0
#define PWM_CHANNEL_RPWM_A 1
#define PWM_CHANNEL_LPWM_B 2
#define PWM_CHANNEL_RPWM_B 3


typedef struct struct_message {
  int16_t x;
  int16_t y;
  uint8_t servo1;
  uint8_t servo2;
} struct_message;

struct_message incomingData;

// Servo objects
Servo servo1;
Servo servo2;

// Forward declarations
void driveMotors(int16_t x, int16_t y);
void setMotorBTS7960(int lpwmChannel, int rpwmChannel, int speed);

void onReceive(const uint8_t * mac, const uint8_t *incomingDataRaw, int len) {
  memcpy(&incomingData, incomingDataRaw, sizeof(incomingData));
  
  Serial.println("========================================");
  Serial.println("📥 RECEIVED DATA FROM TRANSMITTER");
  Serial.printf("   Joystick X: %d | Y: %d | Servo1: %d° | Servo2: %d°\n", 
                incomingData.x, incomingData.y, incomingData.servo1, incomingData.servo2);
  Serial.printf("   Data size: %d bytes\n", len);
  
  // Control servos
  servo1.write(incomingData.servo1);
  servo2.write(incomingData.servo2);
  
  driveMotors(incomingData.x, incomingData.y);
}

void driveMotors(int16_t x, int16_t y) {
  // Deadzone to prevent motor jitter around zero
  int deadzone = 150;
  
  Serial.printf("📐 MAPPED:      X: %4d | Y: %4d\n", x, y);
  
  // Apply deadzone
  int16_t dzX = x;
  int16_t dzY = y;
  if (abs(dzX) < deadzone) dzX = 0;
  if (abs(dzY) < deadzone) dzY = 0;
  
  Serial.printf("🎯 DEADZONE:    X: %4d | Y: %4d", dzX, dzY);
  if (dzX == 0 && dzY == 0) Serial.print("  ← STOP ZONE");
  Serial.println();

  // Calculate motor speeds
  int16_t motorA = dzY + dzX;  
  int16_t motorB = dzY - dzX;

  // Constrain to PWM limits
  motorA = constrain(motorA, -1000, 1000);
  motorB = constrain(motorB, -1000, 1000);

  // Map from -1000..1000 to -255..255
  int16_t pwmA = map(motorA, -1000, 1000, -255, 255);
  int16_t pwmB = map(motorB, -1000, 1000, -255, 255);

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

  setMotorBTS7960(PWM_CHANNEL_LPWM_A, PWM_CHANNEL_RPWM_A, pwmA);
  setMotorBTS7960(PWM_CHANNEL_LPWM_B, PWM_CHANNEL_RPWM_B, pwmB);
}

void setMotorBTS7960(int lpwmChannel, int rpwmChannel, int speed) {
  // Constrain speed to valid PWM range
  speed = constrain(speed, -255, 255);
  
  if (speed > 0) {  // Forward move
    ledcWrite(lpwmChannel, speed);   // Forward PWM active
    ledcWrite(rpwmChannel, 0);       // Reverse PWM off
  } else if (speed < 0) {  // Backward move
    ledcWrite(lpwmChannel, 0);       // Forward PWM off
    ledcWrite(rpwmChannel, abs(speed));  // Reverse PWM active
  } else {
    // Stop motor - both PWM signals off
    ledcWrite(lpwmChannel, 0);
    ledcWrite(rpwmChannel, 0);
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    while(1);
  }

  esp_now_register_recv_cb(onReceive);

  // Configure PWM channels for BTS7960 motor driver
  // Motor A - Forward
  ledcSetup(PWM_CHANNEL_LPWM_A, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(LPWM_A, PWM_CHANNEL_LPWM_A);
  
  // Motor A - Reverse
  ledcSetup(PWM_CHANNEL_RPWM_A, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(RPWM_A, PWM_CHANNEL_RPWM_A);
  
  // Motor B - Forward
  ledcSetup(PWM_CHANNEL_LPWM_B, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(LPWM_B, PWM_CHANNEL_LPWM_B);
  
  // Motor B - Reverse
  ledcSetup(PWM_CHANNEL_RPWM_B, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(RPWM_B, PWM_CHANNEL_RPWM_B);
  
  // Initialize all motors to stopped state
  ledcWrite(PWM_CHANNEL_LPWM_A, 0);
  ledcWrite(PWM_CHANNEL_RPWM_A, 0);
  ledcWrite(PWM_CHANNEL_LPWM_B, 0);
  ledcWrite(PWM_CHANNEL_RPWM_B, 0);

  // Initialize servos
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo1.write(90);  // Center position
  servo2.write(90);  // Center position

  Serial.println("\n========================================");
  Serial.println("🚗 RECEIVER ESP32 - READY!");
  Serial.println("========================================");
  Serial.println("✅ BTS7960 Motor Driver Initialized");
  Serial.println("✅ Servos Initialized (GPIO 18, 19)");
  Serial.println("✅ ESP-NOW Initialized");
  Serial.println("✅ PWM Channels Configured");
  Serial.println("📡 Waiting for data...");
  Serial.println("========================================\n");
}

void loop() {
  // Nothing to do here, all handled in callback
}

