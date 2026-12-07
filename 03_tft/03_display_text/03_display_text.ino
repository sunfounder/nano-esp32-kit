/*
  Display Text
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Five text sizes, a right-aligned label placed by measurement, and text with no background
  so it can sit on top of a shape.

  The panel setup lives in the board support library. Upload tip: switch the expansion board OFF, upload,
  switch it ON, then press RESET.

  Libraries : Adafruit GFX, Adafruit ST7735 and ST7789

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Display Text");

  ext.display.begin(1);   // 1 = landscape, 320 x 240
  ext.display.fillScreen(ST77XX_BLACK);
  const int W = ext.display.width();

  // a title bar, drawn with a background colour so it erases what is under it
  ext.display.fillRect(0, 0, W, 30, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 8);
  ext.display.print("Display Text");

  // five sizes, one per line
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  int y = 44;
  for (uint8_t size = 1; size <= 5; size++) {
    ext.display.setTextSize(size);
    ext.display.setCursor(8, y);
    ext.display.print("Size ");
    ext.display.print(size);
    y += 8 + size * 8 + 4;
  }

  // measure, then align right: the only reliable way
  int16_t x1, y1;
  uint16_t w, h;
  ext.display.setTextSize(2);
  ext.display.getTextBounds("Measured", 0, 0, &x1, &y1, &w, &h);
  Serial.printf("'Measured' at size 2 is %u x %u pixels\n", w, h);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setCursor(W - w - 8, 190);
  ext.display.print("Measured");

  // one colour = transparent background, so the bar shows through
  ext.display.fillRect(8, 210, W - 16, 22, ST77XX_RED);
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE);
  ext.display.setCursor(14, 214);
  ext.display.print("transparent over red");

  Serial.println("done");
}

void loop() { }
