/*
  Digital Clock
  Show the time from the internet as a large clock, plus the date underneath.

  Wiring: none for the panel (CS 13, DC 17, SCK 18, MOSI 14).
  Needs 2.4 GHz Wi-Fi for the time source.
*/
#include "panel.h"
#include <WiFi.h>
#include "time.h"



// >>> edit these two lines <<<
const char *WIFI_SSID = "your-network";
const char *WIFI_PASS = "your-password";

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Digital Clock");
  panelBegin();

  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("connecting to Wi-Fi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 10);
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.print("no Wi-Fi");
    Serial.println("Wi-Fi failed - check the two constants at the top");
    return;
  }

  configTime(8 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("time server ok");
  delay(800);
  tft.fillScreen(ST77XX_BLACK);
  Serial.println("showing the clock");
}

void loop() {
  struct tm now;
  if (!getLocalTime(&now, 1000)) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setCursor(10, 10);
    tft.print("no time yet");
    delay(1000);
    return;
  }

  // Only redraw when the second changes: a full screen redraw every 200 ms would
  // flicker, and there is nothing new to show anyway.
  static int lastSecond = -1;
  if (now.tm_sec == lastSecond) {
    delay(50);
    return;
  }
  lastSecond = now.tm_sec;

  tft.fillScreen(ST77XX_BLACK);
  char line[16];
  snprintf(line, sizeof(line), "%02d:%02d", now.tm_hour, now.tm_min);
  tft.setTextSize(6);
  tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  tft.setCursor(18, 56);
  tft.print(line);

  snprintf(line, sizeof(line), ":%02d", now.tm_sec);
  tft.setTextSize(3);
  tft.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  tft.setCursor(18, 120);
  tft.print(line);

  snprintf(line, sizeof(line), "%04d-%02d-%02d", now.tm_year + 1900,
           now.tm_mon + 1, now.tm_mday);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(18, 160);
  tft.print(line);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setCursor(18, 190);
  tft.print("Nano ESP32");

  Serial.println(line);
}
