# T.E.R.R.A. — Terrestrial Environment Regulation & Response Automaton

**Team:** Star Troopers (Babu Banarasi Das University, Lucknow)  
**Timeline:** Apr 2025 – May 2025 *(Smart Precision Agriculture & Autonomous Farm Safety Node)* | Extended through Oct 2025 *(T.E.R.R.A. AI Core)*  
**Author / Contributor:** Khursheed Alam  

![T.E.R.R.A. System Overview Infographic](./A0.png)

*Figure (`A0.png`): End-to-end overview of **T.E.R.R.A.** — Phase 1 Completed AI Core (4 datasets, 80+ classes, automated data pipeline, Streamlit HITL app, and unified `YOLOv8n` model) alongside Phase 2 Autonomous Rover Development (AI Camera, Raspberry Pi 5, ESP32, AprilTag navigation, precision atomizer, and Telegram alerts across Disease, Pest, Cattle, Fire, and Intruder detection classes).*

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
  - **Environmental & Farm Safety Sensing:** Multi-sensor **Arduino / ESP8266** control node integrating **Soil Moisture**, **DHT11/22** temperature/humidity, **MQ Gas**, and **PIR** motion sensors with closed-loop threshold automation for relay-driven water pump precision irrigation and real-time intrusion/gas-hazard alarm actuators.
- **Bio-Mimetic Spiked Wheels:** Passively aerates soil as the rover traverses the field to improve soil health.

## Unified Dataset Summary (`YOLOv8n`)

| Dataset Split | Images | Classes | mAP |
| :--- | :--- | :--- | :--- |
| Dataset 1 | 50,000 | 80+ | 65% |
| Dataset 2 | 200,000 | 40+ | 55% |
| Dataset 3 | 50,000 | 30+ | 45% |
| Dataset 4 | 40,000 | 30+ | 54% |

## System Architecture & Visual Showcase (`A1` – `A8`)

### 1. Closed-Loop Rover Functionalities (`A1.png`)

The rover integrates four synchronized subsystems in a closed-loop field workflow:
1. **Sense (Soil & Weather):** Bio-mimetic spiked wheels passively aerate soil while onboard sensors monitor moisture, humidity, and temperature in real time.
2. **Navigate & Power:** Vision-based **AprilTag** markers and field signs guide autonomous battery-powered traversal.
3. **AI Disease Detection:** Identifies plant diseases on leaves, marks the affected crop area, and notifies the farmer.
4. **Threat Detection & Response:** Plays an audio deterrent when cattle/intruders are detected and triggers emergency IoT phone alerts upon detecting fire or smoke.

![T.E.R.R.A. Rover Functionalities Diagram](./A1.png)

### 2. Automatic Data Labelling — YOLO Annotation Assistant (`A2.png`)

To eliminate the ~80% manual data-preparation bottleneck, the **YOLO Annotation Assistant** (built with Streamlit) supports both **Image Upload** and **Live Video** ingestion. Using a trained YOLO weights file (e.g., `dog.pt`), it automatically generates YOLO-format bounding-box labels across uploaded batches (e.g., `279` collected items in `my_dataset`) and packages them into a downloadable `.zip` archive ready for training.

![YOLO Annotation Assistant Streamlit Web App](./A2.png)

### 3. Real-Time Disease Detection & HITL Showcase (`A3.png`)

The Streamlit detection showcase runs live inference over crop leaf imagery, displaying bounding boxes, predicted classes, and confidence scores (such as `Tomato Septoria leaf spot 0.53`, `Tomato mold leaf 0.70` / `0.66` / `0.59`, and `Tomato leaf mosaic virus 0.54`). Verified predictions are collected directly into the active dataset (`Prepare & Download Dataset`) for rapid Human-in-the-Loop (HITL) dataset curation.

![Streamlit Disease Detection and Dataset Showcase](./A3.png)

### 4. Autonomous Agricultural Rover Concept (`A4.png`)

Concept view of the 4-wheeled **T.E.R.R.A.** field rover operating autonomously between crop rows. Its elevated, articulated camera mast provides an unobstructed overhead view for continuous crop health scouting, threat surveillance, and row-following navigation.

![T.E.R.R.A. Autonomous Agricultural Rover Field Concept](./A4.png)

### 5. Edge AI Compute Unit — Raspberry Pi 5 (`A5.png`)

The **Raspberry Pi 5** (`Broadcom BCM2712`, dual MIPI `CAM/DISP` interfaces, PCIe, USB 3.0, Gigabit Ethernet, and 40-pin GPIO) acts as the onboard "AI brain," executing lightweight `YOLOv8n` object detection, AprilTag pose estimation, and autonomous decision logic in real time.

![Raspberry Pi 5 Edge AI Compute Board](./A5.png)

### 6. Embedded Control & IoT Node — ESP32 (`A6.png`)

The **ESP32** Wi-Fi + Bluetooth microcontroller (`CP2102` USB-UART, 30-pin GPIO) bridges AI decisions to physical rover actions—driving motors, triggering the relay-controlled precision atomizer and audio deterrent, reading environmental sensors, and pushing critical **Telegram Bot** alerts over Wi-Fi.

