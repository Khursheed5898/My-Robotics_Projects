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
  - **Tank Mode:** Completed (`100%`) differential forward, backward, left, and right control with auto-neutral calibration, low-pass filtering, deadband scaling, and PWM speed ramping.
  - **Mecanum Mode:** FreeRTOS task-based 4-wheel omnidirectional kinematics (forward/backward, lateral strafing, diagonal movement `Q`/`E`, and in-place rotation `Z`/`C`) with watchdog failsafe on a custom 3D-printed chassis.
- **Custom 3D-Printed Chassis & Motor Drive:** Lightweight 3D-printed frame housing dual L298N H-bridge drivers, four geared DC motors, and Mecanum wheels.

## Firmware & Source Code Modules

Integrated from `UtkarshTripathiCv2` (`GESTURE` & `handgesturecarespnow`):

### 1. [`tank-mode-esp-now/`](./tank-mode-esp-now/) — Smooth Proportional Tank Control *(from `GESTURE`)*
- [`TRANSMITREMOTe.ino`](./tank-mode-esp-now/TRANSMITREMOTe.ino) — ESP32 + MPU6050 transmitter with startup neutral calibration, low-pass jitter filter (`ALPHA = 0.25`), deadzone mapping, and `40 Hz` ESP-NOW proportional throttle/steering packets.
- [`RECEIVERCAR.INO`](./tank-mode-esp-now/RECEIVERCAR.INO) — ESP32 L298N tank-mixing receiver with `MIN_PWM`–`MAX_PWM` deadband scaling, smooth speed ramping (`RAMP_STEP = 18`), and `400 ms` signal-loss fail-safe.
- [`macesp.ino`](./tank-mode-esp-now/macesp.ino) — Utility sketch to print the receiver ESP32 Station MAC address for ESP-NOW pairing.

### 2. [`mecanum-mode-esp-now/`](./mecanum-mode-esp-now/) — Omnidirectional Mecanum Kinematics *(from `handgesturecarespnow`)*
- [`UPDATEDRECEIVER.ino`](./mecanum-mode-esp-now/UPDATEDRECEIVER.ino) & [`updatedtransmitter.ino`](./mecanum-mode-esp-now/updatedtransmitter.ino) — Full 8-direction Mecanum control (`F`, `B`, `L`, `R` strafe, `Q`/`E` diagonal, `Z`/`C` CCW/CW rotate) using FreeRTOS `TaskMotor` and ESP-NOW on Channel `6`.
- [`perfectorx.ino`](./mecanum-mode-esp-now/perfectorx.ino), [`perfectotx.ino`](./mecanum-mode-esp-now/perfectotx.ino), [`straferx.ino`](./mecanum-mode-esp-now/straferx.ino), [`strafetx.ino`](./mecanum-mode-esp-now/strafetx.ino) — Task Watchdog Timer (`WDT_TIMEOUT = 5s`) and speed-ramped Mecanum/Strafe firmware iterations.
- [`nowupdated4rc.ino`](./mecanum-mode-esp-now/nowupdated4rc.ino), [`nowupdated4tx.ino`](./mecanum-mode-esp-now/nowupdated4tx.ino), [`receiver.ino`](./mecanum-mode-esp-now/receiver.ino), [`transmitter.ino`](./mecanum-mode-esp-now/transmitter.ino) — Baseline ESP-NOW Mecanum TX/RX sketches.
- [`checkall.ino`](./mecanum-mode-esp-now/checkall.ino) — Standalone 5-second dual-L298N hardware pin & strafe test.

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
- **Programming & Firmware:** Embedded C, FreeRTOS (`xTaskCreatePinnedToCore`), Real-Time Control Systems, Firmware Development
- **Communication Protocols:** ESP-NOW (Peer-to-Peer), I2C
- **Sensors & Actuators:** MPU6050 (IMU), Dual L298N Motor Drivers, Geared DC Motors, Mecanum Wheel Chassis, Ultrasonic Sensor
- **CAD & Robotics:** Custom 3D-Printed Chassis, Tank & Mecanum Inverse Kinematics

## Repository Structure

```text
Hand-Gesture-Controlled-Robot/
├── tank-mode-esp-now/                                    # ESP-NOW proportional tank TX/RX + MAC utility
├── mecanum-mode-esp-now/                                 # FreeRTOS omnidirectional Mecanum TX/RX firmware
├── Hand-Gesture Controlled Robot Car Infographic-3.png   # System overview & drive modes
├── I1.png                                                # Physical prototype (3D chassis + dual L298N + ESP32)
├── Screenshot 2026-12-10 161842.png                      # 4WD Mecanum hardware component layout
├── Screenshot 2026-12-20 154535.png                      # Drive mode milestone update
└── README.md
```
