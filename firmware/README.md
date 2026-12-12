# RakshakNet Embedded Firmware

Off-grid LoRa (433 MHz) transmitter and receiver firmware for emergency distress signaling with live GPS coordinates and RF signal telemetry (RSSI/SNR).

## Nodes Overview

| Node | Target Board | Key Peripherals | Serial Baud |
| :--- | :--- | :--- | :--- |
| **Field Transmitter** (`transmitter_uno/`) | Arduino UNO | SX1278 LoRa (433 MHz), u-blox NEO-M8N GPS, 4x Emergency Push Buttons, 4x Status LEDs | `9600` |
| **Gateway Receiver** (`receiver_mega/`) | Arduino Mega 2560 | SX1278 LoRa (433 MHz), 1.8" ST7735 TFT Display (`160x128`), USB Serial Bridge | `9600` |

## Required Arduino Libraries
* `SPI` (Built-in)
* `SoftwareSerial` (Built-in — Transmitter only)
* `LoRa` by Sandeep Mistry
* `TinyGPS++` by Mikal Hart (Transmitter only)
* `Adafruit_GFX` & `Adafruit_ST7735` (Receiver only)

## RF & Protocol Specification
* **Transceiver:** Semtech SX1278 (`433 MHz` ISM band via `LoRa.begin(433E6)`)
* **Default LoRa PHY Parameters (`arduino-LoRa`):** Spreading Factor `SF7`, Bandwidth `125 kHz`, Coding Rate `4/5`, TX Power `17 dBm`
* **Over-the-Air Packet Format (CSV):**
  ```text
  <ALERT_TYPE>,<LATITUDE>,<LONGITUDE>