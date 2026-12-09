# Smart Precision Agriculture & Autonomous Farm Safety System

**Timeline:** Apr 2025 – May 2025  
**Author:** Khursheed Alam  

## Overview

A multi-sensor embedded control node integrating soil moisture, DHT temperature/humidity, MQ gas, and PIR motion sensors with a relay-driven water pump and alarm actuators. Implements closed-loop threshold automation for precision irrigation and real-time intrusion and gas-hazard alerts.

## Key Features

- **Precision Irrigation:** Closed-loop threshold automation using a **Soil Moisture** sensor and **DHT11/22** temperature/humidity readings to control a **relay-driven water pump**.
- **Autonomous Farm Safety:** Real-time **PIR** motion detection for intrusion alerts and **MQ Gas** sensing for hazardous gas/smoke detection via alarm actuators.
- **Multi-Sensor Embedded Node:** Integrates analog and digital sensors on **Arduino** and **ESP8266 (NodeMCU)** platforms.

## Tech Stack & Skills

- **Microcontrollers:** Arduino, ESP8266 (NodeMCU)
- **Programming & Firmware:** Embedded C, Closed-Loop Control, Firmware Development
- **Sensors & Actuators:** Soil Moisture Sensor, DHT11/22, MQ Gas Sensor, PIR Motion Sensor, Relay Module, Water Pump, Alarm Actuators

## Suggested Repository Structure

```text
Precision-Agriculture-Monitoring-System/
├── firmware/          # Arduino / ESP8266 Embedded C source code
├── hardware/          # Schematics, relay wiring diagrams, and sensor pinouts
├── docs/              # Threshold calibration tables and field test logs
└── README.md
```
