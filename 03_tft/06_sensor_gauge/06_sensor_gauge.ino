/*
  Sensor Gauge
  Read the light sensor and draw it as a bar gauge with a big number.

  Wiring
    light sensor : one leg to 3V3, the other to A0 and to a 10k resistor to GND
*/
#include "panel.h"



// >>> edit these two lines <<<

#include <DHT.h>
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int LIGHT_PIN = A4;   // A0 is the panel DC pin

void drawGauge(int percent, const char *label) {
  const int W = tft.width();
  const int H = tft.height();
  tft.fillRect(0, 0, W, 34, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print(label);

  // the big number
  char line[8];
  snprintf(line, sizeof(line), "%d%%", percent);
  tft.setTextSize(7);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(20, 60);
  tft.print(line);

  // the bar
  const int barX = 20, barY = 150, barW = W - 40, barH = 30;
  tft.drawRect(barX - 2, barY - 2, barW + 4, barH + 4, ST77XX_WHITE);
  tft.fillRect(barX, barY, barW, barH, ST77XX_BLACK);
  int filled = map(percent, 0, 100, 0, barW);
  uint16_t colour = percent < 30 ? ST77XX_RED : (percent < 70 ? ST77XX_YELLOW : ST77XX_GREEN);
  tft.fillRect(barX, barY, filled, barH, colour);

  // a tick every 25 %
  for (int i = 1; i < 4; i++) {
    int x = barX + barW * i / 4;
    tft.drawLine(x, barY - 6, x, barY + barH + 6, ST77XX_WHITE);
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Sensor Gauge");
  panelBegin();
  pinMode(LIGHT_PIN, INPUT);
  dht.begin();
  Serial.println("reading every 2 seconds");
}

void loop() {
  int raw = analogRead(LIGHT_PIN);
  int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

  float humidity = dht.readHumidity();
  float celsius = dht.readTemperature();

  drawGauge(percent, "Light");

  tft.setTextSize(2);
  if (isnan(humidity) || isnan(celsius)) {
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.setCursor(20, 200);
    tft.print("DHT11 not answering");
  } else {
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setCursor(20, 200);
    tft.printf("%.0f C   %.0f %%RH", celsius, humidity);
  }

  Serial.printf("light %d raw = %d %%, %.1f C, %.1f %%RH\n", raw, percent, celsius, humidity);
  delay(2000);
}
