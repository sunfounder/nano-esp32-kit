/*
  Real-Time Chart
  Draw a scrolling line chart of the light sensor, with a peak marker and a grid.

  Wiring
    phototransistor : short leg to 3V3, long leg to A2 and to 5.1k to GND
                      (A0 and A1 belong to the panel, so the sensor sits on A2)

  Flicker: the frame - title bar and grid - is drawn once, and each pass erases only the line
  that is already on the panel before drawing the new one. Nothing fills the screen again,
  which is what used to make the whole panel blink five times a second.

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot



// >>> edit these two lines <<<

const int LIGHT_PIN = A2;   // A0 and A1 belong to the panel
const int SAMPLES = 320;           // one sample per pixel column, so the line can fill the plot
int history[SAMPLES];              // the samples, oldest first
int count = 0;

int drawn[SAMPLES];                // what the panel is showing right now
int drawnCount = 0;
int drawnPeak = 0, drawnPeakX = 0;

void drawGrid() {
  const int W = ext.display.width();
  // horizontal grid every 25 %
  for (int i = 0; i <= 4; i++) {
    int y = 30 + i * 40;
    ext.display.drawLine(0, y, W - 1, y, ext.display.color565(80, 80, 80));
    ext.display.setTextSize(1);
    ext.display.setTextColor(ext.display.color565(80, 80, 80), ST77XX_BLACK);
    ext.display.setCursor(2, y + 1);
    ext.display.print(100 - i * 25);
  }
}

void drawFrame() {                 // once, at power-on
  const int W = ext.display.width();
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.fillRect(0, 0, W, 26, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 5);
  ext.display.print("Light over time");
  drawGrid();
}

int valueToY(int value, int H) {
  int top = 34;
  int bottom = H - 8;
  return bottom - map(constrain(value, 0, 100), 0, 100, 0, bottom - top);
}

void eraseChart() {                // wipe what the last pass drew, then repair the grid
  const int W = ext.display.width();
  const int H = ext.display.height();
  for (int i = 1; i < drawnCount; i++) {
    int x = W - 1 - (drawnCount - 1 - i);
    ext.display.drawLine(x - 1, valueToY(drawn[i - 1], H), x, valueToY(drawn[i], H), ST77XX_BLACK);
  }
  if (drawnCount > 0) {
    ext.display.fillCircle(drawnPeakX, valueToY(drawnPeak, H), 3, ST77XX_BLACK);
    ext.display.setTextColor(ST77XX_BLACK, ST77XX_BLACK);
    ext.display.setCursor(W - 60, H - 10);
    ext.display.printf("peak %d", drawnPeak);
  }
  drawGrid();                      // the wipe cut through it
}

void redraw() {
  const int W = ext.display.width();
  const int H = ext.display.height();
  eraseChart();

  int peak = 0;
  int peakX = 0;
  for (int i = 0; i < count; i++) {
    int x = W - 1 - (count - 1 - i);
    if (x < 2) continue;
    int y1 = valueToY(history[i > 0 ? i - 1 : 0], H);
    int y2 = valueToY(history[i], H);
    ext.display.drawLine(x - 1, y1, x, y2, ST77XX_GREEN);
    if (history[i] > peak) { peak = history[i]; peakX = x; }
  }
  if (count > 0) {
    ext.display.fillCircle(peakX, valueToY(peak, H), 3, ST77XX_YELLOW);
    ext.display.setTextSize(1);
    ext.display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
    ext.display.setCursor(W - 60, H - 10);
    ext.display.printf("peak %d", peak);
  }

  // remember this frame, so the next pass knows what to wipe
  drawnCount = count;
  drawnPeak = peak;
  drawnPeakX = peakX;
  for (int i = 0; i < count; i++) drawn[i] = history[i];
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Real-Time Chart");
  ext.display.begin(1);   // 1 = landscape, 320 x 240
  pinMode(LIGHT_PIN, INPUT);
  drawFrame();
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
