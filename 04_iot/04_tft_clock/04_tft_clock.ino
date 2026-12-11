/*
  Digital Clock
  Show the time from the internet as a large clock, plus the date underneath.

  The panel is part of the expansion board: nothing is wired by hand, and the
  board support library brings it up.
  Needs 2.4 GHz Wi-Fi for the time source.
*/
#include <WiFi.h>
#include "time.h"
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot



// >>> edit these two lines <<<
const char *WIFI_SSID = "your-network";
const char *WIFI_PASS = "your-password";

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Digital Clock");
  ext.display.begin(1);       // landscape, 320 x 240; the library sets bus, speed, colours

  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setTextSize(2);
  ext.display.setCursor(10, 10);
  ext.display.print("connecting to Wi-Fi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    ext.display.fillScreen(ST77XX_BLACK);
    ext.display.setCursor(10, 10);
    ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
    ext.display.print("no Wi-Fi");
    Serial.println("Wi-Fi failed - check the two constants at the top");
    return;
  }

  configTime(8 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setTextSize(2);
  ext.display.setCursor(10, 10);
  ext.display.print("time server ok");
  delay(800);
  ext.display.fillScreen(ST77XX_BLACK);
  Serial.println("showing the clock");
}

void loop() {
  struct tm now;
  if (!getLocalTime(&now, 1000)) {
    ext.display.fillScreen(ST77XX_BLACK);
    ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
    ext.display.setTextSize(2);
    ext.display.setCursor(10, 10);
    ext.display.print("no time yet");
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

  ext.display.fillScreen(ST77XX_BLACK);
  char line[16];
  snprintf(line, sizeof(line), "%02d:%02d", now.tm_hour, now.tm_min);
  ext.display.setTextSize(6);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(18, 56);
  ext.display.print(line);

  snprintf(line, sizeof(line), ":%02d", now.tm_sec);
  ext.display.setTextSize(3);
  ext.display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  ext.display.setCursor(18, 120);
  ext.display.print(line);

  snprintf(line, sizeof(line), "%04d-%02d-%02d", now.tm_year + 1900,
           now.tm_mon + 1, now.tm_mday);
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(18, 160);
  ext.display.print(line);

  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setCursor(18, 190);
  ext.display.print("Nano ESP32");

  Serial.println(line);
}
