/*
  Bitmap Icons
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  An icon is not a shape and not text: it is an array of numbers, one bit per pixel.
  The 16 x 16 heart is 16 rows of 2 bytes; the 16 x 16 sun is one RGB565 colour per pixel,
  two bytes each. Both were generated from a picture with a converter on the web,
  does for your own icons.

  While the sketch runs, the Serial Monitor prints the first four rows of the heart as
  hexadecimal numbers. The experiment asks you to compare those numbers with the heart on
  the screen - that is where "one bit is one pixel" stops being a slogan.

  The panel setup lives in the board support library. Upload tip: switch the expansion board OFF, upload,
  switch it ON, then press RESET.

  Libraries : Adafruit GFX, Adafruit ST7735 and ST7789

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

// 16 x 16, one bit per pixel, two bytes per row. 1 = lit.
const uint8_t HEART16[32] PROGMEM = {
  0x00, 0x00, 0x0E, 0x70, 0x1F, 0xF8, 0x3F, 0xFC,
  0x7F, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0x7F, 0xFE, 0x3F, 0xFC, 0x1F, 0xF8, 0x0F, 0xF0,
  0x07, 0xE0, 0x03, 0xC0, 0x01, 0x80, 0x00, 0x00,
};

// 16 x 16 RGB565 colour icon, in RAM because drawRGBBitmap does not read flash.
const uint16_t SUN16[16 * 16] = {
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0xFD20, 0xFD20, 0xFD20, 0x0000, 0x0000, 0xFFE0,
  0xFFE0, 0x0000, 0x0000, 0xFD20, 0xFD20, 0xFD20, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0x0000, 0x0000, 0x0000,
  0xFD20, 0xFD20, 0xFD20, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFD20, 0xFD20, 0xFD20,
  0xFD20, 0xFD20, 0xFD20, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0xFD20, 0xFD20, 0xFD20,
  0x0000, 0x0000, 0x0000, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0xFFE0, 0xFFE0, 0xFFE0,
  0xFFE0, 0xFFE0, 0xFFE0, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0xFD20, 0xFD20, 0xFD20, 0x0000, 0x0000, 0xFFE0,
  0xFFE0, 0x0000, 0x0000, 0xFD20, 0xFD20, 0xFD20, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0xFD20, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20,
  0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Bitmap Icons");

  ext.display.begin(1);   // 1 = landscape, 320 x 240
  ext.display.fillScreen(ST77XX_BLACK);

  ext.display.setFont();
  ext.display.fillRect(0, 0, ext.display.width(), 30, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 8);
  ext.display.print("Bitmap Icons");

  // three icons down the left edge, one per idea
  ext.display.drawBitmap(16, 42,  HEART16, 16, 16, ST77XX_RED);       // monochrome, one colour
  ext.display.drawBitmap(16, 100, HEART16, 16, 16, ST77XX_MAGENTA);   // same bits, other colour
  ext.display.drawRGBBitmap(16, 158, SUN16, 16, 16);                 // colour pixels

  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);

  ext.display.setCursor(44, 44);
  ext.display.print("16 x 16 icon");
  ext.display.setCursor(44, 56);
  ext.display.print("1 bit = 1 pixel, in flash");

  ext.display.setCursor(44, 102);
  ext.display.print("same bits, new colour");
  ext.display.setCursor(44, 114);
  ext.display.print("colour is a parameter");

  ext.display.setCursor(44, 160);
  ext.display.print("RGB565 colour icon");
  ext.display.setCursor(44, 172);
  ext.display.print("2 bytes per pixel, in RAM");
  // where to make icons like these, named on screen as well
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(12, 200);
  ext.display.print("make your own icon with:");
  ext.display.setCursor(12, 212);
  ext.display.print("any image-to-array tool");

  Serial.println();
  Serial.println("The heart is 16 rows of 2 bytes. Here are the first four rows:");
  for (uint8_t r = 0; r < 4; r++) {
    uint8_t hi = pgm_read_byte(&HEART16[r * 2]);
    uint8_t lo = pgm_read_byte(&HEART16[r * 2 + 1]);
    Serial.printf("  row %u: %02X %02X\n", r, hi, lo);
  }
  Serial.println("Read a row as 16 bits: 1 = a lit pixel. Compare with the screen.");
}

void loop() {
  // blink the colour icon, to prove it is data like any other
  static bool on = true;
  static unsigned long last = 0;
  if (millis() - last > 700) {
    last = millis();
    on = !on;
    if (on) {
      ext.display.drawRGBBitmap(16, 158, SUN16, 16, 16);
    } else {
      ext.display.fillRect(16, 158, 16, 16, ST77XX_BLACK);
    }
  }
}
