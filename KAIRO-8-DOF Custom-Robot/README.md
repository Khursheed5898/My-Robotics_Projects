# KAIRO — Custom 8-DOF Quadruped Robot

**Timeline:** Sep 2026 – Oct 2026  
**Author:** Khursheed Alam  
**Status:** First stable crawl achieved  

> *"No pre-made kits. No downloaded STL files. Just a blank CAD workspace, raw filament, and a lot of math."*

![KAIRO 8-DOF Quadruped Robot Showcase](./K1.png)

## Overview

**KAIRO** is a custom **8-DOF quadruped robot** designed, 3D-printed, wired, and programmed 100% from scratch. Built without pre-made kits or downloaded STL models, the quadruped uses an **ESP32** controller, **8 servo motors** (2 DOF per leg), custom 3D-printed mechanical leg linkages, an onboard ultrasonic sensor, and rechargeable Li-ion battery power to achieve stable crawling locomotion.

## Key Features

- **100% Custom 3D-Printed Mechanics:** Designed from a blank CAD workspace and fabricated with raw filament for lightweight quadruped leg geometry.
- **8-DOF Quadruped Locomotion & Motion Control:** 4 legs × 2 servo-actuated joints per leg (`8 servos` total) programmed and calibrated for coordinated leg movements and initial stable crawling in **Embedded C/C++** through iterative mechanical prototyping.
- **ESP32 Control & Sensing:** Powered by an **ESP32** main controller paired with a front-mounted **ultrasonic distance sensor**.
- **Onboard Li-ion Power:** Dual side-mounted 18650 Li-ion battery packs for untethered crawling operation.

## Tech Stack & Skills

- **Microcontroller:** ESP32
- **Programming:** Embedded C / C++
- **Actuation & Sensing:** 8x Servo Motors (2 DOF per leg), Ultrasonic Distance Sensor
- **CAD & Manufacturing:** 3D CAD Design, 3D Printing (FDM Filament Prototyping), Hardware Integration
- **Robotics:** Motion Control, Quadruped Gait Generation & Locomotion Control

## Repository Structure

```text
KAIRO-8-DOF Custom-Robot/
├── K1.png             # KAIRO 8-DOF Quadruped system overview & hardware breakdown
└── README.md
```
