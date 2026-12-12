#include <SPI.h>
#include <LoRa.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ==========================
// LoRa
// ==========================
#define LORA_SS    53
#define LORA_RST   49
#define LORA_DIO0  2

// ==========================
// TFT
// ==========================
#define TFT_CS   48
#define TFT_DC   47
#define TFT_RST  46

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(9600);
  pinMode(TFT_CS, OUTPUT);
  pinMode(LORA_SS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  digitalWrite(LORA_SS, HIGH);

  // TFT START
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(15, 5);
  tft.println("RAKSHAKNET");
  tft.setTextSize(1);
  tft.setCursor(35, 40);
  tft.println("Starting...");

  // LORA START
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  Serial.println("Starting LoRa...");

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa FAILED!");
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_RED);
    tft.setTextSize(2);
    tft.setCursor(20, 50);
    tft.println("LoRa FAILED");
    while (1);
  }

  Serial.println("LoRa SUCCESS!");
  showWaitingScreen();
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize <= 0) return;

  String packet = "";
  while (LoRa.available()) {
    packet += (char)LoRa.read();
  }

  int rssi = LoRa.packetRssi();
  float snr = LoRa.packetSnr();

  Serial.println();
  Serial.println("==============================");
  Serial.print("RAW PACKET: ");
  Serial.println(packet);

  String alertType, latitude, longitude;

  if (!validatePacket(packet, alertType, latitude, longitude)) {
    Serial.println("INVALID/GARBAGE PACKET");
    Serial.println("NOT DISPLAYED ON TFT");
    return;
  }

  Serial.println("VALID ALERT PACKET");
  Serial.print("TYPE: "); Serial.println(alertType);
  Serial.print("LAT: "); Serial.println(latitude);
  Serial.print("LON: "); Serial.println(longitude);
  Serial.print("RSSI: "); Serial.println(rssi);
  Serial.print("SNR: "); Serial.println(snr);

  displayAlert(alertType, latitude, longitude, rssi, snr);
}

// ==================================================
// PACKET VALIDATION (UPDATED to ignore trailing data)
// ==================================================
bool validatePacket(String packet, String &alertType, String &latitude, String &longitude) {
  packet.trim();
  if (packet.length() == 0 || packet.length() > 60) return false;

  int firstComma = packet.indexOf(',');
  int secondComma = packet.indexOf(',', firstComma + 1);

  if (firstComma <= 0 || secondComma <= firstComma + 1 || secondComma >= packet.length() - 1) return false;

  // Find if there is a third comma (like the trailing ",0")
  int thirdComma = packet.indexOf(',', secondComma + 1);

  alertType = packet.substring(0, firstComma);
  latitude = packet.substring(firstComma + 1, secondComma);

  // If there is extra data, only grab the longitude up to the third comma
  if (thirdComma != -1) {
    longitude = packet.substring(secondComma + 1, thirdComma);
  } else {
    longitude = packet.substring(secondComma + 1);
  }

  alertType.trim();
  latitude.trim();
  longitude.trim();

  if (alertType != "SOS" && alertType != "MEDICAL" && alertType != "FOOD" && alertType != "WATER") return false;
  if (!isNumeric(latitude) || !isNumeric(longitude)) return false;

  double lat = latitude.toFloat();
  double lon = longitude.toFloat();

  if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0) return false;

  return true; // Packet is good!
}

bool isNumeric(String value) {
  if (value.length() == 0) return false;
  bool decimalFound = false;
  bool digitFound = false;
  int start = (value.charAt(0) == '-') ? 1 : 0;
  if (start >= value.length()) return false;

  for (int i = start; i < value.length(); i++) {
    char c = value.charAt(i);
    if (c >= '0' && c <= '9') digitFound = true;
    else if (c == '.' && !decimalFound) decimalFound = true;
    else return false;
  }
  return digitFound;
}

void displayAlert(String alertType, String latitude, String longitude, int rssi, float snr) {
  tft.fillScreen(ST77XX_BLACK);
  uint16_t alertColor;

  if (alertType == "SOS") alertColor = ST77XX_RED;
  else if (alertType == "MEDICAL") alertColor = ST77XX_BLUE;
  else if (alertType == "FOOD") alertColor = ST77XX_GREEN;
  else if (alertType == "WATER") alertColor = ST77XX_YELLOW;
  else return;

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(15, 5);
  tft.println("RAKSHAKNET");

  tft.setTextColor(alertColor);
  tft.setTextSize(2);
  
  int textWidth = 0;
  if (alertType == "SOS") textWidth = 36;
  else if (alertType == "FOOD") textWidth = 48;
  else if (alertType == "WATER") textWidth = 60;
  else if (alertType == "MEDICAL") textWidth = 84;
  
  int centerX = (160 - textWidth) / 2;
  tft.setCursor(centerX, 28);
  tft.println(alertType);

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(5, 55);
  tft.print("LAT : "); tft.println(latitude);
  tft.setCursor(5, 70);
  tft.print("LON : "); tft.println(longitude);

  tft.setCursor(5, 85);
  tft.print("RSSI: "); tft.print(rssi); tft.println(" dBm");
  tft.setCursor(5, 100);
  tft.print("SNR : "); tft.print(snr, 1); tft.println(" dB");

  tft.setTextColor(alertColor);
  tft.setCursor(5, 120);
  tft.println("ALERT RECEIVED");
}

void showWaitingScreen() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(15, 5);
  tft.println("RAKSHAKNET");
  tft.setTextSize(1);
  tft.setCursor(35, 45);
  tft.println("WAITING FOR");
  tft.setCursor(40, 60);
  tft.println("ALERT...");
}