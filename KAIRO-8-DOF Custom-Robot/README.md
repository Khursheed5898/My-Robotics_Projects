# KAIRO — Custom 8-DOF Quadruped Robot

**Timeline:** Sep 2026 – Oct 2026  
**Author:** Khursheed Alam  
**Status:** First stable crawl achieved  

> *"No pre-made kits. No downloaded STL files. Just a blank CAD workspace, raw filament, and a lot of math."*

![KAIRO 8-DOF Quadruped Robot Showcase](./K1.png)

## Overview

**KAIRO** is a custom **8-DOF quadruped robot** designed, 3D-printed, wired, and programmed 100% from scratch. Built without pre-made kits or downloaded STL models, the quadruped uses an **ESP32 (`ESP-WROOM-32`)** controller, a **PCA9685** I2C PWM driver, **8 servo motors** (2 DOF per leg), custom 3D-printed mechanical leg linkages, an onboard ultrasonic sensor, and a **14.8V 3200mAh 18650 Li-ion** battery pack to achieve stable crawling locomotion.

## Key Features

- **100% Custom 3D-Printed Mechanics:** Designed from a blank CAD workspace and fabricated with raw filament for lightweight quadruped leg geometry.
- **8-DOF Quadruped Locomotion & Motion Control:** 4 legs × 2 servo-actuated joints per leg (`8 servos` total) programmed and calibrated for coordinated leg movements and initial stable crawling in **Embedded C/C++** through iterative mechanical prototyping.
- **ESP32 Control & Sensing:** Powered by an **ESP32 (`ESP-WROOM-32`)** main controller paired with a **PCA9685** servo driver and front-mounted **ultrasonic distance sensor**.
- **Onboard Li-ion Power:** High-capacity **14.8V 3200mAh 18650** lithium-ion rechargeable battery pack for untethered crawling operation.

## Hardware Architecture & Component Details (`I1` – `I4`)

### 1. Front View of 3D-Printed Leg & PCA9685 Servo Driver (`I1.png`)

Close-up of one assembled **2-DOF quadruped leg** mounted to the custom 3D-printed chassis plate. Each leg links two servo-driven joints (hip/femur and knee/tibia) via custom white printed arms, servo horns, and a treaded foot tip for ground grip. In the upper right, the **PCA9685** 16-channel I2C PWM driver (`VCC`, `SDA`, `SCL`, `OE`, `GND`) routes synchronized PWM control signals and power to the leg servos.

![Front View of KAIRO 3D-Printed Quadruped Leg and PCA9685 Driver](./I1.png)

### 2. Main Controller — ESP32 (`ESP-WROOM-32`) (`I2.png`)

The **ESP32 (`ESP-WROOM-32` / `CP2102` USB-C)** microcontroller acts as KAIRO's central brain, computing quadruped gait sequences, calibrating joint angle offsets, reading the ultrasonic distance sensor, and driving the servo array over I2C in **Embedded C/C++**.

![ESP32 ESP-WROOM-32 Main Microcontroller Board](./I2.png)

### 3. Joint Actuator — SG90 9g Micro Servo (`I3.png`)

Lightweight **9g SG90 micro servo motors** (paired with metal-gear/high-torque servos across load-bearing joints) actuate the 8 degrees of freedom across KAIRO's four legs, providing compact 3-pin PWM angular positioning for lifting and stepping gaits.

![SG90 9g Micro Servo Actuator](./I3.png)

### 4. Power System — 18650 14.8V 3200mAh Li-ion Battery Pack (`I4.png`)

An **elbotics 18650 14.8V 3200mAh** (`ELB-112/3200`, `16.8V` max charge, XT60 discharge + balance lead) rechargeable lithium-ion battery pack supplies regulated power (via buck regulation) for simultaneous multi-servo crawling loads and onboard ESP32 logic.

![18650 14.8V 3200mAh Lithium-Ion Rechargeable Battery Pack](./I4.png)

## Tech Stack & Skills

- **Microcontroller & Drivers:** ESP32 (`ESP-WROOM-32`), PCA9685 I2C PWM Servo Driver
- **Programming:** Embedded C / C++
- **Actuation & Sensing:** 8x Servo Motors (2 DOF per leg, SG90), Ultrasonic Distance Sensor
- **Power:** 18650 14.8V 3200mAh Li-ion Battery Pack + Buck Regulation
- **CAD & Manufacturing:** 3D CAD Design, 3D Printing (FDM Filament Prototyping), Hardware Integration
- **Robotics:** Motion Control, Quadruped Gait Generation & Locomotion Control

## Repository Structure

```text
KAIRO-8-DOF Custom-Robot/
├── K1.png             # KAIRO 8-DOF Quadruped system overview & hardware breakdown
├── I1.png             # Front view of custom 3D-printed 2-DOF leg & PCA9685 servo driver
├── I2.png             # ESP32 (ESP-WROOM-32) main microcontroller board
├── I3.png             # SG90 9g micro servo actuator
├── I4.png             # 18650 14.8V 3200mAh Li-ion rechargeable battery pack
└── README.md
```
