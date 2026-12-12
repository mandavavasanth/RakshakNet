#include <SPI.h>
#include <LoRa.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// ---------- GPS ----------
#define GPS_RX 4
#define GPS_TX 3

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);
TinyGPSPlus gps;

// Timer variables for satellite checking
unsigned long lastSatCheck = 0;
const unsigned long satCheckInterval = 5000; // Check every 5 seconds

// ---------- LoRa ----------
#define LORA_SS   10
#define LORA_RST  9
#define LORA_DIO0 2

// ---------- Buttons ----------
#define BUTTON_SOS      5
#define BUTTON_MEDICAL  6
#define BUTTON_FOOD     7
#define BUTTON_WATER    8

// ---------- LEDs ----------
#define LED_SOS     A0
#define LED_MEDICAL A1
#define LED_FOOD    A2
#define LED_WATER   A4 // Kept as A4

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);

  // Buttons
  pinMode(BUTTON_SOS, INPUT_PULLUP);
  pinMode(BUTTON_MEDICAL, INPUT_PULLUP);
  pinMode(BUTTON_FOOD, INPUT_PULLUP);
  pinMode(BUTTON_WATER, INPUT_PULLUP);

  // LEDs
  pinMode(LED_SOS, OUTPUT);
  pinMode(LED_MEDICAL, OUTPUT);
  pinMode(LED_FOOD, OUTPUT);
  pinMode(LED_WATER, OUTPUT);

  allLEDsOff();

  // LoRa
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  Serial.println("RAKSHAKNET TRANSMITTER");
  Serial.println("----------------------");

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa initialization FAILED!");
    while (1);
  }

  Serial.println("LoRa initialization SUCCESS!");
  Serial.println("Waiting for alert or GPS fix...");
}

void loop() {
  // Continuously read GPS
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Check satellites every 5 seconds without pausing the rest of the code
  if (millis() - lastSatCheck >= satCheckInterval) {
    lastSatCheck = millis();
    Serial.print("Satellites Connected: ");
    Serial.println(gps.satellites.value());
    
    if (gps.satellites.value() == 0) {
      Serial.println(" -> Still searching. Ensure antenna faces open sky.");
    } else if (gps.location.isValid()) {
      Serial.println(" -> GPS FIX ACQUIRED! Ready to transmit.");
    }
  }

  // Button checks
  if (digitalRead(BUTTON_SOS) == LOW) {
    sendAlert("SOS", LED_SOS);
    waitForRelease(BUTTON_SOS);
  }
  else if (digitalRead(BUTTON_MEDICAL) == LOW) {
    sendAlert("MEDICAL", LED_MEDICAL);
    waitForRelease(BUTTON_MEDICAL);
  }
  else if (digitalRead(BUTTON_FOOD) == LOW) {
    sendAlert("FOOD", LED_FOOD);
    waitForRelease(BUTTON_FOOD);
  }
  else if (digitalRead(BUTTON_WATER) == LOW) {
    sendAlert("WATER", LED_WATER);
    waitForRelease(BUTTON_WATER);
  }
}

void sendAlert(String alertType, int ledPin) {
  Serial.println();
  Serial.println("======================");

  allLEDsOff();
  digitalWrite(ledPin, HIGH);

  Serial.print("ALERT: ");
  Serial.println(alertType);

  // Check for a LIVE GPS Fix
  if (!gps.location.isValid()) {
    Serial.println("ERROR: NO EXACT GPS FIX YET.");
    Serial.println("Move the transmitter outside under a clear sky!");
    Serial.println("Alert NOT sent.");
    return; // Stops the transmission until real coordinates are found
  }

  // Grab the EXACT live coordinates
  double latitude = gps.location.lat();
  double longitude = gps.location.lng();

  Serial.println("LIVE GPS FIX ACQUIRED!");
  Serial.print("Exact Latitude : ");
  Serial.println(latitude, 6);
  Serial.print("Exact Longitude: ");
  Serial.println(longitude, 6);

  // Create the exact location packet
  String packet = alertType + "," + String(latitude, 6) + "," + String(longitude, 6);

  // Send LoRa packet
  LoRa.beginPacket();
  LoRa.print(packet);
  LoRa.endPacket();

  Serial.println("ALERT SENT WITH EXACT LOCATION!");
  Serial.print("Packet: ");
  Serial.println(packet);
  Serial.println("======================");
}

void allLEDsOff() {
  digitalWrite(LED_SOS, LOW);
  digitalWrite(LED_MEDICAL, LOW);
  digitalWrite(LED_FOOD, LOW);
  digitalWrite(LED_WATER, LOW);
}

void waitForRelease(int buttonPin) {
  delay(50);
  while (digitalRead(buttonPin) == LOW) {
    // Wait until button is released
  }
  delay(200);
}