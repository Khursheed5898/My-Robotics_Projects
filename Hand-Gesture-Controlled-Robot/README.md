# Hand Gesture-Controlled Mecanum Wheel Robot (ESP-NOW)

**Timeline:** Jan 2026 – Feb 2026  
**Author:** Khursheed Alam  

## Overview

A wireless gesture-controlled omnidirectional mobile robot built using dual ESP32 boards, MPU6050 IMU tilt sensing, and low-latency peer-to-peer ESP-NOW communication. Implements 4-wheel Mecanum inverse kinematics and PWM motor-driver control in Embedded C for smooth holonomic translation and rotation.

## Key Features

- **Gesture-Based Wireless Control:** Dual ESP32 architecture (transmitter glove/controller + receiver robot) communicating over low-latency peer-to-peer **ESP-NOW**.
- **IMU Tilt Sensing:** Reads hand orientation and tilt angles from an **MPU6050** 6-axis IMU over **I2C**.
- **Holonomic Omnidirectional Motion:** 4-wheel **Mecanum inverse kinematics** supporting forward/backward, lateral strafing, diagonal movement, and in-place rotation.
- **Real-Time Motor Control:** Smooth **PWM motor-driver control** written in **Embedded C**.

## Tech Stack & Skills

- **Microcontrollers:** Dual ESP32 boards
- **Programming & Firmware:** Embedded C, Real-Time Control Systems, Firmware Development
- **Communication Protocols:** ESP-NOW (Peer-to-Peer), I2C
- **Sensors & Actuators:** MPU6050 (IMU), PWM Motor Drivers, DC Motors, Mecanum Wheel Chassis
- **Robotics & Kinematics:** Mecanum Inverse Kinematics, Sensor Fusion

## Suggested Repository Structure

```text
Hand-Gesture-Controlled-Robot/
├── transmitter/       # ESP32 gesture controller firmware (MPU6050 + ESP-NOW TX)
├── receiver/          # ESP32 robot firmware (ESP-NOW RX + Mecanum kinematics + PWM)
├── hardware/          # Schematics, pinout tables, and wiring diagrams
├── docs/              # Demo videos, kinematic equations, and test logs
└── README.md
```
