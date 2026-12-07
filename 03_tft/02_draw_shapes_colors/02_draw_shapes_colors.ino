/*
  Draw Shapes & Colours
  Rectangles, circles, lines and a colour ladder, all at coordinates you chose.

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Draw Shapes & Colours");

  ext.display.begin(1);   // 1 = landscape, 320 x 240
  ext.display.fillScreen(ST77XX_BLACK);
  const int W = ext.display.width();          // 320 in landscape
  const int H = ext.display.height();         // 240
  Serial.printf("panel: %d x %d\n", W, H);

  ext.display.fillRect(0, 0, W, 26, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 5);
  ext.display.print("Draw Shapes & Colours");

  // filled rectangles
  ext.display.fillRect(10, 40, 90, 50, ST77XX_RED);
  ext.display.fillRect(120, 40, 90, 50, ST77XX_YELLOW);
  ext.display.fillRect(128, 48, 74, 34, ST77XX_BLACK);       // hollow inside the yellow

  // circles
  ext.display.fillCircle(240, 65, 26, ST77XX_GREEN);
  ext.display.drawCircle(290, 65, 20, ST77XX_WHITE);

  // lines
  for (int i = 0; i < 8; i++) {
    ext.display.drawLine(10 + i * 12, 100, 10 + i * 12 + 90, 130, ST77XX_CYAN);
  }

  // colour ladder
  const uint16_t ladder[] = { ST77XX_BLACK, ext.display.color565(0, 0, 128), ST77XX_BLUE,
                              ST77XX_CYAN, ST77XX_GREEN, ST77XX_YELLOW,
                              ST77XX_ORANGE, ST77XX_RED, ST77XX_MAGENTA,
                              ext.display.color565(255, 105, 180), ST77XX_WHITE };
  const int bars = sizeof(ladder) / sizeof(ladder[0]);
  const int barW = W / bars;
  for (int i = 0; i < bars; i++) {
    ext.display.fillRect(i * barW, 150, barW - 1, 24, ladder[i]);
  }

  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setTextSize(1);
  ext.display.setCursor(8, 182);
  ext.display.print("mix your own: ext.display.color565(r, g, b)");

  ext.display.fillRect(8, 196, W - 16, 30, ext.display.color565(30, 90, 200));
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE);
  ext.display.setCursor(16, 202);
  ext.display.print("color565(30, 90, 200)");

  Serial.println("done - every shape above is one call");
}

void loop() {
  static int x = 0;
  static int last = 0;
  ext.display.fillCircle(last, 232, 4, ST77XX_BLACK);
  ext.display.fillCircle(x, 232, 4, ST77XX_RED);
  last = x;
  x = (x + 4) % ext.display.width();
  delay(40);
}
