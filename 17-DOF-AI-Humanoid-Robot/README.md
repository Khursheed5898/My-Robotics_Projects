# 17-DOF AI Humanoid Robot — Robotics Meets Embedded AI

**Status:** Active Prototype (Basic movement & servo calibration achieved)  
**Author:** Khursheed Alam  

![17-DOF AI Humanoid Robot System Architecture](./I1.png)

*Figure (`I1.png`): End-to-end architecture of the **17-DOF AI Humanoid Robot** — combining Raspberry Pi 4 (8GB) AI voice processing, ESP32 servo motion execution, custom LED-to-LDR optical wireless command communication, I2S audio (`INMP441` + `MAX98357`), and regulated battery/buck power management.*

## Overview

An AI-powered **17-DOF (Degrees of Freedom) Humanoid Robot** integrating embedded real-time motion control, voice interaction, and a custom **optical signal communication link**. High-level speech processing and AI interaction run on a **Raspberry Pi 4 (8GB)**, which dispatches commands via modulated light pulses (onboard **LED → LDR**) to an **ESP32** controller driving **17 joint servos**.

> *"From light pulses to robotic movement — turning engineering concepts into working systems!"*

## Current Progress

- **Achieved:** Basic humanoid joint movement and 17-servo calibration.
- **In Progress:** Coordinated multi-joint humanoid locomotion (Inverse Kinematics) and autonomous conversational voice interaction.

## Key Hardware & Subsystem Breakdown

### 1. 17-DOF Joint Architecture, Servos & ESP32 Motion Controller (`I2.png`)

The humanoid mechanical frame integrates **17 degrees of freedom** (`ID: 1` through `ID: 17`) across the legs, hips, torso, shoulders, elbows, and head using **LFD-01M anti-blocking servos**. An onboard **ESP32** servo control board handles PWM/serial joint positioning, calibration offsets, and **180°** head-mounted ultrasonic obstacle sensing.

![17-DOF Joint Mapping, LFD-01M Servo, ESP32 Controller, and Ultrasonic Head](./I2.png)

### 2. AI & Speech Processing Unit — Raspberry Pi 4 Model B (8GB) (`I3.png`)

The **Raspberry Pi 4 Model B (8GB)** serves as the cognitive brain of the robot—running speech-to-text capture, AI response generation, and high-level behavioral logic while encoding motion directives into optical pulses for the ESP32 subsystem.

![Raspberry Pi 4 Model B 8GB Single-Board Computer](./I3.png)

### 3. I2S Voice Input & Audio Output Subsystem (`I4.png`)

For natural two-way human-robot voice interaction without analog noise:
- **INMP441 I2S MEMS Microphone (`YD-I2S-MIC-2`):** Captures clean digital speech input (`SD`, `SCK`, `WS`, `L/R`, `GND`, `3.3V`).
- **MAX98357 I2S Class-D Amplifier (`YD-I2S-AMP-2`):** Decodes digital I2S audio (`DIN`, `BCLK`, `LRC`, `SD`) to drive a compact **4Ω / 3W speaker** for clear voice responses.

![MAX98357 I2S Amplifier, 3W/4-Ohm Speaker, and INMP441 Microphone](./I4.png)

### 4. Custom Optical Communication & Power Management

- **Optical Command Link (`LED → LDR`):** Replaces conventional wired UART/serial cables between controllers with an optical light-pulse transmitter (onboard LED) and receiver (LDR) for isolated command signaling.
- **Battery & Buck Converters:** Multi-cell Li-ion battery pack stepped down through high-efficiency DC-DC buck converters to supply clean, isolated power rails for logic (`5V` / `3.3V`) and high-torque servo loads.

## Key Engineering Concepts

- **Inverse Kinematics (IK)** — Coordinating multi-joint angles across 17 DOF for balanced humanoid posture and motion.
- **Servo Calibration & Motion Control** — Zeroing, limit-guarding, and smooth trajectory execution on `LFD-01M` servos via ESP32.
- **Optical Signal Communication** — Custom `LED → LDR` light-pulse command encoding and decoding.
- **Embedded Systems & Hardware Integration** — Interfacing I2S audio peripherals, ultrasonic sensing, and distributed Pi + ESP32 compute.
- **Speech-to-Text & Voice Interaction** — Real-time voice capture (`INMP441`) and spoken AI output (`MAX98357` + `4Ω` speaker).
- **Power Management** — Buck converter voltage regulation and high-current servo rail isolation.

## Repository Structure

```text
17-DOF-AI-Humanoid-Robot/
├── I1.png             # Full 17-DOF AI Humanoid system architecture infographic
├── I2.png             # 17-DOF joint ID mapping, LFD-01M servo, ESP32 & ultrasonic sensor
├── I3.png             # Raspberry Pi 4 Model B (8GB) compute board
├── I4.png             # MAX98357 I2S amp, 4Ω/3W speaker & INMP441 microphone
├── 17 DOF.mp4         # Local prototype demonstration video (git-ignored > 50 MB)
└── README.md
```
