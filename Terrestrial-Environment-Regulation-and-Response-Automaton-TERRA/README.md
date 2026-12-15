# T.E.R.R.A. — Terrestrial Environment Regulation & Response Automaton

**Team:** Star Troopers (Babu Banarasi Das University, Lucknow)  
**Timeline:** Apr 2025 – Oct 2025  
**Author / Contributor:** Khursheed Alam  

## Overview

**T.E.R.R.A. (Terrestrial Environment Regulation & Response Automaton)** is an AI-powered, low-cost autonomous agricultural rover and automated vision-data pipeline designed to serve as a farmer's 24/7 "eyes and hands" in the field.

To tackle both crop loss (up to 40% lost annually to pests and diseases) and the AI data preparation bottleneck (~80% of project time spent on manual annotation), T.E.R.R.A. is structured into two phases:

1. **Phase 1 — The Core Intelligence (Completed):** An automated dataset conversion/consolidation pipeline (`Pascal VOC XML` to `YOLO TXT` + unified `master.yaml`), a Human-in-the-Loop (HITL) **Streamlit** annotation web app, and a single unified **YOLOv8n** model trained across **80+ classes** (plant diseases, pests, cattle, intruders, fire, and navigation tags) achieving **65–70% mAP** while staying lightweight enough for edge deployment on Raspberry Pi.
2. **Phase 2 — The Autonomous Body (Hardware & Embedded Response):** A closed-loop autonomous agricultural rover (Raspberry Pi 5, AI camera, ESP32, Arduino/ESP8266 sensor node) utilizing vision-based **AprilTag** navigation (~45% cheaper than LiDAR), bio-mimetic spiked wheels for passive soil aeration, and context-aware actuators for targeted spraying, cattle deterrence, precision irrigation, and instant Telegram alerts.

## Key Features & Innovations

- **Automated Data Engine & HITL App:** Python scripts convert and merge 4 multi-source datasets into a unified `master.yaml`, paired with a **Streamlit** Human-in-the-Loop verification interface that cuts manual annotation time by **10–20x**.
- **Unified Edge AI Model (`YOLOv8n`):** Detects **80+ agricultural and safety classes** simultaneously in one lightweight model (65–70% mAP) suitable for Raspberry Pi edge inference.
- **Vision-Based AprilTag Navigation:** Replaces expensive LiDAR/GPS hardware with a low-cost camera + **AprilTag** marker system (~45% navigation cost reduction).
- **Closed-Loop Autonomous Response:**
  - **Disease / Pest Detection:** Targeted atomizer delivers precise micro-dose spraying instead of broad chemical application.
  - **Cattle / Wildlife Intrusion:** Audio deterrent (e.g., dog bark) scares animals away from crops.
  - **Fire / Intruder Hazard:** Instant critical alert sent to the farmer's phone via **Telegram Bot API**.
  - **Environmental & Farm Safety Sensing:** Integrates **Soil Moisture**, **DHT11/22** temperature/humidity, **MQ Gas**, and **PIR** motion sensors with relay-driven water pump and alarm actuators.
- **Bio-Mimetic Spiked Wheels:** Passively aerates soil as the rover traverses the field to improve soil health.

## Unified Dataset Summary (`YOLOv8n`)

| Dataset Split | Images | Classes | mAP |
| :--- | :--- | :--- | :--- |
| Dataset 1 | 50,000 | 80+ | 65% |
| Dataset 2 | 200,000 | 40+ | 55% |
| Dataset 3 | 50,000 | 30+ | 45% |
| Dataset 4 | 40,000 | 30+ | 54% |

## Team — Star Troopers (Babu Banarasi Das University)

- **Utkarsh Tripathi** — Team Leader (Ideation & Model Training)
- **Khursheed Alam** — Model Training & Embedded Systems
- **Raghib Imran Siddique** — Website Design
- **Kanhaiya Vishwakarma** — Data Collection

## Tech Stack & Skills

- **AI, Computer Vision & Data Pipeline:** Python, YOLOv8n, OpenCV, Pascal VOC-to-YOLO Conversion, Streamlit (HITL Annotation & Detection Showcase)
- **Edge Compute & Navigation:** Raspberry Pi 5, AI Camera, AprilTag Visual Navigation
- **Microcontrollers & Embedded IoT:** ESP32, Arduino, ESP8266 (NodeMCU), Embedded C, Closed-Loop Control, Telegram Bot API
- **Sensors & Actuators:** Soil Moisture Sensor, DHT11/22, MQ Gas Sensor, PIR Motion Sensor, Relay Module, Targeted Atomizer / Water Pump, Audio Deterrent

## Suggested Repository Structure

```text
Terrestrial-Environment-Regulation-and-Response-Automaton-TERRA/
├── pipeline/          # Pascal VOC -> YOLO TXT scripts & master.yaml consolidation
├── webapp/            # Streamlit Human-in-the-Loop annotation & detection showcase
├── firmware/          # Raspberry Pi / ESP32 / Arduino Embedded C & Python control code
├── hardware/          # Rover schematics, relay wiring diagrams, and sensor pinouts
├── docs/              # Presentations, calibration tables, and field test logs
└── README.md
```
