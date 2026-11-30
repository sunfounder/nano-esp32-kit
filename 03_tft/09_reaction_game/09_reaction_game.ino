/*
  Reaction Game
  The panel shows a target; you press the button as fast as you can.

  Wiring
    panel  : CS 13, DC 17, SCK 18, MOSI 14
    button : one leg to D5, the other to GND (internal pull-up)
*/
#include "panel.h"



const uint8_t PIN_BUTTON = D5;

enum State { WAITING, READY, GO, RESULT };
State state = WAITING;
unsigned long goAt = 0;
unsigned long best = 0;

void centreText(const char *text, uint8_t size, uint16_t colour) {
  int16_t x1, y1;
  uint16_t w, h;
  tft.setTextSize(size);
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  tft.setTextColor(colour, ST77XX_BLACK);
  tft.setCursor((tft.width() - w) / 2, (tft.height() - h) / 2 - 20);
  tft.print(text);
}

void showState() {
  tft.fillScreen(ST77XX_BLACK);
  tft.fillRect(0, 0, tft.width(), 26, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 5);
  tft.print("Reaction Game");

  switch (state) {
    case WAITING:
      centreText("press to start", 2, ST77XX_WHITE);
      break;
    case READY:
      centreText("wait...", 4, ST77XX_YELLOW);
      break;
    case GO:
      centreText("NOW!", 6, ST77XX_GREEN);
      break;
    case RESULT: {
      char line[16];
      snprintf(line, sizeof(line), "%lu ms", (unsigned long)(millis() - goAt));
      centreText(line, 4, ST77XX_CYAN);
      tft.setTextSize(2);
      tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
      tft.setCursor(20, tft.height() - 60);
      if (best > 0) {
        tft.printf("best %lu ms", best);
      }
      tft.setTextSize(1);
      tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
      tft.setCursor(10, tft.height() - 14);
      tft.print("press to play again");
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Reaction Game");
  panelBegin();

  // Diagnostics: if the panel did not answer, width and height are 0.
  Serial.printf("panel after init: %u x %u\n", tft.width(), tft.height());
  tft.fillScreen(ST77XX_RED);
  Serial.println("screen should be red now");
  delay(700);
  tft.fillScreen(ST77XX_BLACK);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  showState();
}

void loop() {
  bool pressed = digitalRead(PIN_BUTTON) == LOW;
  static bool lastPressed = false;
  bool edge = pressed && !lastPressed;
  lastPressed = pressed;

  switch (state) {
    case WAITING:
      if (edge) {
        state = READY;
        showState();
        delay(random(1000, 3500));     // unpredictable wait
        goAt = millis();
        state = GO;
        showState();
      }
      break;
    case GO:
      if (edge) {
        unsigned long ms = millis() - goAt;
        if (best == 0 || ms < best) best = ms;
        Serial.printf("reaction %lu ms\n", ms);
        state = RESULT;
        showState();
      }
      break;
    case RESULT:
      if (edge) {
        state = WAITING;
        showState();
      }
      break;
    default:
      break;
  }
  delay(20);
}
