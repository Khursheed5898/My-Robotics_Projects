# LBVHMR — Laser-Based Non-Contact Vertical Height Measuring Robot

**Timeline:** 2023 *(Team Project)*  
**Event:** TechXplore — *"A Project Exhibition"* (School of Engineering, Babu Banarasi Das University, Lucknow)  
**Exhibition Date:** August 22, 2024  
**Author:** Khursheed Alam  

## Overview

**LBVHMR (Laser-Based Vertical Height Measuring Robot)** is an autonomous robotic prototype designed for non-contact vertical height estimation using laser distance sensing, ultrasonic/sensor integration, stepper/DC motor actuation, and Embedded C calibration algorithms. The project was showcased at **TechXplore** (Project #23) at **Babu Banarasi Das University** on **August 22, 2024**.

## Key Features

- **Non-Contact Height Measurement:** Uses a laser distance sensor (with ultrasonic sensor support on the tripod-mounted head) to accurately measure vertical height without physical contact.
- **Automated Actuation:** Integrates stepper and DC motor control for positioning and vertical scanning.
- **Sensor Calibration:** Implements Embedded C algorithms in Arduino IDE for laser sensor calibration and reliable height estimation.
- **Custom Mechatronics:** Built with 3D prototyping and a tripod-mounted mechatronic assembly for stable vertical sensing.

## Applications

- **Surveying:** Measuring the height of landforms, buildings, or infrastructure for mapping and surveying purposes.
- **Military Operations:** Supporting military units with accurate height and terrain data for tactical planning and operations.
- **Forestry:** Estimating tree height for forest inventory, management, and conservation.
- **Environmental Monitoring:** Tracking changes in glacier height and wave height.

## Team & Mentorship

- **Team Members:** Khursheed Alam, Utkarsh Tripathi, Aditya Kumar Raj, Abhiyanshu Kumar, Priyanshu Shukla
- **Mentor:** Divya Srivastava
- **Organizers & Faculty Acknowledgements:** Prof. (Dr.) Praveen Kumar Shukla (Dean, SOE, BBD University), Prof. (Dr.) S. C. Sharma (Pro Vice Chancellor, BBD University), and Harsh Dev

## Project Showcase & Certificates

### LBVHMR Hardware Prototype

Close-up of the tripod-mounted laser and ultrasonic sensing head with the microcontroller and wiring assembly.

![LBVHMR Tripod-Mounted Prototype](./images/I2.png)

### TechXplore Exhibition Booth (Project #23 — LBVHMR)

Exhibition stall featuring the LBVHMR prototype, connected laptop interface, and Project #23 display poster.

![TechXplore Project #23 Exhibition Booth](./images/I3.png)

### Team & Faculty Showcase at TechXplore

Showcasing the LBVHMR prototype at TechXplore with faculty member Dr. Harsh Dev and the project team.

![LBVHMR Showcase with Dr. Harsh Dev and Team](./images/I1.png)

![Project #23 Team at TechXplore Booth](./images/I4.jpg)

### Certificate of Participation — TechXplore (August 22, 2024)

- **Issued By:** School of Engineering, Babu Banarasi Das University, Lucknow
- **Recipient:** Khursheed Alam (`B.Tech CSE (Artificial Intelligence) - Third Year`, Roll No.: `1220439095`)
- **Event:** TechXplore *"A Project Exhibition"* (August 22, 2024)

![TechXplore Certificate of Participation](./images/C2.png)

### Certificate of Participation — LaserHacks 2025 (November 15–16, 2025)

- **Organised By:** SCRS Student Chapter at Lasell University, USA
- **Team:** Star Troopers (`Utkarsh Tripathi`, `Khursheed Alam`, `Raghib Imran Siddique`, `Kanhaiya Vishwakarma`, `Anish Jaiswal`)
- **Event:** LaserHacks 2025 (November 15–16, 2025, Lasell University, USA)

![LaserHacks 2025 Certificate of Participation](./images/C1.png)

## Hardware Components & Prototyping Details

### 1. Microcontroller Unit — Arduino UNO (`ATmega328P`)

The **Arduino UNO** serves as the central controller for LBVHMR. It triggers the **HC-SR04** ultrasonic sensor on digital pins (`D8` Trig, `D7` Echo) to measure horizontal base distance (`base`), communicates with the **MPU6050** IMU over hardware I2C (`A4` SDA, `A5` SCL at address `0x68`) to read tilt acceleration (`AcX`, `AcY`, `AcZ`), and computes vertical height via `base * tan(angleRadians)` before streaming results over USB Serial (`9600` baud).

![Arduino UNO Microcontroller Board](./images/I5.png)

### 2. Laser Optical Module (Non-Contact Target Alignment)

The **laser emitter and optical lens assembly** projects a focused red beam onto the target's top edge. While the operator aims the tripod-mounted head at the peak of the object, the laser spot provides precise visual alignment so the **MPU6050** records the exact elevation angle (`AngleY`) corresponding to the measured horizontal distance.

![Laser Optical Emitter and Lens Assembly](./images/I6.png)

### 3. Benchtop Calibration & Dual-Board Testing Setup

During development, sensors, indicator LEDs, and timing logic were validated on an **acrylic breadboard test rig** with dual Arduino boards. Sensor readings were tested against physical reference targets to verify echo timing, I2C register reads (`0x3B`), and angle-to-height calculations before mounting onto the tripod assembly.

![Benchtop Breadboard Testing and Sensor Calibration Rig](./images/I7.png)

### 4. Core Prototyping Hardware Kit

The electronics build uses an **Arduino UNO**, a **400-point solderless breadboard**, **jumper wires**, **220 Ω resistors**, **status LEDs**, and a **USB Type-B cable** for rapid circuit prototyping, firmware flashing, and real-time Serial Monitor debugging.

![Arduino UNO and Breadboard Prototyping Kit](./images/I8.png)

### 5. Status Indicator & Signal Verification Circuit

A **3-LED indicator stage (Red, Yellow, Green)** wired through current-limiting resistors to the Arduino UNO's digital outputs and `5V`/`GND` rails was used on the breadboard to visually verify measurement states, power stability, and threshold feedback during bench testing.

![Arduino UNO with Breadboard LED Status Circuit](./images/I9.png)

## Tech Stack & Skills

- **Programming & Firmware:** Embedded C, Arduino IDE
- **Robotics & Sensing:** Laser Distance Sensing, Laser Sensor Calibration, Ultrasonic Sensing, Autonomous Robotics
- **Hardware & Actuation:** Stepper Motors, DC Motors, Mechatronics
- **CAD & Prototyping:** 3D Prototyping

## Firmware / Source Code

- [code/lbvhmr_height_measurement.ino](./code/lbvhmr_height_measurement.ino) — Arduino sketch combining the **HC-SR04** ultrasonic sensor (base distance `base`) and **MPU6050** IMU (elevation angle `AngleY` via I2C `0x68`) with out-of-range and angle guards.
- [code/lbvhmr_calibrated_laser.ino](./code/lbvhmr_calibrated_laser.ino) *(from `oldLBVHMR`)* — Original Arduino sketch featuring the empirical `height + ((2.0 / 15) * height)` calibration offset.

## Suggested Repository Structure

```text
Laser-Based-Height-Measuring-Robot/
├── code/              # Arduino sketch (HC-SR04 + MPU6050 height calculation)
├── firmware/          # Embedded C / Arduino IDE source code & calibration routines
├── hardware/          # Wiring diagrams, schematics, and BOM
├── cad/               # 3D printable parts and mechanical assembly files
├── images/            # Exhibition photos and TechXplore certificate
├── docs/              # Calibration notes, demo media, and test results
└── README.md
```
