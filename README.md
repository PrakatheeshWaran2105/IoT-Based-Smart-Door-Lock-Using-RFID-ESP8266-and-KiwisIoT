# IoT-Based Smart Door Lock Using RFID, ESP8266 and KiwisIoT

## Overview

This project implements an IoT-Based Smart Door Lock System using NodeMCU ESP8266 and an RC522 RFID reader.

The system authenticates employees using their RFID identity cards. Registered employees can unlock the door, while unauthorized cards are rejected.

Employee information, access status, and door status are transmitted to the KiwisIoT cloud dashboard through Wi-Fi.

## Features

- RFID-based employee identification.
- Employee name and designation verification.
- Automatic door unlocking for authorized cards.
- Automatic door locking after a configured period.
- Green LED indication for authorized access.
- Red LED indication for unauthorized access.
- Buzzer alerts for access events.
- Wi-Fi connectivity using ESP8266.
- Real-time KiwisIoT dashboard updates.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| RC522 RFID Reader | 1 |
| RFID Employee ID Card | 1 |
| MOSFET Driver Circuit | 1 |
| Buzzer | 1 |
| Green LED | 1 |
| Red LED | 1 |
| Suitable Door Lock and Power Supply | 1 |
| Jumper Wires | As required |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- MFRC522 Library
- KiwisIoT Arduino Library
- KiwisIoT Account

## Circuit Connections

### RC522 RFID Reader to NodeMCU ESP8266

| RC522 | NodeMCU |
|---|---|
| SDA / SS | D2 |
| SCK | D5 |
| MOSI | D7 |
| MISO | D6 |
| RST | D1 |
| 3.3V | 3V3 |
| GND | GND |

### Output Connections

| Component | NodeMCU |
|---|---|
| MOSFET Driver Signal | D0 |
| Buzzer | D3 |
| Green LED | D4 |
| Red LED | D8 |

**Note:** RC522 operates at 3.3V. Use an appropriately rated MOSFET driver and separate power supply for the door lock. Provide flyback protection for an inductive lock.

## Working Principle

1. The NodeMCU ESP8266 initializes the RFID reader and KiwisIoT connection.
2. The RC522 reads the UID of the employee RFID card.
3. The ESP8266 compares the UID with registered employee information.
4. If the UID matches, employee details are identified and access is granted.
5. The MOSFET driver activates the door lock for five seconds.
6. The green LED and buzzer indicate successful authentication.
7. If the UID does not match, access is denied and the red LED and buzzer indicate an unauthorized attempt.
8. Employee and door information are transmitted to the KiwisIoT dashboard.

## KiwisIoT Dashboard Integration

KiwisIoT is used for remote monitoring of employee access and door status.

### Dashboard Configuration

| Channel | Parameter | Example |
|---|---|---|
| 0 | Employee Name | Prakatheeshwaran.R |
| 1 | Access Status | Access Granted |
| 2 | Door Status | Door Unlocked |

The dashboard receives the latest employee and access information through the KiwisIoT cloud platform.

Use text-compatible widgets for the employee name and status messages.

## Employee Registration

Employee information is registered in the Arduino program using the RFID UID.

Example:

```cpp
Employee employees[] = {
  {
    {0xDE, 0xAD, 0xBE, 0xEF},
    4,
    "Prakatheeshwaran.R",
    "Kiwistron",
    "Fullstack Developer"
  }
};
```

Replace the example UID with the actual UID read from your RFID card.

Additional employees can be registered by adding more employee records.

## Installation and Setup

### 1. Install Arduino IDE

Download and install Arduino IDE.

https://www.arduino.cc/en/software

### 2. Install ESP8266 Board Package

Add ESP8266 board support through Arduino IDE Boards Manager.

Select NodeMCU 1.0 (ESP-12E Module).

### 3. Install Required Libraries

Install:

- MFRC522
- KiwisIoT

### 4. Configure Wi-Fi

Update your Wi-Fi credentials in the Arduino program.

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 5. Configure KiwisIoT

Create a dashboard in KiwisIoT and copy its Topic ID.

Update the topic in your Arduino program.

```cpp
KiwisIoT kiwis(
  ssid,
  password,
  "YOUR_DASHBOARD_TOPIC_ID"
);
```

### 6. Register the Employee RFID Card

Scan the employee card and read its UID using the Serial Monitor.

Replace the demonstration UID with the actual card UID in the employee registration section.

### 7. Upload the Code

Connect NodeMCU ESP8266 to your computer, select the correct COM port, and upload the Arduino sketch.

### 8. Monitor the Dashboard

Open the KiwisIoT dashboard and observe employee information, access status, and door status.

## Expected Output

### Authorized Access

```text
KIWISTRON RFID SMART DOOR LOCK

Card UID: XX XX XX XX

ACCESS GRANTED

Employee: Prakatheeshwaran.R
Organization: Kiwistron
Designation: Fullstack Developer

Door Unlocked
Door Locked
```

### Unauthorized Access

```text
ACCESS DENIED

Employee: Unknown
Access Status: Unauthorized

Door Locked
```

## Applications

- Office employee access control.
- Smart home security.
- College laboratories.
- Restricted access rooms.
- Small business security systems.

## Future Improvements

- Multiple employee registration.
- Cloud-based employee database.
- Access history and timestamps.
- Email alerts for unauthorized access.
- Administrator access management.
- Mobile-based access monitoring.

## Security Considerations

This project uses RFID UID matching as a demonstration authentication method. Basic RFID UIDs can sometimes be copied or emulated, so UID matching alone should not be considered high-security authentication for sensitive facilities.

For production deployments, use stronger credentials, protected employee registration, secure communication, and an appropriate fail-safe door-lock design.

Project Link:https://www.hackster.io/prakatheesh2105/iot-based-smart-door-lock-using-rfid-esp8266-and-kiwisiot-eb5762

- KiwisIoT Website: https://www.kiwisiot.in/
- KiwisIoT Arduino Library: https://github.com/Kiwistron/KiwisIoT
- KiwisIoT Projects: https://github.com/Kiwistron/KiwisIoT-Projects
