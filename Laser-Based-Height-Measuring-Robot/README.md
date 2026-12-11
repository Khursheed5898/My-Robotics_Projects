# LBVHMR — Laser-Based Non-Contact Vertical Height Measuring Robot

**Timeline:** 2023 – Aug 2024 (Team Project | LinkedIn Demo)  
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

## Tech Stack & Skills

- **Programming & Firmware:** Embedded C, Arduino IDE
- **Robotics & Sensing:** Laser Distance Sensing, Laser Sensor Calibration, Ultrasonic Sensing, Autonomous Robotics
- **Hardware & Actuation:** Stepper Motors, DC Motors, Mechatronics
- **CAD & Prototyping:** 3D Prototyping

## Firmware / Source Code

- [code/lbvhmr_height_measurement.ino](./code/lbvhmr_height_measurement.ino) — Arduino sketch combining the **HC-SR04** ultrasonic sensor (base distance `base`) and **MPU6050** IMU (elevation angle `AngleY` via I2C `0x68`) to compute vertical height using `height = base * tan(angleRadians)`.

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
