/*
  Hello TFT
  Light the panel, prove the colours and the orientation, print the size.

  The panel setup lives in panel.h next to this sketch: four pins, one init call, and
  the MADCTL value this panel needs (0x60). See the lesson for what each part does.
*/

// Silkscreen names, as printed on the board: D13, A0, A1, B0.


#include "panel.h"

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate
  Serial.println("Hello TFT");

  panelBegin();          // bus, init, rotation 1, MADCTL 0x60, clear
  Serial.printf("panel: %u x %u\n", tft.width(), tft.height());

  const uint16_t colours[] = { ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE };
  const char *names[] = { "RED", "GREEN", "BLUE" };
  for (uint8_t i = 0; i < 3; i++) {
    tft.fillScreen(colours[i]);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(4);
    tft.setCursor(30, tft.height() / 2 - 20);
    tft.print(names[i]);
    Serial.printf("showing %s\n", names[i]);
    delay(1200);
  }

  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(4, 4);
  tft.print("TL 0,0");
  tft.setCursor(tft.width() - 60, 4);
  tft.print("TR");
  tft.setCursor(4, tft.height() - 20);
  tft.print("BL");
  tft.setCursor(tft.width() - 60, tft.height() - 20);
  tft.print("BR");

  tft.drawLine(0, 0, tft.width() - 1, tft.height() - 1, ST77XX_YELLOW);
  tft.drawLine(0, tft.height() - 1, tft.width() - 1, 0, ST77XX_YELLOW);

  tft.setTextSize(3);
  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(30, tft.height() / 2 - 30);
  tft.print("Hello TFT");
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(30, tft.height() / 2 + 6);
  tft.printf("%u x %u", tft.width(), tft.height());

  Serial.println("TL must be top left, RED/GREEN/BLUE must look right");
}

void loop() {
  static bool on = false;
  static unsigned long last = 0;
  if (millis() - last > 500) {
    last = millis();
    on = !on;
    tft.fillRect(tft.width() / 2 - 10, tft.height() - 60, 20, 20,
                 on ? ST77XX_RED : ST77XX_BLACK);
  }
}
