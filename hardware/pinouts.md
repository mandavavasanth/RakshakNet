# Hardware Pinout & Interfacing

## 1. Transmitter Node — Arduino UNO

### LoRa SX1278 (SPI — 433 MHz, 3.3V Logic)
| SX1278 Pin | Arduino UNO Pin | Function |
| :--- | :--- | :--- |
| VCC | 3.3V | Power (Do NOT connect to 5V) |
| GND | GND | Ground |
| SCK | D13 | Hardware SPI Clock |
| MISO | D12 | Hardware SPI MISO |
| MOSI | D11 | Hardware SPI MOSI |
| NSS / CS | D10 | Chip Select (`LORA_SS`) |
| RST | D9 | Reset (`LORA_RST`) |
| DIO0 | D2 | IRQ / RX-TX Done (`LORA_DIO0`) |

### u-blox NEO-M8N GPS (SoftwareSerial — 9600 baud)
| NEO-M8N Pin | Arduino UNO Pin | Function |
| :--- | :--- | :--- |
| VCC | 5V / 3.3V | Power (match breakout regulator) |
| GND | GND | Ground |
| TX | D4 (`GPS_RX`) | GPS TX → Arduino RX |
| RX | D3 (`GPS_TX`) | GPS RX ← Arduino TX |

### Alert Push Buttons (`INPUT_PULLUP`, Active-LOW to GND) & Indicator LEDs
| Alert Type | Button Pin | Indicator LED Pin |
| :--- | :--- | :--- |
| **SOS** | D5 | A0 |
| **MEDICAL** | D6 | A1 |
| **FOOD** | D7 | A2 |
| **WATER** | D8 | A4 |

---

## 2. Receiver / Gateway Node — Arduino Mega 2560

### Shared Hardware SPI Bus (LoRa SX1278 + ST7735 TFT)
| Bus Signal | Arduino Mega 2560 Pin | Connected Modules |
| :--- | :--- | :--- |
| SCK | D52 | SX1278 `SCK` + ST7735 `SCK/SCL` |
| MISO | D50 | SX1278 `MISO` |
| MOSI | D51 | SX1278 `MOSI` + ST7735 `SDA/MOSI` |

### Dedicated Control Pins
| Module | Signal | Arduino Mega 2560 Pin |
| :--- | :--- | :--- |
| **SX1278 LoRa** | `NSS / CS` | D53 (`LORA_SS`) |
| **SX1278 LoRa** | `RST` | D49 (`LORA_RST`) |
| **SX1278 LoRa** | `DIO0` | D2 (`LORA_DIO0`) |
| **ST7735 TFT (1.8")** | `CS` | D48 (`TFT_CS`) |
| **ST7735 TFT (1.8")** | `DC / A0` | D47 (`TFT_DC`) |
| **ST7735 TFT (1.8")** | `RST` | D46 (`TFT_RST`) |

> **Electrical Note:** The SX1278 operates strictly on 3.3V power and 3.3V logic levels. When interfacing with 5V AVR boards (Arduino UNO / Mega 2560), use logic-level shifters or resistor dividers on output lines (`MOSI`, `SCK`, `CS`, `RST`) to protect the transceiver.