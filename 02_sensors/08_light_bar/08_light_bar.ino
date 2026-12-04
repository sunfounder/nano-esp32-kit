/*
  Light Bar
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - WS2812 LED strip, 8 pixels (three wires: 5V, DIN, GND)
    - Phototransistor x1 and 5.1 kohm resistor x1 (the light sensor of chapter 1)
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> strip "5V" wire        (the strip runs happily at 3.3 V and is a little dimmer)
    GND -> strip "GND" wire
    D7  -> strip "DIN" wire
    light sensor: 3V3 -> short leg of the phototransistor
                  long leg -> A0 and 5.1 kohm resistor -> GND

  Library
    Adafruit NeoPixel   (Tools -> Manage Libraries -> "Adafruit NeoPixel")

  What is new in this lesson
    - one data wire carries the colour of eight LEDs: each pixel has a tiny
      controller of its own, and the strip reads the order you send
    - the sensor reading decides HOW MANY pixels are lit, and the position
      decides the colour - a number becomes a picture
    - the strip is a load: brightness and the number of lit pixels decide the
      current, so setBrightness() is not cosmetic

  Power: eight pixels at full white would draw about half an amp. The sketch keeps
  the brightness at 80 and lights at most eight pixels, which stays well inside what
  the board can supply over USB. For a bright bar, power the strip from the 5 V pin
  and keep the data wire on D7 - the 3.3 V logic level is then marginal, which is
  why the course stays on 3V3.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <Adafruit_NeoPixel.h>

const uint8_t STRIP_PIN = D7;
const uint8_t PIXELS    = 8;
const uint8_t LIGHT_PIN = A0;

Adafruit_NeoPixel strip(PIXELS, STRIP_PIN, NEO_GRB + NEO_KHZ800);

const uint8_t SAMPLES = 4;        // readings averaged per update
const int DARK_LEVEL   = 300;     // below this the bar is empty
const int BRIGHT_LEVEL = 3800;    // above this every pixel is lit

int readLight() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) {
    sum += analogRead(LIGHT_PIN);
    delay(2);
  }
  return sum / SAMPLES;
}

void setup() {
  Serial.begin(115200);
  delay(3000);                 // let the USB serial re-enumerate: setup() prints at once

  strip.begin();
  strip.setBrightness(80);     // keeps the current low, still bright enough indoors
  strip.clear();
  strip.show();

  Serial.println("Light Bar - cover the sensor to empty the bar");
}

void loop() {
  int light = readLight();
  int lit = map(constrain(light, DARK_LEVEL, BRIGHT_LEVEL),
                DARK_LEVEL, BRIGHT_LEVEL, 0, PIXELS);

  strip.clear();
  for (int i = 0; i < lit; i++) {
    // bottom pixel green, top pixel red: the ramp is the position in the bar
    uint8_t step = 255 / PIXELS;
    uint8_t red   = i * step;
    uint8_t green = 255 - i * step;
    strip.setPixelColor(i, strip.Color(red, green, 0));
  }
  strip.show();

  Serial.printf("light %4d  lit %d/%d\n", light, lit, PIXELS);
  delay(150);
}
