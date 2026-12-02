<div align="center">

  <img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/arduino/arduino-original.svg" width="64" alt="Arduino logo" />

  # Smart EV Charging Station

  ### Real-Time Occupancy & Energy Monitoring System

  An end-to-end IoT monitoring platform for EV charging bays. It combines Arduino-based IR occupancy sensing, INA219 electrical telemetry, a Python Flask serial bridge, automated diagnostics, and an interactive browser-based Virtual Arduino simulator.

  <p>
    <img src="https://img.shields.io/badge/Platform-Arduino%20Uno%20R3-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino Uno R3" />
    <img src="https://img.shields.io/badge/Backend-Python%20%7C%20Flask-3776AB?style=for-the-badge&logo=python&logoColor=white" alt="Python Flask" />
    <img src="https://img.shields.io/badge/Frontend-HTML5%20%7C%20Tailwind-E34F26?style=for-the-badge&logo=html5&logoColor=white" alt="HTML5 and Tailwind CSS" />
    <img src="https://img.shields.io/badge/Telemetry-INA219%20%2B%20IR-0EA5E9?style=for-the-badge" alt="INA219 and IR sensors" />
    <img src="https://img.shields.io/badge/Communication-Serial%20%7C%209600%20baud-64748B?style=for-the-badge" alt="Serial communication at 9600 baud" />
    <img src="https://img.shields.io/badge/Run%20Mode-Hardware%20%2B%20Simulator-8B5CF6?style=for-the-badge" alt="Hardware and simulator modes" />
  </p>
  

  <p>
    <a href="#overview">Overview</a> •
    <a href="#system-architecture">Architecture</a> •
    <a href="#features">Features</a> •
    <a href="#hardware-and-wiring">Hardware</a> •
    <a href="#technology-stack">Tech Stack</a> •
    <a href="#communication-protocol">Protocol</a> •
    <a href="#getting-started">Getting Started</a> •
    <a href="#troubleshooting">Troubleshooting</a>
  </p>

</div>

---

<div align="center">

## Team and Guidance

### Project Guide

**Dr. Umadevi V**  
Professor  
Department of Computer Science and Engineering  
B.M.S. College of Engineering

### Team Members

| Name | USN |
| :---: | :---: |
| Rishi Kumar Chourasia | `1BF24CS253` |
| Riya Ann Mathews | `1BF24CS254` |
| Saanvi Jaiswal | `1BF24CS260` |
| Sagarmatha Khatri | `1BF24CS261` |

</div>

## Overview

The **Smart EV Charging Station** is a miniature IoT-based monitoring system designed to demonstrate how an EV charging facility can monitor bay occupancy and electrical parameters in real time.

The system uses IR sensors to detect whether charging bays are occupied and an INA219 sensor to measure electrical parameters from a simulated charging load. An Arduino Uno collects sensor readings and transmits telemetry over serial communication. A Python Flask application receives and processes the data, making it available to a browser-based dashboard.

A built-in **Virtual Arduino mode** allows the dashboard to be explored without the physical hardware connected.

### What it does

- Detects charging-bay occupancy using IR sensors.
- Measures voltage, current, and power using the INA219 sensor.
- Sends sensor readings from the Arduino to the Python backend over serial.
- Displays live station information through a browser dashboard.
- Provides a virtual simulation mode for testing without hardware.
- Includes automated diagnostics to help identify system or sensor issues.

---

## System Architecture

The project is divided into three main layers:

```text
┌───────────────────────────────────────────────┐
│                 PHYSICAL LAYER                │
│                                               │
│   IR Occupancy Sensors       INA219 Sensor    │
│           │                       │           │
│           └───────────┬───────────┘           │
│                       ▼                       │
│                 Arduino Uno R3               │
│             Sensor Reading + JSON             │
└───────────────────────┬───────────────────────┘
                        │
                 USB Serial (9600)
                        │
                        ▼
┌───────────────────────────────────────────────┐
│                APPLICATION LAYER              │
│                                               │
│              Python Flask Server              │
│                                               │
│       Background Serial Listener              │
│       Data Parsing and Processing             │
│       HTTP API for Dashboard                  │
└───────────────────────┬───────────────────────┘
                        │
                    HTTP / API
                        │
                        ▼
┌───────────────────────────────────────────────┐
│                PRESENTATION LAYER             │
│                                               │
│                Browser Dashboard              │
│                                               │
│       Live Occupancy and Energy Data          │
│       Canvas-Based Waveform                   │
│       Virtual Arduino Simulator               │
└───────────────────────────────────────────────┘
```

