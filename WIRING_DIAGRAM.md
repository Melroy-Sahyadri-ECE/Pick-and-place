# 🔌 Complete Wiring Diagram

## 📡 TRANSMITTER (Controller ESP32)

```
┌─────────────────────────────────────────────────────────┐
│                    TRANSMITTER ESP32                     │
├─────────────────────────────────────────────────────────┤
│                                                          │
│  JOYSTICK MODULE:                                        │
│  ├─ VCC ──────────► 3.3V                                │
│  ├─ GND ──────────► GND                                 │
│  ├─ VRx ──────────► GPIO 35 (X-axis)                    │
│  └─ VRy ──────────► GPIO 34 (Y-axis)                    │
│                                                          │
│  POTENTIOMETER 1 (Servo 1 Control):                     │
│  ├─ VCC ──────────► 3.3V                                │
│  ├─ GND ──────────► GND                                 │
│  └─ Signal ───────► GPIO 32                             │
│                                                          │
│  POTENTIOMETER 2 (Servo 2 Control):                     │
│  ├─ VCC ──────────► 3.3V                                │
│  ├─ GND ──────────► GND                                 │
│  └─ Signal ───────► GPIO 33                             │
│                                                          │
└─────────────────────────────────────────────────────────┘
```

---

## 🚗 RECEIVER (Car ESP32)

```
┌─────────────────────────────────────────────────────────┐
│                     RECEIVER ESP32                       │
├─────────────────────────────────────────────────────────┤
│                                                          │
│  BTS7960 MOTOR DRIVER (Right Motor - Motor A):          │
│  ├─ RPWM ─────────► GPIO 27 (Reverse PWM)               │
│  ├─ LPWM ─────────► GPIO 26 (Forward PWM)               │
│  ├─ R_EN ─────────► VCC (5V - Always Enabled)           │
│  ├─ L_EN ─────────► VCC (5V - Always Enabled)           │
│  ├─ VCC ──────────► 5V Power Supply                     │
│  └─ GND ──────────► GND                                 │
│                                                          │
│  BTS7960 MOTOR DRIVER (Left Motor - Motor B):           │
│  ├─ RPWM ─────────► GPIO 33 (Reverse PWM)               │
│  ├─ LPWM ─────────► GPIO 25 (Forward PWM)               │
│  ├─ R_EN ─────────► VCC (5V - Always Enabled)           │
│  ├─ L_EN ─────────► VCC (5V - Always Enabled)           │
│  ├─ VCC ──────────► 5V Power Supply                     │
│  └─ GND ──────────► GND                                 │
│                                                          │
│  SERVO 1:                                                │
│  ├─ Red (VCC) ────► 5V Power Supply                     │
│  ├─ Brown (GND) ──► GND                                 │
│  └─ Orange (PWM) ─► GPIO 18                             │
│                                                          │
│  SERVO 2:                                                │
│  ├─ Red (VCC) ────► 5V Power Supply                     │
│  ├─ Brown (GND) ──► GND                                 │
│  └─ Orange (PWM) ─► GPIO 19                             │
│                                                          │
└─────────────────────────────────────────────────────────┘
```

---

## ⚡ Power Supply Connections

```
┌─────────────────────────────────────────────────────────┐
│                    POWER DISTRIBUTION                    │
├─────────────────────────────────────────────────────────┤
│                                                          │
│  BATTERY (7.4V LiPo or similar):                         │
│  ├─ Positive (+) ──► BTS7960 Motor Drivers VCC          │
│  ├─ Positive (+) ──► 5V BEC Input                       │
│  └─ Negative (-) ──► Common GND                         │
│                                                          │
│  5V BEC (Battery Eliminator Circuit):                    │
│  ├─ Input ─────────► Battery Positive                   │
│  ├─ 5V Out ────────► ESP32 VIN                          │
│  ├─ 5V Out ────────► Servo 1 VCC (Red wire)             │
│  ├─ 5V Out ────────► Servo 2 VCC (Red wire)             │
│  └─ GND ───────────► Common GND                         │
│                                                          │
│  COMMON GROUND:                                          │
│  └─ Connect all GND pins together                       │
│     (Battery, ESP32, BTS7960, Servos, BEC)              │
│                                                          │
└─────────────────────────────────────────────────────────┘
```

---

## 📊 Pin Summary Tables

### Transmitter ESP32 Pins
| Component | Pin | GPIO | Function |
|-----------|-----|------|----------|
| Joystick X | VRx | 35 | X-axis analog input |
| Joystick Y | VRy | 34 | Y-axis analog input |
| Potentiometer 1 | Signal | 32 | Servo 1 angle control |
| Potentiometer 2 | Signal | 33 | Servo 2 angle control |

### Receiver ESP32 Pins
| Component | Pin | GPIO | Function |
|-----------|-----|------|----------|
| Motor A (Right) | LPWM | 26 | Forward PWM |
| Motor A (Right) | RPWM | 27 | Reverse PWM |
| Motor B (Left) | LPWM | 25 | Forward PWM |
| Motor B (Left) | RPWM | 33 | Reverse PWM |
| Servo 1 | PWM | 18 | Position control |
| Servo 2 | PWM | 19 | Position control |

---

## ⚠️ Important Notes

1. **Servo Power**: Servos MUST be powered from 5V, NOT 3.3V
2. **Common Ground**: All GND connections must be connected together
3. **Motor Driver Enable**: R_EN and L_EN pins on BTS7960 connected to VCC (always enabled)
4. **ESP32 Power**: Can be powered via USB or VIN pin (5V from BEC)
5. **Battery**: Use appropriate voltage for your motors (typically 7.4V - 11.1V LiPo)

---

## 🔧 Testing Sequence

1. **Get MAC Address**: Upload GetMacAddress code to receiver ESP32
2. **Update MAC**: Put receiver MAC in transmitter code
3. **Test Joystick**: Upload Joystick-Value-Check to verify readings
4. **Upload Receiver**: Upload receiver code to car ESP32
5. **Upload Transmitter**: Upload transmitter code to controller ESP32
6. **Test System**: Move joystick and potentiometers to verify control

---
