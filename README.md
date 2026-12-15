# RakshakNet — Off-Grid LoRa/GPS Emergency Communication & Disaster Response System

![Hardware](https://img.shields.io/badge/Hardware-Arduino_UNO_%7C_Mega_2560-00979D?style=flat-square&logo=arduino&logoColor=white)
![RF](https://img.shields.io/badge/RF-LoRa_SX1278_433MHz-orange?style=flat-square)
![GPS](https://img.shields.io/badge/GPS-NEO--M8N-blue?style=flat-square)
![Backend](https://img.shields.io/badge/Backend-FastAPI_%7C_WebSockets-009688?style=flat-square&logo=fastapi&logoColor=white)
![Frontend](https://img.shields.io/badge/Frontend-React_19_%7C_Leaflet-61DAFB?style=flat-square&logo=react&logoColor=black)

**RakshakNet** is an infrastructure-independent emergency distress communication and command platform built for disaster zones where cellular and internet networks fail. Field nodes acquire live GPS coordinates via a ** NEO-M8N** receiver and transmit validated distress packets over **433 MHz LoRa (SX1278)** to a dual-SPI **Arduino Mega 2560** gateway with an onboard **ST7735 TFT** display. A Python serial bridge streams incoming alerts into a **FastAPI + WebSocket** backend and a live **React + Leaflet** rescue coordination dashboard.

---

## Live Hardware-to-Dashboard Demo (1 Min)

[![Watch RakshakNet Live Demo](https://img.youtube.com/vi/oEmnjpMjvpI/hqdefault.jpg)](http://www.youtube.com/watch?v=oEmnjpMjvpI)

> Click the thumbnail above to watch the 60-second end-to-end demonstration of the Arduino UNO transmitter, 433 MHz LoRa link, Mega 2560 gateway, and live dispatch dashboard.

## System Architecture

```mermaid
flowchart LR
    subgraph TX["Field Transmitter Node (Arduino UNO)"]
        BTN["4x Alert Triggers<br/>SOS / MEDICAL / FOOD / WATER"]
        GPS[" NEO-M8N GPS<br/>UART 9600 baud"]
        UNO["ATmega328P MCU<br/>GPS-Lock Guard + LEDs"]
        LORA_TX["LoRa SX1278<br/>433 MHz SPI"]
        BTN --> UNO
        GPS --> UNO
        UNO --> LORA_TX
    end

    subgraph RX["Gateway Receiver Node (Arduino Mega 2560)"]
        LORA_RX["LoRa SX1278<br/>CS: D53"]
        MEGA["ATmega2560 MCU<br/>Packet Validator + RSSI/SNR"]
        TFT["1.8 in ST7735 TFT<br/>CS: D48 (Shared SPI)"]
        LORA_RX --> MEGA
        MEGA --> TFT
    end

    subgraph CMD["Command & Dispatch Stack"]
        BRIDGE["Python Serial Bridge<br/>serial_bridge/bridge.py"]
        API["FastAPI Backend (:8000)<br/>REST + X-API-Key + WebSocket"]
        DB[("PostgreSQL / SQLite<br/>Alerts, Teams, Missions, Chat")]
        UI["React + Vite Dashboard (:5173)<br/>Leaflet Map, Teams, Analytics, Chat"]
        BRIDGE -->|"POST /api/alert"| API
        API <--> DB
        API <-->|"WS /ws/alerts & REST"| UI
    end

    LORA_TX ==>|"433 MHz LoRa RF<br/>TYPE,LAT,LON"| LORA_RX
    MEGA -->|"USB Serial (9600 baud)<br/>ALERT,TYPE,LAT,LON,RSSI,SNR"| BRIDGE
```

---

## Key Engineering Highlights

* **Off-Grid RF Telemetry (433 MHz LoRa):** End-to-end distress transmission without cellular towers or Wi-Fi, logging live link-quality metrics (`RSSI` in dBm and `SNR` in dB) for every received packet.
* **Shared Hardware SPI Bus Arbitration:** The Mega 2560 gateway shares its hardware SPI bus (`D50–D52`) between the **SX1278 LoRa** transceiver (`CS = D53`) and **ST7735 TFT** (`CS = D48`) with explicit chip-select deselection at startup to prevent bus contention.
* **Strict RF Noise & Garbage Packet Rejection:** Incoming payloads pass through deterministic validation (`validatePacket()` and `isNumeric()`), enforcing packet length (`1–60` chars), exact field count, whitelisted alert categories (`SOS`, `MEDICAL`, `FOOD`, `WATER`), numeric integrity, and geographic bounds (`lat ∈ [-90, 90]`, `lon ∈ [-180, 180]`) before updating the TFT or forwarding over serial.
* **Non-Blocking GPS Lock Guard:** The field transmitter polls NMEA streams continuously while reporting satellite count every 5 seconds via `millis()` and blocks transmission until a valid 6-decimal coordinate fix is locked.
* **Real-Time Command Dashboard:** FastAPI pushes incoming hardware alerts over WebSockets (`/ws/alerts`) to an interactive Leaflet GPS map, rescue team dispatch panel, inventory tracker, channelized dispatch chat, mission response-time log (with CSV export), and Chart.js telemetry views—with automatic PostgreSQL-to-SQLite fallback.

---

## Hardware & RF Specifications

| Parameter | Transmitter Node (Field) | Receiver Node (Gateway) |
| :--- | :--- | :--- |
| **Microcontroller** | Arduino UNO R3 (`ATmega328P`) | Arduino Mega 2560 (`ATmega2560`) |
| **RF Transceiver** | Semtech SX1278 (`433 MHz`, SPI) | Semtech SX1278 (`433 MHz`, SPI) |
| **GNSS / Display** | NEO-M8N GPS (SoftwareSerial `9600`) | 1.8" ST7735 TFT LCD (`128×160`, Shared SPI) |
| **Local UI** | 4× Active-LOW Push Buttons + 4× Status LEDs | Color-coded Alert Screen + Live `RSSI`/`SNR` |
| **Packet Format (OTA)** | `<TYPE>,<LAT>,<LON>` | Validated → `ALERT,<TYPE>,<LAT>,<LON>,<RSSI>,<SNR>` |
| **Detailed Docs** | [Firmware Protocol](firmware/README.md) · [Pinouts](hardware/pinouts.md) | [BOM & Power Budget](hardware/bom.md) |

---

## Repository Structure

```text
RakshakNet/
├── firmware/
│   ├── transmitter_uno/         # Arduino UNO + NEO-M8N + SX1278 transmitter (.ino)
│   ├── receiver_mega/           # Arduino Mega 2560 + SX1278 + ST7735 gateway (.ino)
│   └── README.md                # RF protocol, validation rules & serial output contract
├── hardware/
│   ├── pinouts.md               # Complete SPI, UART & GPIO wiring tables
│   ├── bom.md                   # Bill of Materials & nominal power budget
│   ├── schematics/              # Circuit schematics
│   └── photos/                  # Physical hardware prototype photos
├── serial_bridge/
│   ├── bridge.py                # PySerial USB-to-FastAPI ingestion service
│   └── test_sender.py           # Software simulator for hardware-in-the-loop testing
├── routes/                      # FastAPI modular endpoints (alerts, teams, stats, chat, missions, inventory)
├── src/                         # React 19 + Vite dashboard (Leaflet map, teams, chat, charts, history)
├── docs/
│   └── ARCHITECTURE.md          # Complete API, WebSocket, database & deployment reference
├── main.py                      # FastAPI app entry point & WebSocket server
├── models.py / schemas.py       # SQLAlchemy ORM models & Pydantic validators
└── start.bat                    # Windows one-click launcher
```

---

## Quick Start

### 1. Flash Embedded Firmware
1. Install Arduino libraries: `LoRa` (Sandeep Mistry), `TinyGPS++`, `Adafruit_GFX`, and `Adafruit_ST7735`.
2. Wire modules according to [`hardware/pinouts.md`](hardware/pinouts.md).
3. Flash `firmware/transmitter_uno/transmitter_uno.ino` to the **Arduino UNO** and `firmware/receiver_mega/receiver_mega.ino` to the **Arduino Mega 2560**.

### 2. Run the FastAPI Backend
```bash
pip install -r requirements.txt
cp .env.example .env
uvicorn main:app --reload --port 8000
```
* Interactive API docs available at `http://localhost:8000/docs` (uses PostgreSQL if configured, with automatic SQLite fallback).

### 3. Run the React Dashboard
```bash
npm install
npm run dev
```
* Dashboard runs at `http://localhost:5173` (proxying `/api/*` and `/ws/*` to port `8000`).

### 4. Connect Hardware (or Run Virtual Simulator)
```bash
cd serial_bridge
pip install -r requirements.txt

# Option A: Connect live Arduino Mega gateway
python bridge.py --port COM3 --baud 9600

# Option B: Simulate alerts without hardware attached
python test_sender.py
```

---

## Documentation Index

* **[`firmware/README.md`](firmware/README.md)** — LoRa PHY parameters, packet validation logic, and serial framing
* **[`hardware/pinouts.md`](hardware/pinouts.md)** — Pin-by-pin wiring for UNO, Mega 2560, SX1278, NEO-M8N, and ST7735
* **[`hardware/bom.md`](hardware/bom.md)** — Component list, cost breakdown, and power consumption estimates
* **[`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md)** — Full REST API specification, WebSocket events, database schema, and deployment guide

---

## Planned Research & Engineering Extensions

* **Field RF Characterization (`benchmarks/`):** Empirical RSSI, SNR, Packet Delivery Ratio (PDR), and end-to-end latency profiling across Spreading Factors (`SF7` vs. `SF10`/`SF12`) and line-of-sight / urban environments.
* **Multi-Hop Mesh Relaying:** Hop-limited packet forwarding with sequence IDs and CRC checks to extend coverage beyond single-hop range.
* **Ultra-Low-Power Field Node:** Migrating the transmitter to deep-sleep interrupt wake-up with MOSFET-gated GPS power to extend battery life from ~24 hours to multi-day autonomy.
* **Security Hardening:** Separating IoT gateway ingestion keys from dashboard operator authentication (JWT) and enforcing API rate limiting.


## Author

**Vasanth Mandava** — B.Tech Electronics & Communication Engineering  
[GitHub](https://github.com/mandavavasanth)