### Data flow

1. IR sensors detect the occupancy state of the charging bays.
2. The INA219 sensor measures electrical parameters from the connected test load.
3. The Arduino reads the sensors and prepares telemetry data.
4. The Arduino transmits the data through USB serial communication at **9600 baud**.
5. The Flask backend listens for incoming serial data in a background thread.
6. The dashboard retrieves the processed information and presents it visually.

---

## Features

### Real-time monitoring

- Live charging-bay occupancy status.
- Electrical telemetry from the INA219 sensor.
- Browser-based monitoring interface.
- Visual representation of changing electrical readings.

### Hardware integration

- Arduino Uno R3 as the central controller.
- IR sensors for occupancy detection.
- INA219 for voltage, current, and power monitoring.
- Serial communication between the Arduino and backend.

### Backend processing

- Flask-based Python server.
- Background serial listener using PySerial.
- Continuous reception and processing of Arduino data.
- HTTP endpoints for communication with the frontend.

### Virtual Arduino simulator

- Explore the dashboard without a physical Arduino.
- Simulate sensor and station activity in the browser.
- Useful for demonstrations, UI testing, and development.

### Diagnostics

- Automated checks for monitoring system status.
- Helps identify potential communication or sensor issues.

---

## Hardware and Wiring

### Required components

| Component | Purpose |
|---|---|
| Arduino Uno R3 | Main microcontroller |
| IR sensor(s) | Detect charging-bay occupancy |
| INA219 sensor | Measure voltage, current, and power |
| Simulated electrical load | Represents the EV charging load |
| USB cable | Arduino-to-computer serial connection |
| Breadboard and jumper wires | Circuit connections |

> **Wiring note:** Connect the INA219 to the Arduino's I²C interface and connect the IR sensor outputs to the digital pins configured in the firmware. Use the pin assignments in `ev_station.ino` as the source of truth. Do not assume pin numbers from this overview.

### Important safety note

This is a miniature monitoring prototype. Use a safe, low-voltage simulated load for demonstrations. Do not connect the prototype directly to mains electricity or an actual EV charging circuit.

---

## Technology Stack

| Layer | Technology | Responsibility |
|---|---|---|
| Microcontroller | Arduino Uno R3 | Sensor acquisition and telemetry |
| Firmware | Arduino C/C++ | IR sensing, INA219 readings, serial output |
| Sensor interface | I²C | INA219 communication |
| Device communication | USB Serial | Transfers telemetry to the backend |
| Backend | Python, Flask | Receives and serves station data |
| Serial interface | PySerial | Reads Arduino serial output |
| Frontend | HTML5, Tailwind CSS, JavaScript | Dashboard and simulator |
| Visualization | HTML Canvas | Live waveform rendering |

---

## Repository Structure

```text
Smart-EV-Charging-Station/
│
├── hardware.ino     # Arduino Uno R3 firmware
├── app.py             # Flask server and background PySerial listener
├── index.html         # Dashboard and Virtual Arduino simulator
└── readme.md          # Project documentation
```

### File responsibilities

- **`ev_station.ino`** — Reads IR occupancy sensors and INA219 measurements, controls indicators, and transmits telemetry over serial.
- **`app.py`** — Runs the Flask application and a background serial listener that receives data from the Arduino.
- **`index.html`** — Contains the browser dashboard, live waveform visualization, and Virtual Arduino simulator.
- **`README.md`** — Documents the system, setup, and usage.

---

## Communication Protocol

The Arduino and Python backend communicate over a USB serial connection.

