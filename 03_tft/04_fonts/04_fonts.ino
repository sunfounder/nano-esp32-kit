/*
  Fonts
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The default text is one 5x7 pixel font, and setTextSize only makes it bigger. To get a real
  typeface you hand the library a FONT OBJECT. A handful ship with Adafruit GFX.

  Mixed fonts need measured layout: a built-in font draws BELOW its cursor, a GFX font draws
  ABOVE its baseline. getTextBounds reports the box and its offset y1 in whichever font is
  active, so every line can be placed by measurement instead of by guessed y values.

  The panel setup lives in the board support library. Upload tip: switch the expansion board OFF, upload,
  switch it ON, then press RESET.

  Libraries : Adafruit GFX, Adafruit ST7735 and ST7789

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeMono9pt7b.h>
#include <Fonts/FreeSerif9pt7b.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

struct Line {
  const char    *text;
  const GFXfont *font;      // nullptr = the built-in 5x7 font
  uint8_t        scale;     // only used by the built-in font
};

const Line LINES[] = {
  { "Pack my box",  nullptr,          2 },
  { "Pack my box",  &FreeSans9pt7b,   1 },
  { "Pack my box",  &FreeSans12pt7b,  1 },
  { "Pack my box",  &FreeMono9pt7b,   1 },
  { "Pack my box",  &FreeSerif9pt7b,  1 },
};
const uint8_t LINE_COUNT = sizeof(LINES) / sizeof(LINES[0]);

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Fonts");

  ext.display.begin(1);   // 1 = landscape, 320 x 240
  ext.display.fillScreen(ST77XX_BLACK);

  ext.display.setFont();
  ext.display.fillRect(0, 0, ext.display.width(), 30, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 8);
  ext.display.print("Fonts");

  int y = 36;                       // top of the next line
  for (uint8_t i = 0; i < LINE_COUNT; i++) {
    ext.display.setFont(LINES[i].font);
    ext.display.setTextSize(LINES[i].font == nullptr ? LINES[i].scale : 1);
    ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);

    int16_t x1, y1;
    uint16_t w, h;
    ext.display.getTextBounds(LINES[i].text, 0, 0, &x1, &y1, &w, &h);

    int top = y + 8;
    ext.display.setCursor(8, top - y1);     // y1 is 0 for the built-in font, negative for a GFX font
    ext.display.print(LINES[i].text);
    y = top + h;

    Serial.printf("%-14s box %ux%u, y1=%d, top=%d\n", LINES[i].text, w, h, y1, top);
  }

  ext.display.setFont();
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setCursor(8, ext.display.height() - 10);
  ext.display.print("a GFXfont ignores setTextSize; its height is measured, not guessed");

  Serial.println("for your own typeface, convert the TTF with Adafruit fontconvert");
}

void loop() { }
