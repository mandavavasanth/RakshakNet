# Bill of Materials (BOM) & Power Budget

## 1. Component List

| Subsystem | Component | Specification | Logic / Supply | Qty | Est. Cost (INR) |
| :--- | :--- | :--- | :--- | :---: | :---: |
| **Field Transmitter** | Arduino UNO R3 | ATmega328P, 16 MHz | 5V | 1 | ₹450 |
| **Gateway Receiver** | Arduino Mega 2560 | ATmega2560, 16 MHz (Hardware SPI + 4 UARTs) | 5V | 1 | ₹950 |
| **RF Transceiver** | LoRa SX1278 (Ra-02) | 433 MHz ISM Band, SPI + 433 MHz Antenna | 3.3V | 2 | ₹700 (₹350 × 2) |
| **GNSS Positioning** | u-blox NEO-M8N | GPS/GLONASS Module, UART (`9600` baud) + Ceramic Antenna | 3.3V–5V | 1 | ₹900 |
| **Gateway Display** | 1.8" TFT LCD | ST7735 Controller, `128×160` RGB, SPI | 3.3V–5V | 1 | ₹320 |
| **User Input** | Tactile Push Buttons | 4× Momentary Switches (`SOS`, `MEDICAL`, `FOOD`, `WATER`) | Active-LOW | 4 | ₹20 |
| **Status Indicators** | 5mm LEDs + 220Ω Resistors | Red (`SOS`), Blue (`MED`), Green (`FOOD`), Yellow (`WATER`) | 5V | 4 | ₹20 |
| **Interfacing** | Logic Level Shifters / Resistors | 5V ↔ 3.3V SPI protection for SX1278 lines | 3.3V / 5V | 2 | ₹80 |
| **Prototyping** | Breadboards, Jumpers & USB Cables | Male–Male / Male–Female wires + USB-A to USB-B cables | — | 1 set | ₹250 |

**Estimated Prototype Total (TX + RX pair):** ~₹3,690 (approx. $44 USD)

---

## 2. Nominal Power Budget (Datasheet Estimates)

### Field Transmitter Node (Arduino UNO + SX1278 + NEO-M8N)
| Component | Idle / Standby Current | Active TX Peak Current | Notes |
| :--- | :---: | :---: | :--- |
| Arduino UNO R3 | ~45 mA | ~50 mA | Active polling loop (no sleep mode) |
| u-blox NEO-M8N GPS | ~30 mA (tracking) | ~67 mA (acquisition) | Continuous NMEA polling over UART |
| LoRa SX1278 (433 MHz) | ~1.6 mA (standby) | ~120 mA (TX @ +17–20 dBm) | Short burst during packet transmission |
| Status LED (1 active) | 0 mA | ~15 mA | Driven via 220Ω series resistor |
| **Total Estimated Draw** | **~77 mA** | **~252 mA (brief peak)** | Average ~85–100 mA during continuous operation |

* **Battery Runtime Projection:** Powered by a standard `2500 mAh` portable power bank / Li-ion pack, continuous GPS-tracking standby yields roughly **20–24 hours**. Migrating the transmitter MCU to deep sleep with external button-interrupt wake-up and MOSFET-switched GPS power is planned to extend field autonomy to multiple days.

### Gateway Receiver Node (Arduino Mega 2560 + SX1278 + ST7735 TFT)
* Powered directly via USB from the host command laptop (`5V`, ~140–180 mA total continuous draw with TFT backlight on and LoRa in continuous RX mode at ~12 mA).