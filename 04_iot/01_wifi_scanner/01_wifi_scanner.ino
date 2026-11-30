/*
  Wi-Fi Scanner
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    (nothing else - the scan uses the Wi-Fi radio of the module)

  Wiring
    none

  The sketch asks the radio for a list of the access points around you and
  prints, for every one of them, the signal strength in dBm, the channel and
  whether it is encrypted.

  A scan blocks for a few seconds and the radio cannot do anything else while it
  runs - which is why the scan is started once every SCAN_INTERVAL instead of in
  every pass of loop().

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <WiFi.h>

const unsigned long SCAN_INTERVAL = 10000;
unsigned long lastScan = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once

  // the radio has to be a station (not an access point) to scan
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("Wi-Fi Scanner - the networks around you");
  delay(1000);
}

void loop() {
  if (millis() - lastScan < SCAN_INTERVAL) {
    return;
  }
  lastScan = millis();

  Serial.println("scanning ...");
  int found = WiFi.scanNetworks();          // blocking, takes a few seconds

  if (found <= 0) {
    Serial.println("no network found");
  } else {
    Serial.print(found);
    Serial.println(" network(s) found");
    Serial.println("   #   RSSI  CH  secure  SSID");
    for (int i = 0; i < found; i++) {
      Serial.printf("%4d %6d %3d  %-6s  %s\n",
                    i + 1,
                    WiFi.RSSI(i),
                    WiFi.channel(i),
                    WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "no" : "yes",
                    WiFi.SSID(i).c_str());
      delay(10);
    }
  }

  // free the memory the scan used
  WiFi.scanDelete();
}
