# Smart Water Tank Management System using LPC2129 ARM7

An embedded smart water-tank monitoring and control system developed using the **NXP LPC2129 ARM7 microcontroller**.

The system monitors water level, temperature, and tank distance using multiple sensors. Based on the water level, the system automatically controls the pump and servo-operated valve. It also supports manual pump control, LCD/UART monitoring, RTC time management, EEPROM data storage, CAN communication, buzzer alerts, and ESP-01/ThingSpeak IoT integration.

---

## Features

- LPC2129 ARM7-based embedded control
- Water-level monitoring using ADC
- LM35 temperature monitoring
- Ultrasonic distance measurement
- Automatic pump control
- Manual pump ON/OFF control
- AUTO/MANUAL operating modes
- Servo-based valve control
- Red, Orange and Green LED indication
- Buzzer warning system
- 16x2 LCD monitoring
- UART0 serial monitoring
- RTC time monitoring
- EEPROM data storage
- CAN communication
- ESP-01 Wi-Fi integration
- ThingSpeak cloud integration
- Real-time system status reporting

---

# System Architecture

The LPC2129 acts as the main controller and communicates with sensors, actuators, displays, memory devices and communication modules.

<img width="851" height="1024" alt="block diagram" src="https://github.com/user-attachments/assets/1d6e38a0-3ad2-412b-937d-b97d10f45747" />

---

# 🧠 Main Controller

The project uses the **LPC2129 ARM7TDMI-S microcontroller** as the central controller.

The main application initializes the required peripherals and continuously performs:

1. Sensor reading
2. Water-level monitoring
3. Temperature monitoring
4. Distance measurement
5. AUTO/MANUAL control
6. Pump control
7. Servo valve control
8. LCD display update
9. UART status reporting
10. EEPROM data storage
11. RTC time reading
12. CAN communication
13. Alert generation
14. Wi-Fi/ThingSpeak software operation

---

# 💧 Water-Level Monitoring

The water-level sensor is connected to an ADC channel of the LPC2129.

The ADC provides a **10-bit value from 0 to 1023**.

The current water-level conversion used in the project is:

```text
Water Level (%) = (ADC Value × 100) / 1023
```

The calculated water level is used by the automatic control system.

### Water-Level Conditions

| Water Level | Pump | Valve | LED |
|-------------|------|-------|-----|
| `< 30%` | ON | OPEN | RED |
| `30% - 79%` | OFF | HALF OPEN | ORANGE |
| `≥ 80%` | OFF | CLOSED | GREEN |

---

# 🌡️ Temperature Monitoring

The project uses an **LM35 temperature sensor** to monitor the temperature.

The LM35 provides an analog voltage proportional to temperature.

The ADC is used to read the sensor value.

The temperature is also used for generating a warning condition.

```text
Temperature > 45°C
        │
        ▼
High Temperature Warning
        │
        ▼
     Buzzer ON
```

---

# 📏 Ultrasonic Distance Measurement

An ultrasonic sensor is used to measure the distance between the sensor and the water surface.

### Pin Configuration

```text
TRIG → P0.10
ECHO → P0.11
```

The trigger pin generates a pulse of approximately **10 µs**.

The echo pulse duration is measured using the LPC2129 timer.

The distance is calculated using:

```text
Distance = (Duration × 0.0343) / 2
```

The division by 2 is required because the ultrasonic wave travels to the water surface and returns to the sensor.

---

# ⚙️ Automatic Mode

In AUTO mode, the pump and servo valve are controlled automatically according to the water level.

```text
                    AUTO MODE
                        │
                        ▼
                Read Water Level
                        │
          ┌─────────────┼─────────────┐
          │             │             │
          ▼             ▼             ▼
        < 30%        30 - 79%       >= 80%
          │             │             │
          ▼             ▼             ▼
       Pump ON       Pump OFF       Pump OFF
       Valve OPEN    Valve HALF     Valve CLOSED
       RED LED       ORANGE LED     GREEN LED
```

