/*
  Real-Time Chart
  Draw a scrolling line chart of the light sensor, with a peak marker and a grid.

  Wiring
    light sensor : one leg to 3V3, the other to A0 and to a 10k resistor to GND
*/
#include "panel.h"



// >>> edit these two lines <<<

const int LIGHT_PIN = A4;   // A0 is the panel DC pin
const int SAMPLES = 120;           // one sample per pixel column at most
int history[SAMPLES];
int count = 0;

void drawAxes() {
  const int W = tft.width();
  const int H = tft.height();
  tft.fillScreen(ST77XX_BLACK);
  tft.fillRect(0, 0, W, 26, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 5);
  tft.print("Light over time");
  // horizontal grid every 25 %
  for (int i = 0; i <= 4; i++) {
    int y = 30 + i * 40;
    tft.drawLine(0, y, W - 1, y, tft.color565(80, 80, 80));
    tft.setTextSize(1);
    tft.setTextColor(tft.color565(80, 80, 80), ST77XX_BLACK);
    tft.setCursor(2, y + 1);
    tft.print(100 - i * 25);
  }
}

int valueToY(int value, int H) {
  int top = 34;
  int bottom = H - 8;
  return bottom - map(constrain(value, 0, 100), 0, 100, 0, bottom - top);
}

void redraw() {
  drawAxes();
  const int W = tft.width();
  const int H = tft.height();
  int peak = 0;
  int peakX = 0;
  for (int i = 0; i < count; i++) {
    int x = W - 1 - (count - 1 - i);
    if (x < 2) continue;
    int y1 = valueToY(history[i > 0 ? i - 1 : 0], H);
    int y2 = valueToY(history[i], H);
    tft.drawLine(x - 1, y1, x, y2, ST77XX_GREEN);
    if (history[i] > peak) { peak = history[i]; peakX = x; }
  }
  if (count > 0) {
    tft.fillCircle(peakX, valueToY(peak, H), 3, ST77XX_YELLOW);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
    tft.setCursor(W - 60, H - 10);
    tft.printf("peak %d", peak);
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Real-Time Chart");
  panelBegin();
  pinMode(LIGHT_PIN, INPUT);
  drawAxes();
  Serial.println("sampling every 200 ms");
}

void loop() {
  int raw = analogRead(LIGHT_PIN);
  int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

  if (count < SAMPLES) {
    history[count++] = percent;
  } else {
    for (int i = 1; i < SAMPLES; i++) history[i - 1] = history[i];
    history[SAMPLES - 1] = percent;
  }

  redraw();
  Serial.printf("%d %%\n", percent);
  delay(200);
}
