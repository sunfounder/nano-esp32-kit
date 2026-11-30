/*
  Draw Shapes & Colours
  Rectangles, circles, lines and a colour ladder, all at coordinates you chose.
*/
#include "panel.h"

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Draw Shapes & Colours");

  panelBegin();
  const int W = tft.width();          // 320 after rotation 1
  const int H = tft.height();         // 240
  Serial.printf("panel: %d x %d\n", W, H);

  tft.fillRect(0, 0, W, 26, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 5);
  tft.print("Draw Shapes & Colours");

  // filled rectangles
  tft.fillRect(10, 40, 90, 50, ST77XX_RED);
  tft.fillRect(120, 40, 90, 50, ST77XX_YELLOW);
  tft.fillRect(128, 48, 74, 34, ST77XX_BLACK);       // hollow inside the yellow

  // circles
  tft.fillCircle(240, 65, 26, ST77XX_GREEN);
  tft.drawCircle(290, 65, 20, ST77XX_WHITE);

  // lines
  for (int i = 0; i < 8; i++) {
    tft.drawLine(10 + i * 12, 100, 10 + i * 12 + 90, 130, ST77XX_CYAN);
  }

  // colour ladder
  const uint16_t ladder[] = { ST77XX_BLACK, tft.color565(0, 0, 128), ST77XX_BLUE,
                              ST77XX_CYAN, ST77XX_GREEN, ST77XX_YELLOW,
                              ST77XX_ORANGE, ST77XX_RED, ST77XX_MAGENTA,
                              tft.color565(255, 105, 180), ST77XX_WHITE };
  const int bars = sizeof(ladder) / sizeof(ladder[0]);
  const int barW = W / bars;
  for (int i = 0; i < bars; i++) {
    tft.fillRect(i * barW, 150, barW - 1, 24, ladder[i]);
  }

  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(8, 182);
  tft.print("mix your own: tft.color565(r, g, b)");

  tft.fillRect(8, 196, W - 16, 30, tft.color565(30, 90, 200));
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(16, 202);
  tft.print("color565(30, 90, 200)");

  Serial.println("done - every shape above is one call");
}

void loop() {
  static int x = 0;
  static int last = 0;
  tft.fillCircle(last, 232, 4, ST77XX_BLACK);
  tft.fillCircle(x, 232, 4, ST77XX_RED);
  last = x;
  x = (x + 4) % tft.width();
  delay(40);
}