### Low Water Condition

When:

```text
Water Level < 30%
```

The system:

- Turns ON the pump
- Opens the servo valve
- Turns ON the red LED
- Activates the buzzer

### Intermediate Condition

When:

```text
30% ≤ Water Level < 80%
```

The system:

- Turns OFF the pump
- Moves servo to 90°
- Turns ON the orange LED

### Full Tank Condition

When:

```text
Water Level ≥ 80%
```

The system:

- Turns OFF the pump
- Moves servo to 0°
- Turns ON the green LED

---

# 🎛️ Manual Mode

The system also supports manual pump control.

In manual mode, the user can directly control the pump using the switches.

Current switch definitions:

```c
#define SW2   (1<<14)
#define SW3   (1<<15)
```

The manual control operates as:

```text
SW2 → Pump ON
SW3 → Pump OFF
```

The external interrupt is used for AUTO/MANUAL mode switching.

The exact switch behavior depends on the active-low switch configuration of the development board.

---

# 🔧 Servo Valve Control

A servo motor is used to represent the water valve.

The servo operates at three positions:

```text
Water Level < 30%
        ↓
Servo = 180°
Valve OPEN

30% ≤ Water Level < 80%
        ↓
Servo = 90°
Valve HALF OPEN

Water Level ≥ 80%
        ↓
Servo = 0°
Valve CLOSED
```

---

# 🚰 Pump and Relay Control

The relay controls the water pump.

The pump is automatically controlled according to the water level in AUTO mode.

In MANUAL mode, the pump can be controlled using the switches.

```text
Pump ON
   ↓
Relay ON
   ↓
Water Pump ON

Pump OFF
   ↓
Relay OFF
   ↓
Water Pump OFF
```

---

# 🚦 LED Indication

Three LEDs indicate the water level.

```c
#define RED     (1<<17)
#define ORANGE  (1<<18)
#define GREEN   (1<<19)
```

| LED | Condition | Meaning |
|-----|-----------|---------|
| Red | Water < 30% | Low Water |
| Orange | 30% - 79% | Intermediate Level |
| Green | ≥ 80% | Tank Full |

---

# 🚨 Buzzer Alert

The buzzer provides an audible warning during abnormal conditions.

Current buzzer condition:

```text
Water Level < 30%
        OR
Temperature > 45°C
        ↓
Buzzer ON
```

The buzzer is defined as:

```c
#define BUZZER (1<<21)
```

---

# 🖥️ LCD Display

A 16x2 LCD is used for local monitoring.

Example output:

```text
W:45% T:32C
D:20cm P:OFF
```

Where:

```text
W → Water Level
T → Temperature
D → Distance
P → Pump Status
```

The LCD provides real-time information without requiring a PC.

---

# 💻 UART Monitoring

UART0 is used for displaying complete system status on a PC terminal.

Example:

```text
=====================================
 SMART WATER TANK MANAGEMENT SYSTEM
=====================================

Project Status : RUNNING

Mode : AUTO

Water Level : 45%
Distance : 20 cm
Temperature : 32 C

Pump Status : OFF
Relay Status : OFF
Valve Status : HALF OPEN

WiFi Status : NOT CONNECTED
Cloud Status : NOT UPDATED

RTC Time : 10:30:25

EEPROM Status : DATA SAVED
CAN Status : ACTIVE

System Status : NORMAL
-------------------------------------
Monitoring...
```

UART0 is mainly used for debugging, monitoring and displaying the project status.

---

# 🕐 RTC

The RTC is used to maintain system time.

The LPC2129 communicates with the RTC through the **I2C interface**.

The current application reads the time using:

```c
rtc_get_time(&h,&m,&s);
```

The time is then displayed through UART.

Example:

```text
RTC Time : 10:30:25
```

---

# 💾 EEPROM

