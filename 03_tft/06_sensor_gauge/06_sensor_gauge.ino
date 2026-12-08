/*
  Sensor Gauge
  Read the light sensor and draw it as a bar gauge with a big number.

  Wiring
    phototransistor : short leg to 3V3, long leg to A2 and to 5.1k to GND
                      (A0 and A1 belong to the panel, so the sensor sits on A2)

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>
#include <DHT.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int LIGHT_PIN = A2;   // A0 and A1 belong to the panel

void drawGauge(int percent, const char *label) {
  const int W = ext.display.width();
  const int H = ext.display.height();
  ext.display.fillRect(0, 0, W, 34, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 8);
  ext.display.print(label);

  // the big number
  char line[8];
  snprintf(line, sizeof(line), "%d%%", percent);
  // clear the area first: a shorter number would leave the tail of the old one
  ext.display.fillRect(16, 56, W - 32, 60, ST77XX_BLACK);
  ext.display.setTextSize(7);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(20, 60);
  ext.display.print(line);

  // the bar
  const int barX = 20, barY = 150, barW = W - 40, barH = 30;
  ext.display.drawRect(barX - 2, barY - 2, barW + 4, barH + 4, ST77XX_WHITE);
  ext.display.fillRect(barX, barY, barW, barH, ST77XX_BLACK);
  int filled = map(percent, 0, 100, 0, barW);
  uint16_t colour = percent < 30 ? ST77XX_RED : (percent < 70 ? ST77XX_YELLOW : ST77XX_GREEN);
  ext.display.fillRect(barX, barY, filled, barH, colour);

  // a tick every 25 %
  for (int i = 1; i < 4; i++) {
    int x = barX + barW * i / 4;
    ext.display.drawLine(x, barY - 6, x, barY + barH + 6, ST77XX_WHITE);
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Sensor Gauge");
  ext.display.begin(1);   // 1 = landscape, 320 x 240
  ext.display.fillScreen(ST77XX_BLACK);
  pinMode(LIGHT_PIN, INPUT);
  analogReadResolution(12);          // 0 ... 4095, which is what map() below assumes
  dht.begin();
  Serial.println("reading every 2 seconds");
}

void loop() {
  int raw = analogRead(LIGHT_PIN);
  int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

  float humidity = dht.readHumidity();
  float celsius = dht.readTemperature();

  drawGauge(percent, "Light");

  ext.display.fillRect(16, 196, ext.display.width() - 32, 22, ST77XX_BLACK);  // clear the small print
  ext.display.setTextSize(2);
  if (isnan(humidity) || isnan(celsius)) {
    ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
    ext.display.setCursor(20, 200);
    ext.display.print("DHT11 not answering");
  } else {
    ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    ext.display.setCursor(20, 200);
    ext.display.printf("%.0f C   %.0f %%RH", celsius, humidity);
  }

  Serial.printf("light %d raw = %d %%, %.1f C, %.1f %%RH\n", raw, percent, celsius, humidity);
  delay(2000);
}