![ESP32 Wi-Fi and Bluetooth Microcontroller Board](./A6.png)

### 7. Vision Sensor — Raspberry Pi AI Camera (`A7.png`)

The **Raspberry Pi AI Camera** (`MU2416` / Sony IMX500) connects directly to the Raspberry Pi 5's CSI port to capture high-clarity crop leaf, pest, hazard, and fiducial-marker frames for on-device computer vision and AprilTag localization.

![Raspberry Pi AI Camera Module](./A7.png)

### 8. Low-Cost Visual Navigation — AprilTag Fiducial Markers (`A8.png`)

Printed 2D **AprilTag** fiducial markers placed along crop rows form a vision-based "smart road." The rover's camera detects tag IDs and estimates 6-DoF relative position and orientation, cutting navigation hardware costs by **~45%** compared to LiDAR or RTK-GPS setups.

![AprilTag Fiducial Markers for Rover Navigation](./A8.png)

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

## Integrated Source Code & Modules

Organized by working role from the team's Phase 1 repositories alongside bundled `YOLOv8n` weights (`dog.pt`), `requirements.txt`, and Pascal VOC-to-YOLO utilities:

- **[`data-engineering-pipeline/pascal-voc-to-yolo-converter/`](./data-engineering-pipeline/pascal-voc-to-yolo-converter/)** *(from `XMLtoYOLOformat`)* — Pascal VOC `.xml` to YOLO `.txt` annotation converter (`convert.py`) and train/val splitter (`split_data.py`).
- **[`data-engineering-pipeline/dataset-consolidation-and-remapping/`](./data-engineering-pipeline/dataset-consolidation-and-remapping/)** *(from `Project-D.O.G`)* — Multi-dataset merging and unified class remapping into `master.yaml` (`combiningalldatasetfinalworking.py`, `extractallclassesfromyaml.py`, `sortingclass.py`, `classimgcounting.py`, and `YOLOv8n` metrics in `accu65numbers.txt`).
- **[`data-engineering-pipeline/dataset-filtering-and-balancing/`](./data-engineering-pipeline/dataset-filtering-and-balancing/)** *(from `datasetshowcaseDETECTION`)* — Class filtering, undersampling/oversampling (`SORTINGFROMSIZE400MIN5000MAX.py`, `TRIMMINGCLASSSIZE9000.py`), `train`/`valid`/`test` splitting (`forsplittingintraintestvalid.py`), and `data.yaml` generation (`makingdatayaml.py`).
- **[`streamlit-apps/hitl-auto-annotation-app/`](./streamlit-apps/hitl-auto-annotation-app/)** *(from `annotateedit`, `automaticannotationvscode`, `AUTOMATICANNOTATE`)* — Streamlit Human-in-the-Loop YOLO auto-labelling assistants (`annotateme.py`, `workingautomaticannotatinonfinal.py`, `iamannotating.py`) and CLI auto-annotator (`automaticannotationpart1.py`).
- **[`streamlit-apps/crop-detection-showcase-app/`](./streamlit-apps/crop-detection-showcase-app/)** *(from `Project-D.O.G`, `DOGstreamlit`)* — Streamlit detection showcase apps with live WebRTC, treatment recommendations, and PDF analysis reports (`milestone1STREAMLIT.PY`, `detected.py`), powered by [`streamlit-apps/models/dog.pt`](./streamlit-apps/models/dog.pt).
- **[`embedded-sensor-and-alert-node/`](./embedded-sensor-and-alert-node/)** *(from `soilmoisturesensor`, `telgrambotalert.ino`)* — ESP32 agricultural & safety node sketches for **MQ-2 Gas** (`gas.ino`), calibrated **Soil Moisture %** (`soilmoisture.ino`, `updatedmoisture.ino`), and **Telegram Bot** Wi-Fi hazard alerts (`telegram.ino`).
- **Training Results Archive:** [Google Drive Results Folder](https://drive.google.com/drive/folders/1iLEItBIu8THbGV86q9entTjgaZyWAQDi?usp=sharing) *(from `T.E.R.R.Aresultsimages`)*.

## Repository Structure

```text
Terrestrial-Environment-Regulation-and-Response-Automaton-TERRA/
├── data-engineering-pipeline/
│   ├── pascal-voc-to-yolo-converter/         # XML -> YOLO TXT conversion & splitting
│   ├── dataset-consolidation-and-remapping/  # Multi-dataset merge & master.yaml remapping
│   └── dataset-filtering-and-balancing/      # Class filtering, balancing & train/val/test splitters
├── streamlit-apps/
│   ├── hitl-auto-annotation-app/             # Streamlit & CLI HITL YOLO auto-annotation tools
│   ├── crop-detection-showcase-app/          # Streamlit detection & PDF report showcase apps
│   ├── models/                               # Bundled YOLOv8n weights (dog.pt)
│   └── requirements.txt
├── embedded-sensor-and-alert-node/           # ESP32 MQ-2 gas, soil moisture & Telegram Bot alert sketches
├── A0.png – A8.png                           # System infographics, UI & hardware visuals
└── README.md
```
