/*
  Reaction Game
  The panel shows a target; you press the button as fast as you can.

  Wiring
    panel  : part of the expansion board, brought up by the support library
    button : one leg to D5, the other to GND (internal pull-up)

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot



const uint8_t PIN_BUTTON = D5;

enum State { WAITING, READY, GO, RESULT };
State state = WAITING;
unsigned long goAt = 0;
unsigned long best = 0;

void centreText(const char *text, uint8_t size, uint16_t colour) {
  int16_t x1, y1;
  uint16_t w, h;
  ext.display.setTextSize(size);
  ext.display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  ext.display.setTextColor(colour, ST77XX_BLACK);
  ext.display.setCursor((ext.display.width() - w) / 2, (ext.display.height() - h) / 2 - 20);
  ext.display.print(text);
}

void showState() {
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.fillRect(0, 0, ext.display.width(), 26, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 5);
  ext.display.print("Reaction Game");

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
      ext.display.setTextSize(2);
      ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
      ext.display.setCursor(20, ext.display.height() - 60);
      if (best > 0) {
        ext.display.printf("best %lu ms", best);
      }
      ext.display.setTextSize(1);
      ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
      ext.display.setCursor(10, ext.display.height() - 14);
      ext.display.print("press to play again");
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Reaction Game");
  ext.display.begin(1);   // 1 = landscape, 320 x 240

  // Diagnostics: if the panel did not answer, width and height are 0.
  Serial.printf("panel after init: %u x %u\n", ext.display.width(), ext.display.height());
  ext.display.fillScreen(ST77XX_RED);
  Serial.println("screen should be red now");
  delay(700);
  ext.display.fillScreen(ST77XX_BLACK);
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
