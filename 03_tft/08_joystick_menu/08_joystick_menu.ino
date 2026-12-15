/*
  Joystick Menu
  A three item menu on the panel, driven by the joystick you already know.

  Wiring
    panel : part of the expansion board, brought up by the support library
    stick : VRx A4, VRy A5, SW D5, VCC 3V3, GND GND
            (A0 and A1 belong to the panel, so the axes sit on A4 and A5)

  What is new here: not the joystick - that was lesson 16 of chapter 1 - but the MENU:
  a list, a highlighted item, and an action that runs when you confirm.

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot



const uint8_t PIN_SW = D5;
const int CENTRE = 2048;
const int DEAD_ZONE = 400;

const char *ITEMS[] = { "Blink LED", "Free RAM", "About" };
const uint8_t ITEM_COUNT = 3;
int selected = 0;

void drawMenu() {
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.fillRect(0, 0, ext.display.width(), 26, ST77XX_BLUE);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setCursor(8, 5);
  ext.display.print("Menu");

  for (uint8_t i = 0; i < ITEM_COUNT; i++) {
    int y = 46 + i * 40;
    bool on = (i == selected);
    if (on) {
      ext.display.fillRect(8, y - 4, ext.display.width() - 16, 34, ext.display.color565(0, 0, 128));
    }
    ext.display.setTextSize(2);
    ext.display.setTextColor(on ? ST77XX_YELLOW : ST77XX_WHITE, on ? ext.display.color565(0, 0, 128) : ST77XX_BLACK);
    ext.display.setCursor(20, y);
    ext.display.print(ITEMS[i]);
    if (on) {
      ext.display.setCursor(ext.display.width() - 26, y);
      ext.display.print(">");
    }
  }

  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setCursor(10, ext.display.height() - 14);
  ext.display.print("up/down to move, press to choose");
}

void runAction() {
  ext.display.fillScreen(ST77XX_BLACK);
  ext.display.setTextSize(3);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(20, 60);
  ext.display.print(ITEMS[selected]);

  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(20, 120);
  if (selected == 0) {
    ext.display.print("LED blinked 3x");
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, LOW); delay(150);
      digitalWrite(LED_BUILTIN, HIGH); delay(150);
    }
  } else if (selected == 1) {
    ext.display.printf("free %u bytes", (unsigned)ESP.getFreeHeap());
  } else {
    ext.display.print("Joystick Menu");
    ext.display.setCursor(20, 152);
    ext.display.print("a list plus an index");
  }

  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  ext.display.setCursor(10, ext.display.height() - 14);
  ext.display.print("press again to go back");
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Joystick Menu");
  ext.display.begin(1);   // 1 = landscape, 320 x 240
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
  static bool inAction = false;          // the action screen stays up until the next press

  int x = analogRead(A4);     // A0/A1 are the panel pins
  int y = analogRead(A5);
  bool pressed = digitalRead(PIN_SW) == LOW;

  const char *dir = "centre";
  if (y < CENTRE - DEAD_ZONE)      dir = "up";
  else if (y > CENTRE + DEAD_ZONE) dir = "down";
  else if (x < CENTRE - DEAD_ZONE) dir = "left";
  else if (x > CENTRE + DEAD_ZONE) dir = "right";

  if (!inAction && dir != lastDir && (strcmp(dir, "up") == 0 || strcmp(dir, "down") == 0)) {
    if (dir[0] == 'u') selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;
    else               selected = (selected + 1) % ITEM_COUNT;
    drawMenu();
    Serial.printf("selected %d\n", selected);
  }
  lastDir = dir;

  if (pressed && !lastPressed) {
    if (inAction) { drawMenu(); inAction = false; }        // the action screen stays up
    else          { runAction(); inAction = true; }        // until the next press
  }
  lastPressed = pressed;

  delay(60);
}