| Setting | Value |
|---|---|
| Interface | USB Serial |
| Baud rate | 9600 |
| Data format | JSON |
| Receiver | Python / PySerial |

The Arduino firmware is responsible for transmitting telemetry, while the Python backend listens for incoming serial messages and parses the data.

> **Protocol compatibility:** Keep the JSON fields emitted by `ev_station.ino` consistent with the fields expected by `app.py`. If you modify the telemetry structure in one file, update the other accordingly.

---

## Getting Started

### 1. Clone the repository

```bash
git clone <repository-url>
cd Smart-EV-Charging-Station
```

Replace `<repository-url>` with the URL of your Git repository.

### 2. Set up the Python environment

Create and activate a virtual environment:

**Windows**

```bash
python -m venv .venv
.venv\Scripts\activate
```

**macOS / Linux**

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the backend dependencies:

```bash
pip install flask pyserial
```

If the project includes a `requirements.txt`, install dependencies with:

```bash
pip install -r requirements.txt
```

### 3. Upload the Arduino firmware

1. Open `ev_station.ino` in the Arduino IDE.
2. Connect the Arduino Uno R3 to your computer.
3. Select **Arduino Uno** under **Tools → Board**.
4. Select the correct serial port under **Tools → Port**.
5. Upload the firmware.

### 4. Configure the serial port

Make sure `app.py` uses the serial port assigned to your Arduino.

Common examples:

| Operating system | Example port |
|---|---|
| Windows | `COM3`, `COM4`, etc. |
| macOS | `/dev/cu.usbmodem...` |
| Linux | `/dev/ttyACM0` or `/dev/ttyUSB0` |

The exact port depends on your computer. Check the Arduino IDE's **Tools → Port** menu.

**Important:** Close the Arduino IDE Serial Monitor before starting the Flask backend. A serial port generally cannot be used by two applications at the same time.

### 5. Start the backend

```bash
python app.py
```

Once the Flask server starts, open the local address printed in your terminal.

### 6. Open the dashboard

Open `index.html` in a browser, or use the frontend-serving method configured by your application.

If the dashboard communicates with Flask through HTTP, ensure that the backend is running and that the frontend is configured to use the correct backend address.

---

## Operating Modes

| Mode | Description | Hardware required |
|---|---|---|
| Hardware mode | Receives live telemetry from the Arduino | Yes |
| Virtual mode | Simulates station activity in the browser | No |

Use **Hardware mode** when the Arduino and sensors are connected. Use **Virtual mode** for demonstrations or frontend development when the physical setup is unavailable.

---

## Troubleshooting

| Problem | Possible cause | What to check |
|---|---|---|
| Backend cannot open serial port | Incorrect port or port already in use | Verify the port and close the Serial Monitor |
| No live readings | Arduino is disconnected or firmware is not running | Check USB connection and firmware upload |
| Garbled serial data | Baud-rate mismatch | Confirm both sides use `9600` baud |
| INA219 readings are missing | Wiring or I²C issue | Check power, ground, SDA, and SCL connections |
| IR occupancy is incorrect | Sensor alignment or output logic | Check sensor placement and firmware logic |
| Dashboard cannot reach backend | Flask server or API address issue | Confirm the server is running and frontend configuration is correct |
| Virtual mode does not work | Frontend script or browser issue | Check the browser console for JavaScript errors |

---

## Future Improvements

Potential extensions for the prototype include:

- Multi-bay expansion with centralized station monitoring.
- Historical energy consumption and occupancy analytics.
- Persistent storage for station telemetry.
- Alerts for abnormal electrical readings.
- Remote monitoring over a network.
- Raspberry Pi deployment for standalone operation.

---

## Project Scope and Disclaimer

This project is an academic prototype demonstrating IoT-based occupancy detection and electrical monitoring for EV charging stations. It uses a simulated charging load and is not intended to control, certify, or provide safety protection for a commercial EV charging installation.

---

<div align="center">

  **Smart EV Charging Station**

  *Real-Time Occupancy & Energy Monitoring System*

  Built with Arduino • Python • Flask • HTML5

</div>
