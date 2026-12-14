/*
  Snake Game
  The classic: eat the apple, grow, do not run into yourself or the wall.

  Wiring
    panel : part of the expansion board, brought up by the support library
    stick : VRx A4, VRy A5 (direction), SW D5 (restart)
            (A0 and A1 belong to the panel, so the axes sit on A4 and A5)

  What is new here: the panel is redrawn on a grid, and the game state is an ARRAY of
  positions. Everything else you have already met.

  Library : SunFounder_NanoESP32_Extension (Library Manager)
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot



const int CELL = 20;
const int COLS = 320 / CELL;      // 16
const int ROWS = 240 / CELL;      // 12
const int MAX_LEN = COLS * ROWS;

struct Point { int8_t x, y; };
Point snake[MAX_LEN];
int length = 3;
int dx = 1, dy = 0;
Point apple;
unsigned long lastStep = 0;
const unsigned long STEP_MS = 220;
bool dead = false;
int best = 0;

void placeApple() {
  bool clash = true;
  while (clash) {
    apple.x = random(COLS);
    apple.y = random(ROWS);
    clash = false;
    for (int i = 0; i < length; i++) {
      if (snake[i].x == apple.x && snake[i].y == apple.y) clash = true;
    }
  }
}

void resetGame() {
  length = 3;
  snake[0] = { 5, 6 };
  snake[1] = { 4, 6 };
  snake[2] = { 3, 6 };
  dx = 1; dy = 0;
  dead = false;
  placeApple();
  ext.display.fillScreen(ST77XX_BLACK);
}

void drawCell(int x, int y, uint16_t colour) {
  ext.display.fillRect(x * CELL + 1, y * CELL + 1, CELL - 2, CELL - 2, colour);
}

void drawBoard() {
  ext.display.fillScreen(ST77XX_BLACK);
  drawCell(apple.x, apple.y, ST77XX_RED);
  for (int i = 0; i < length; i++) {
    drawCell(snake[i].x, snake[i].y, i == 0 ? ST77XX_GREEN : ST77XX_WHITE);
  }
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(2, 2);
  ext.display.printf("%d  best %d", length - 3, best);
}

void readDirection() {
  int x = analogRead(A4);     // A0/A1 are the panel pins
  int y = analogRead(A5);
  const int DEAD = 400;
  if (y < 2048 - DEAD && dy == 0)      { dx = 0; dy = -1; }
  else if (y > 2048 + DEAD && dy == 0) { dx = 0; dy = 1; }
  else if (x < 2048 - DEAD && dx == 0) { dx = -1; dy = 0; }
  else if (x > 2048 + DEAD && dx == 0) { dx = 1; dy = 0; }
}

void gameOver() {
  dead = true;
  if (length - 3 > best) best = length - 3;
  ext.display.fillRect(40, 90, 240, 60, ST77XX_RED);
  ext.display.setTextSize(3);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_RED);
  ext.display.setCursor(60, 104);
  ext.display.print("GAME OVER");
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(90, 170);
  ext.display.print("press the stick to restart");
}

void step() {
  Point head = snake[0];
  head.x += dx;
  head.y += dy;

  if (head.x < 0 || head.x >= COLS || head.y < 0 || head.y >= ROWS) { gameOver(); return; }
  for (int i = 0; i < length; i++) {
    if (snake[i].x == head.x && snake[i].y == head.y) { gameOver(); return; }
  }

  bool ate = (head.x == apple.x && head.y == apple.y);
  if (ate && length < MAX_LEN) length++;
  for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
  snake[0] = head;
  if (ate) placeApple();
  drawBoard();
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Snake Game");
  ext.display.begin(1);   // 1 = landscape, 320 x 240
  pinMode(D5, INPUT_PULLUP);
  randomSeed(analogRead(A5));
  resetGame();
  drawBoard();
}

void loop() {
  if (dead) {
    if (digitalRead(D5) == LOW) { resetGame(); drawBoard(); delay(300); }
    return;
  }
  readDirection();
  if (millis() - lastStep >= STEP_MS) {
    lastStep = millis();
    step();
  }
  delay(10);
}
