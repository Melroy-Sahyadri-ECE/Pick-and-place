#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>

#define JOY_X_PIN 35  // ADC input for joystick X
#define JOY_Y_PIN 34  // ADC input for joystick Y
#define POT1_PIN 32   // Potentiometer 1 for Servo 1
#define POT2_PIN 33   // Potentiometer 2 for Servo 2

uint8_t receiverAddress[] = { 0x00, 0x70, 0x07, 0x26, 0x1C, 0x30 };  // Receiver MAC

typedef struct struct_message {
  int16_t x;      // -1000 to 1000 range (mapped from ADC)
  int16_t y;
  uint8_t servo1; // 0-180 degrees
  uint8_t servo2; // 0-180 degrees
} struct_message;

struct_message myData;

void onSent(const uint8_t *macAddr, esp_now_send_status_t status) {
  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("✅ Send Status: SUCCESS");
  } else {
    Serial.println("❌ Send Status: FAILED");
    Serial.println("   Check: Is receiver powered on?");
    Serial.println("   Check: Is MAC address correct?");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n========================================");
  Serial.println("🎮 TRANSMITTER ESP32 - STARTING...");
  Serial.println("========================================");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);

  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ ESP-NOW init failed");
    while (1);
  }
  Serial.println("✅ ESP-NOW Initialized");
  
  esp_now_register_send_cb(onSent);
  Serial.println("✅ Send Callback Registered");

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 1;
  peerInfo.encrypt = false;

  Serial.print("📡 Receiver MAC: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", receiverAddress[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Failed to add peer");
    Serial.println("   Check MAC address is correct!");
    while (1);
  }
  Serial.println("✅ Receiver Added as Peer");
  
  Serial.println("========================================");
  Serial.println("🎮 TRANSMITTER READY!");
  Serial.println("📡 Sending data every 50ms...");
  Serial.println("========================================\n");
}

void loop() {
  int rawX = analogRead(JOY_X_PIN);
  int rawY = analogRead(JOY_Y_PIN);
  int rawPot1 = analogRead(POT1_PIN);
  int rawPot2 = analogRead(POT2_PIN);

  // Map joystick ADC 0-4095 to -1000 to +1000
  myData.x = map(rawX, 0, 4095, 1000, -1000);
  myData.y = map(rawY, 0, 4095, 1000, -1000);
  
  // Map potentiometers to servo angles 0-180
  myData.servo1 = map(rawPot1, 0, 4095, 0, 180);
  myData.servo2 = map(rawPot2, 0, 4095, 0, 180);

  Serial.println("========================================");
  Serial.printf("📊 RAW ADC:     X: %4d | Y: %4d | Pot1: %4d | Pot2: %4d\n", rawX, rawY, rawPot1, rawPot2);
  Serial.printf("📐 MAPPED:      X: %4d | Y: %4d | S1: %3d° | S2: %3d°\n", myData.x, myData.y, myData.servo1, myData.servo2);
  
  // Determine direction
  Serial.print("📍 DIRECTION:   ");
  if (abs(myData.x) < 150 && abs(myData.y) < 150) {
    Serial.println("⏹️  STOPPED (in deadzone)");
  } else if (myData.y > 150 && abs(myData.x) < 150) {
    Serial.println("⬆️  FORWARD");
  } else if (myData.y < -150 && abs(myData.x) < 150) {
    Serial.println("⬇️  BACKWARD");
  } else if (myData.x > 150 && abs(myData.y) < 150) {
    Serial.println("➡️  RIGHT TURN");
  } else if (myData.x < -150 && abs(myData.y) < 150) {
    Serial.println("⬅️  LEFT TURN");
  } else if (myData.y > 150 && myData.x > 150) {
    Serial.println("↗️  FORWARD-RIGHT");
  } else if (myData.y > 150 && myData.x < -150) {
    Serial.println("↖️  FORWARD-LEFT");
  } else if (myData.y < -150 && myData.x > 150) {
    Serial.println("↘️  BACKWARD-RIGHT");
  } else if (myData.y < -150 && myData.x < -150) {
    Serial.println("↙️  BACKWARD-LEFT");
  } else {
    Serial.println("⏹️  STOPPED (near deadzone)");
  }

  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&myData, sizeof(myData));

  if (result != ESP_OK) {
    Serial.println("❌ ESP-NOW Send Error!");
    Serial.println("   Check receiver is powered on");
  }

  delay(50);
}
