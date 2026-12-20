# 17-DOF AI Humanoid Robot — Embedded AI & Robotics

**Timeline:** Jan 2026 – Mar 2026  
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

## Tech Stack

- **Compute & Microcontrollers:** Raspberry Pi 4 (8GB), ESP32
- **Programming:** Python, Embedded C/C++
- **Actuation & Audio/Optical Hardware:** 17 Servo Motors (`LFD-01M`), `INMP441` I2S Microphone, `MAX98357` I2S Amplifier (`4Ω / 3W` Speaker), LED, LDR, Ultrasonic Sensor, Battery & Buck Converters
- **Robotics & Communication:** Optical Communication (`LED → LDR`), Inverse Kinematics, Servo Calibration, Speech-to-Text & Voice Interaction

## Firmware & Source Code Modules

Organized by working subsystem (integrated from `UtkarshTripathiCv2` repositories):

1. **[`servo-calibration-and-motion-control/`](./servo-calibration-and-motion-control/)** *(from `Humanoid17DOF`)*
   - [`balanced.ino`](./servo-calibration-and-motion-control/balanced.ino) — **Humanoid Master Control v4.6**: 17-DOF (`16x PCA9685` + `HEAD_PIN 13` via `ESP32Servo`) Wi-Fi AP dashboard & balanced stand calibration.
   - [`humanoidtodaylast.ino`](./servo-calibration-and-motion-control/humanoidtodaylast.ino) — Smooth 16-channel `PCA9685` servo web dashboard (`Reset 90°`, `Self Balance`, `Wave` sequences).
   - [`humanoiddashboardv1.ino`](./servo-calibration-and-motion-control/humanoiddashboardv1.ino) — Initial ESP32 + PCA9685 servo slider control web UI.
   - [`servo0to180.ino`](./servo-calibration-and-motion-control/servo0to180.ino) — Full `0°–180°` PCA9685 servo sweep calibration test.
   - [`allservo90.py`](./servo-calibration-and-motion-control/allservo90.py) — Python (`adafruit_servokit`) script to center all 16 channels to `90°`.

2. **[`voice-ai-and-motion-routines/`](./voice-ai-and-motion-routines/)** *(from `HUMANOIDROBOT`)*
   - [`voicerpi side only.py`](./voice-ai-and-motion-routines/voicerpi%20side%20only.py) — Raspberry Pi speech-recognition controller (`"Hey Pinky"` wake word) driving GPIO `23` (Pushups LED) and GPIO `24` (Exercise LED) for optical signaling.
   - [`WORKINGPUSHUP.ino`](./voice-ai-and-motion-routines/WORKINGPUSHUP.ino) — ESP32 `PCA9685` humanoid routine controller (`Stand`, `Hands Front`, `Hands Up`, `Pushups`, `Exercise` loops + live sliders).
   - [`MAX98357.INO`](./voice-ai-and-motion-routines/MAX98357.INO) & [`hello.ino`](./voice-ai-and-motion-routines/hello.ino) — ESP32 `MAX98357` I2S amplifier (`BCLK=26`, `LRC=25`, `DOUT=22`) melody and flash WAV playback.
   - [`README.md`](./voice-ai-and-motion-routines/README.md) — Raspberry Pi `voicebot.service` systemd auto-start guide.

3. **[`i2s-audio-and-speech-recognition/`](./i2s-audio-and-speech-recognition/)** *(from `inmpsensor` & `maxaudio8ohm`)*
   - [`workingledvoice.ino`](./i2s-audio-and-speech-recognition/workingledvoice.ino) — Dual-I2S ESP32 sketch (`INMP441` mic on `I2S_NUM_0` + `MAX98357` speaker on `I2S_NUM_1`) streaming PCM audio over TCP (`port 5005`) and toggling LED/voice replies.
   - [`twinpyside.py`](./i2s-audio-and-speech-recognition/twinpyside.py) — Offline **Vosk** (`vosk-model-small-en-us-0.15`) speech-to-text TCP receiver.
   - [`allmicspeak.ino`](./i2s-audio-and-speech-recognition/allmicspeak.ino), [`microphone.ino`](./i2s-audio-and-speech-recognition/microphone.ino), and [`max98357_sine_test.ino`](./i2s-audio-and-speech-recognition/max98357_sine_test.ino) — I2S microphone & amplifier hardware test sketches.

## Repository Structure

```text
17-DOF-AI-Humanoid-Robot/
├── servo-calibration-and-motion-control/   # 17-DOF PCA9685 calibration, balance & sweep code
├── voice-ai-and-motion-routines/           # RPi voice-to-LED optical TX, pushup/exercise routines & MAX98357 audio
├── i2s-audio-and-speech-recognition/       # INMP441 + MAX98357 I2S TCP audio & offline Vosk STT
├── I1.png                                  # Full 17-DOF AI Humanoid system architecture infographic
├── I2.png                                  # 17-DOF joint ID mapping, LFD-01M servo, ESP32 & ultrasonic sensor
├── I3.png                                  # Raspberry Pi 4 Model B (8GB) compute board
├── I4.png                                  # MAX98357 I2S amp, 4Ω/3W speaker & INMP441 microphone
├── 17 DOF.mp4                              # Local prototype demonstration video (git-ignored > 50 MB)
└── README.md
```
