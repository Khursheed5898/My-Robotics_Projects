# Newton’s Apple — IoT Impact & Free-Fall Drop Testing Device

**Timeline:** Jun 2025 – Jul 2025  
**Author:** Khursheed Alam  

## Overview

An embedded free-fall height and g-force impact measurement device integrating an ESP32, MPU6050 accelerometer, and TTP223 capacitive touch trigger using hardware interrupts. Features an automated Wi-Fi telemetry pipeline that streams real-time drop height, impact peak, and test logs to a Telegram Bot interface.

## Key Features

- **Free-Fall & Impact Measurement:** Captures free-fall duration, drop height, and peak g-force impact using an **MPU6050** accelerometer over **I2C**.
- **Interrupt-Driven Triggering:** Uses a **TTP223** capacitive touch sensor connected to **ESP32** hardware interrupts for precise drop detection.
- **Automated IoT Telemetry:** Streams real-time drop height, peak impact metrics, and test logs over **Wi-Fi** to a **Telegram Bot** via HTTP/REST APIs.

## Tech Stack & Skills

- **Microcontrollers:** ESP32
- **Programming & Firmware:** Embedded C, Hardware Interrupts, Firmware Development
- **Communication Protocols & IoT:** I2C, Wi-Fi, HTTP/REST APIs, Telegram Bot API
- **Sensors:** MPU6050 (Accelerometer & Gyroscope), TTP223 Capacitive Touch Sensor

## Suggested Repository Structure

```text
Newtons-Apple-IoT-Drop-Testing-Device/
├── firmware/          # ESP32 Embedded C firmware (interrupts, I2C, Wi-Fi, Telegram API)
├── hardware/          # Circuit schematics, pin mappings, and enclosure notes
├── docs/              # Sample telemetry logs, calibration data, and test results
└── README.md
```
