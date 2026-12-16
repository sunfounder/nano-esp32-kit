/*
  Digital Clock
  Show the time from the internet as a large clock, plus the date underneath.

  The panel is part of the expansion board: nothing is wired by hand, and the
  board support library brings it up.
  Needs 2.4 GHz Wi-Fi for the time source.

  Drawing follows the rule the screen chapter set: the whole panel is cleared
  once, at startup, and after that only the field that changed is painted. The
  seconds are three characters painted over their old value, so a new second
  costs one small text call instead of a full-screen fill that would flash.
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

  // the last full clear: from here on only the fields that change are painted
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.setCursor(18, 190);
  ext.display.print("Nano ESP32");
  Serial.println("showing the clock");
}

void loop() {
  struct tm now;
  if (!getLocalTime(&now, 1000)) {
    // repaint only the line the message lives on, so the layout below it survives
    ext.display.fillRect(0, 0, ext.display.width(), 30, ST77XX_BLACK);
    ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
    ext.display.setTextSize(2);
    ext.display.setCursor(10, 10);
    ext.display.print("no time yet");
    delay(1000);
    return;
  }

  // the seconds arrive much faster than the screen needs them
  static int lastSecond = -1;
  static int lastMinute = -1;
  static int lastDay = -1;
  if (now.tm_sec == lastSecond) {
    delay(50);
    return;
  }
  lastSecond = now.tm_sec;

  char line[16];

  if (now.tm_min != lastMinute) {           // the time, once a minute
    lastMinute = now.tm_min;
    snprintf(line, sizeof(line), "%02d:%02d", now.tm_hour, now.tm_min);
    ext.display.setTextSize(6);
    ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    ext.display.setCursor(18, 56);
    ext.display.print(line);
  }

  snprintf(line, sizeof(line), ":%02d", now.tm_sec);    // the seconds, every second
  ext.display.setTextSize(3);
  ext.display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  ext.display.setCursor(18, 120);
  ext.display.print(line);

  snprintf(line, sizeof(line), "%04d-%02d-%02d", now.tm_year + 1900,
           now.tm_mon + 1, now.tm_mday);
  if (now.tm_mday != lastDay) {             // the date, once a day
    lastDay = now.tm_mday;
    ext.display.setTextSize(2);
    ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    ext.display.setCursor(18, 160);
    ext.display.print(line);
  }

  Serial.println(line);
}
