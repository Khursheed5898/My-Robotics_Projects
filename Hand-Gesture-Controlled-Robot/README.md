# Hand Gesture-Controlled Mecanum Wheel Robot (ESP-NOW)

**Timeline:** Jan 2026 – Feb 2026  
**Author:** Khursheed Alam  

![Hand Gesture Controlled Car System Infographic](./Hand-Gesture%20Controlled%20Robot%20Car%20Infographic-3.png)

## Overview

A wireless gesture-controlled omnidirectional mobile robot built using dual **ESP32** boards, **MPU6050** IMU tilt sensing, a **3D-printed chassis**, **dual L298N motor drivers**, and low-latency peer-to-peer **ESP-NOW** communication. Supports both **Tank Mode** (100% logic completed) and **Mecanum Mode** (omnidirectional forward/backward, lateral, diagonal, and in-place rotation).

## Key Features

- **Gesture-Based Wireless Control:** Dual ESP32 architecture (wrist/hand IMU transmitter + robot receiver) communicating over low-latency peer-to-peer **ESP-NOW** (no Wi-Fi router required).
- **IMU Tilt Sensing:** Captures hand orientation and gesture tilt angles from an **MPU6050** 6-axis IMU over **I2C**.
- **Dual Drive Modes (Tank & Mecanum):**
  - **Tank Mode:** Completed (`100%`) differential forward, backward, left, and right control.
  - **Mecanum Mode:** Achieved 4-wheel omnidirectional kinematics (forward/backward, lateral strafing, diagonal movement, and in-place rotation).
- **Custom 3D-Printed Chassis & Motor Drive:** Lightweight 3D-printed frame housing dual L298N H-bridge drivers, four geared DC motors, and Mecanum wheels.

## Hardware Prototype & Architecture

### Physical Prototype Build (`I1.png`)

Top view of the custom 3D-printed chassis showing the **ESP32** controller wired via ribbon jumpers to **dual L298N motor driver boards** driving the four **Mecanum wheels**.

![Hand Gesture-Controlled Mecanum Robot Prototype](./I1.png)

### Hardware Component Layout (`Screenshot 2026-12-10 161842.png`)

Component breakdown of the 4WD Mecanum platform including the **ESP32**, expansion board, **ultrasonic sensor**, **passive buzzer**, **LED/IR modules**, **micro servo**, **4x gear motors**, **Mecanum wheels**, and **battery case**.

![4WD Mecanum Hardware Component Diagram](./Screenshot%202026-12-10%20161842.png)

### Development Milestone Update (`Screenshot 2026-12-20 154535.png`)

![Tank and Mecanum Drive Progress Post](./Screenshot%202026-12-20%20154535.png)

## Tech Stack & Skills

- **Microcontrollers:** Dual ESP32 boards
- **Programming & Firmware:** Embedded C, Real-Time Control Systems, Firmware Development
- **Communication Protocols:** ESP-NOW (Peer-to-Peer), I2C
- **Sensors & Actuators:** MPU6050 (IMU), Dual L298N Motor Drivers, Geared DC Motors, Mecanum Wheel Chassis, Ultrasonic Sensor
- **CAD & Robotics:** Custom 3D-Printed Chassis, Tank & Mecanum Inverse Kinematics

## Repository Structure

```text
Hand-Gesture-Controlled-Robot/
├── Hand-Gesture Controlled Robot Car Infographic-3.png   # System overview & drive modes
├── I1.png                                                # Physical prototype (3D chassis + dual L298N + ESP32)
├── Screenshot 2026-12-10 161842.png                      # 4WD Mecanum hardware component layout
├── Screenshot 2026-12-20 154535.png                      # Drive mode milestone update
└── README.md
```
