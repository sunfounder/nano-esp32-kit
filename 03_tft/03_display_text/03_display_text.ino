/*
  Display Text
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Five text sizes, a right-aligned label placed by measurement, and text with no background
  so it can sit on top of a shape.

  The panel setup lives in panel.h. Upload tip: switch the expansion board OFF, upload,
  switch it ON, then press RESET.

  Libraries : Adafruit GFX, Adafruit ST7735 and ST7789
*/
#include "panel.h"

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Display Text");

  panelBegin();
  const int W = tft.width();

  // a title bar, drawn with a background colour so it erases what is under it
  tft.fillRect(0, 0, W, 30, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print("Display Text");

  // five sizes, one per line
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  int y = 44;
  for (uint8_t size = 1; size <= 5; size++) {
    tft.setTextSize(size);
    tft.setCursor(8, y);
    tft.print("Size ");
    tft.print(size);
    y += 8 + size * 8 + 4;
  }

  // measure, then align right: the only reliable way
  int16_t x1, y1;
  uint16_t w, h;
  tft.setTextSize(2);
  tft.getTextBounds("Measured", 0, 0, &x1, &y1, &w, &h);
  Serial.printf("'Measured' at size 2 is %u x %u pixels\n", w, h);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setCursor(W - w - 8, 190);
  tft.print("Measured");

  // one colour = transparent background, so the bar shows through
  tft.fillRect(8, 210, W - 16, 22, ST77XX_RED);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(14, 214);
  tft.print("transparent over red");

  Serial.println("done");
}

void loop() { }
