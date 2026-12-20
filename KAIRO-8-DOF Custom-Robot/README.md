# KAIRO-8 (STRIDE-8) — Custom 8-DOF Quadruped Robot

**Author:** Khursheed Alam  
**Status:** First stable crawl achieved  

> *"No pre-made kits. No downloaded STL files. Just a blank CAD workspace, raw filament, and a lot of math."*

![KAIRO-8 / STRIDE-8 8-DOF Quadruped Showcase](./STRIDE-8%20Quadruped%20Robotics%20Showcase.png)

## Overview

**KAIRO-8 (STRIDE-8)** is a custom **8-DOF quadruped robot** designed, 3D-printed, wired, and programmed 100% from scratch. Built without pre-made kits or downloaded STL models, the quadruped uses an **ESP32** controller, **8 servo motors** (2 DOF per leg), custom 3D-printed mechanical leg linkages, an onboard ultrasonic sensor, and rechargeable Li-ion battery power to achieve stable crawling locomotion.

## Key Features

- **100% Custom 3D-Printed Mechanics:** Designed from a blank CAD workspace and fabricated with raw filament for lightweight quadruped leg geometry.
- **8-DOF Quadruped Locomotion:** 4 legs × 2 servo-actuated joints per leg (`8 servos` total) executing coordinated crawling gaits in **Embedded C/C++**.
- **ESP32 Control & Sensing:** Powered by an **ESP32** main controller paired with a front-mounted **ultrasonic distance sensor**.
- **Onboard Li-ion Power:** Dual side-mounted 18650 Li-ion battery packs for untethered crawling operation.

## Hardware Prototype & First Crawl

![KAIRO-8 Custom 3D-Printed Quadruped Prototype](./Screenshot%202026-12-20%20155736.png)

*First stable crawl test of the custom-designed 3D-printed 8-DOF quadruped chassis with front ultrasonic module, side-mounted 18650 Li-ion cells, and 8 servo actuators.*

## Tech Stack & Skills

- **Microcontroller:** ESP32
- **Programming:** Embedded C / C++
- **Actuation & Sensing:** 8x Servo Motors (2 DOF per leg), Ultrasonic Distance Sensor
- **CAD & Manufacturing:** Custom 3D CAD Modeling, 3D Printing (FDM Filament Prototyping)
- **Robotics:** Quadruped Gait Generation & Locomotion Control

## Repository Structure

```text
KAIRO-8-DOF Custom-Robot/
├── STRIDE-8 Quadruped Robotics Showcase.png   # System overview & hardware breakdown
├── Screenshot 2026-12-20 155736.png           # Custom 3D-printed quadruped prototype & crawl milestone
└── README.md
```