EEPROM is used for storing important system data.

The current application stores:

```text
Address     Data
-------------------------
0x00        Water Level
0x01        Temperature
0x02        Pump Status
0x03        Distance
```

The EEPROM communicates with the LPC2129 using the I2C interface.

EEPROM provides non-volatile storage, allowing stored information to remain available after reset or power loss depending on the EEPROM device and implementation.

---

# 📡 CAN Communication

CAN is used for transferring system information between CAN nodes.

The current project prepares CAN messages for:

- Water Level
- Temperature
- Distance
- Pump Status

### CAN Frame 1 — Water Level

```text
CAN ID : 0x101
Data   : Water Level
```

### CAN Frame 2 — Temperature

```text
CAN ID : 0x102
Data   : Temperature
```

### CAN Frame 3 — Distance

```text
CAN ID : 0x103
Data   : Distance
```

### CAN Frame 4 — Pump Status

```text
CAN ID : 0x104
Data   : Pump Status

0 → Pump OFF
1 → Pump ON
```

The CAN messages are transmitted using the LPC2129 CAN1 peripheral.

---

# 📶 ESP-01 and ThingSpeak

The project contains an ESP-01 Wi-Fi driver for IoT integration.

The ESP-01 is controlled using AT commands.

The software is designed to perform:

```text
Initialize ESP-01
       ↓
AT+CWMODE=1
       ↓
Connect to Wi-Fi
       ↓
Open TCP Connection
       ↓
api.thingspeak.com
       ↓
Send HTTP GET Request
       ↓
Update ThingSpeak
       ↓
Close Connection
```

The ThingSpeak request is designed to send:

```text
Field 1 → Water Level
Field 2 → Temperature
Field 3 → Distance
```

### Important Note

The ESP-01/ThingSpeak functionality is included in the project software as an IoT integration feature.

Actual cloud communication depends on:

- ESP-01 hardware
- Wi-Fi availability
- Network configuration
- UART communication
- ThingSpeak configuration

The main water-tank control system does not depend on the cloud connection for its local operation.

---

# 🔄 I2C Communication

I2C is used for communication with the RTC and EEPROM.

```text
                    LPC2129
                       │
                      I2C
                       │
             ┌─────────┴─────────┐
             │                   │
             ▼                   ▼
            RTC                EEPROM
             │                   │
         Time Data          Stored Data
```

The RTC and EEPROM can share the same I2C bus using different device addresses.

---

# Software Flow

<img width="658" height="1024" alt="softwareflowchart" src="https://github.com/user-attachments/assets/42c004fd-7595-424c-bca9-d2e32c31b35a" />

---

# 🔌 Hardware Interfaces

| Peripheral / Component | Interface / Pin |
|------------------------|-----------------|
| Water Level Sensor | ADC Channel 1 |
| LM35 Temperature Sensor | ADC |
| Ultrasonic TRIG | P0.10 |
| Ultrasonic ECHO | P0.11 |
| Manual Switch 1 | P0.14 |
| Manual Switch 2 | P0.15 |
| Red LED | P0.17 |
| Orange LED | P0.18 |
| Green LED | P0.19 |
| Buzzer | P0.21 |
| RTC | I2C |
| EEPROM | I2C |
| LCD | LCD Driver |
| Relay | Relay Driver |
| Servo | PWM |
| CAN | CAN1 Peripheral |
| ESP-01 | Wi-Fi Driver / UART |

> Pin assignments should be verified with the final development-board wiring before hardware submission.

---

# 🛠️ Build Environment

### Microcontroller

```text
NXP LPC2129 ARM7TDMI-S
```

### IDE

```text
Keil µVision
```

### Programming Language

```text
Embedded C
```

### Communication Protocols

```text
UART
I2C
CAN
Wi-Fi
```

### Peripherals

```text
ADC
GPIO
PWM
Timer
External Interrupt
```

---
