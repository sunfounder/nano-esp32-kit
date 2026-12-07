/*
  Hello TFT
  Light the panel, prove the colours and the orientation, print its size.

  The panel is part of the expansion board: nothing is wired by hand, and the board
  support library brings it up. Its defaults (bus pins, speed, orientation, colour
  order) are the ones the panel that ships with the kit needs, so the sketch never
  touches them.

  Library : SunFounder_NanoESP32_Extension (Library Manager)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

void setup() {
  Serial.begin(115200);
  delay(3000);                     // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Hello TFT");

  ext.display.begin(1);          // landscape, 320 x 240; the library sets bus, speed, colours
  Serial.printf("panel: %u x %u\n", ext.display.width(), ext.display.height());

  // Three full screens, so a wrong colour order is obvious at a glance.
  const uint16_t colours[] = { ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE };
  const char *names[] = { "RED", "GREEN", "BLUE" };
  for (uint8_t i = 0; i < 3; i++) {
    ext.display.fillScreen(colours[i]);
    ext.display.setTextColor(ST77XX_WHITE);
    ext.display.setTextSize(4);
    ext.display.setCursor(30, ext.display.height() / 2 - 20);
    ext.display.print(names[i]);
    Serial.printf("showing %s\n", names[i]);
    delay(1200);
  }

  // A black screen with the four corners named, so a mirrored or rotated picture is
  // just as obvious as a wrong colour.
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE);
  ext.display.setCursor(4, 4);
  ext.display.print("TL 0,0");
  ext.display.setCursor(ext.display.width() - 60, 4);
  ext.display.print("TR");
  ext.display.setCursor(4, ext.display.height() - 20);
  ext.display.print("BL");
  ext.display.setCursor(ext.display.width() - 60, ext.display.height() - 20);
  ext.display.print("BR");

  ext.display.drawLine(0, 0, ext.display.width() - 1, ext.display.height() - 1, ST77XX_YELLOW);
  ext.display.drawLine(0, ext.display.height() - 1, ext.display.width() - 1, 0, ST77XX_YELLOW);

  ext.display.setTextSize(3);
  ext.display.setTextColor(ST77XX_GREEN);
  ext.display.setCursor(30, ext.display.height() / 2 - 30);
  ext.display.print("Hello TFT");

  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE);
  ext.display.setCursor(30, ext.display.height() / 2 + 6);
  ext.display.printf("%u x %u", ext.display.width(), ext.display.height());

  Serial.println("TL must be top left, RED/GREEN/BLUE must look right");
}

void loop() {
  // Nothing has to be redrawn: the picture stays until something paints over it.
  static bool on = false;
  static unsigned long last = 0;
  if (millis() - last > 500) {
    last = millis();
    on = !on;
    ext.display.fillRect(ext.display.width() / 2 - 10, ext.display.height() - 60, 20, 20,
                         on ? ST77XX_RED : ST77XX_BLACK);
  }
}
