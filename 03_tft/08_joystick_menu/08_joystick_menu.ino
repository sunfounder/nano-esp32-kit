/*
  Joystick Menu
  A three item menu on the panel, driven by the joystick you already know.

  Wiring
    panel : CS 13, DC 17, SCK 18, MOSI 14 (fixed on the board)
    stick : VRx A0, VRy A1, SW D5, VCC 3V3, GND GND

  What is new here: not the joystick - that was lesson 16 of chapter 1 - but the MENU:
  a list, a highlighted item, and an action that runs when you confirm.
*/
#include "panel.h"



const uint8_t PIN_SW = D5;
const int CENTRE = 2048;
const int DEAD_ZONE = 400;

const char *ITEMS[] = { "Blink LED", "Show IP", "About" };
const uint8_t ITEM_COUNT = 3;
int selected = 0;

void drawMenu() {
  tft.fillScreen(ST77XX_BLACK);
  tft.fillRect(0, 0, tft.width(), 26, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(8, 5);
  tft.print("Menu");

  for (uint8_t i = 0; i < ITEM_COUNT; i++) {
    int y = 46 + i * 40;
    bool on = (i == selected);
    if (on) {
      tft.fillRect(8, y - 4, tft.width() - 16, 34, tft.color565(0, 0, 128));
    }
    tft.setTextSize(2);
    tft.setTextColor(on ? ST77XX_YELLOW : ST77XX_WHITE, on ? tft.color565(0, 0, 128) : ST77XX_BLACK);
    tft.setCursor(20, y);
    tft.print(ITEMS[i]);
    if (on) {
      tft.setCursor(tft.width() - 26, y);
      tft.print(">");
    }
  }

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setCursor(10, tft.height() - 14);
  tft.print("up/down to move, press to choose");
}

void runAction() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(3);
  tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  tft.setCursor(20, 60);
  tft.print(ITEMS[selected]);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(20, 120);
  if (selected == 0) {
    tft.print("LED blinked 3x");
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, LOW); delay(150);
      digitalWrite(LED_BUILTIN, HIGH); delay(150);
    }
  } else if (selected == 1) {
    tft.print("no Wi-Fi yet");
  } else {
    tft.print("Joystick Menu");
    tft.setCursor(20, 152);
    tft.print("chapter 2, lesson 7");
  }

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setCursor(10, tft.height() - 14);
  tft.print("press again to go back");
  delay(400);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Joystick Menu");
  panelBegin();
  pinMode(PIN_SW, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  drawMenu();
}

void loop() {
  // One step per push: remember the previous direction so a held stick does not
  // run through the whole list in a second.
  static const char *lastDir = "centre";
  static bool lastPressed = false;

  int x = analogRead(A4);     // A0/A1 are the panel pins
  int y = analogRead(A5);
  bool pressed = digitalRead(PIN_SW) == LOW;

  const char *dir = "centre";
  if (y < CENTRE - DEAD_ZONE)      dir = "up";
  else if (y > CENTRE + DEAD_ZONE) dir = "down";
  else if (x < CENTRE - DEAD_ZONE) dir = "left";
  else if (x > CENTRE + DEAD_ZONE) dir = "right";

  if (dir != lastDir && (strcmp(dir, "up") == 0 || strcmp(dir, "down") == 0)) {
    if (dir[0] == 'u') selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;
    else               selected = (selected + 1) % ITEM_COUNT;
    drawMenu();
    Serial.printf("selected %d\n", selected);
  }
  lastDir = dir;

  if (pressed && !lastPressed) {
    runAction();
    drawMenu();
  }
  lastPressed = pressed;

  delay(60);
}
