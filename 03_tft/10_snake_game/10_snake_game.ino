/*
  Snake Game
  The classic: eat the apple, grow, do not run into yourself or the wall.

  Wiring
    panel : part of the expansion board, brought up by the support library
    stick : VRx A4, VRy A5 (direction), SW D5 (restart)
            (A0 and A1 belong to the panel, so the axes sit on A4 and A5)

  What is new here: the panel is redrawn on a grid, and the game state is an ARRAY of
  positions. Everything else you have already met.

  Two details that decide whether the game feels right:

    - the tail cell is not a collision. The tail moves away in the same step that the head
      moves into its cell, so a tight turn around your own tail is legal and skipping that
      one cell is what lets it be.
    - the stick is a request, not a command. loop() stores what the stick asks for and the
      step applies it once, refusing a reversal. Reading the stick every pass instead lets a
      diagonal push flip the direction twice in one step. The axis that leans further decides
      which way the request points, so a diagonal push is one direction rather than whichever
      axis the code happens to test first.

  Only the cells that changed are painted - the cell the tail left, the old head, the new
  head - so the screen does not flash. Filling the whole panel every step would.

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
int reqDx = 0, reqDy = 0;         // the direction the stick is asking for
Point apple;
unsigned long lastStep = 0;
const unsigned long STEP_MS = 300;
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
  reqDx = 0; reqDy = 0;
  dead = false;
  placeApple();
  ext.display.fillScreen(ST77XX_BLACK);
}

void drawCell(int x, int y, uint16_t colour) {
  ext.display.fillRect(x * CELL + 1, y * CELL + 1, CELL - 2, CELL - 2, colour);
}

void drawScore() {
  ext.display.fillRect(0, 0, 80, 10, ST77XX_BLACK);
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(2, 2);
  ext.display.printf("%d  best %d", length - 3, best);
}

void drawBoard() {
  ext.display.fillScreen(ST77XX_BLACK);
  drawCell(apple.x, apple.y, ST77XX_RED);
  for (int i = 0; i < length; i++) {
    drawCell(snake[i].x, snake[i].y, i == 0 ? ST77XX_GREEN : ST77XX_WHITE);
  }
  drawScore();
}

void readDirection() {
  int ax = analogRead(A4) - 2048;     // how far the stick leans, in counts from the centre
  int ay = analogRead(A5) - 2048;
  const int DEAD = 400;
  if (abs(ax) < DEAD && abs(ay) < DEAD) return;   // near the centre: keep any pending request
  // the axis that leans further wins, so a diagonal push names one direction and not the
  // first axis the code happens to test
  if (abs(ay) > abs(ax)) { reqDx = 0;  reqDy = (ay > 0) ? 1 : -1; }
  else                   { reqDx = (ax > 0) ? 1 : -1; reqDy = 0;  }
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
  // the request is used once: taken if it is legal, dropped either way, so a refused turn
  // cannot be waiting to be applied several steps later
  if (reqDx != 0 || reqDy != 0) {
    if (reqDx + dx != 0 || reqDy + dy != 0) { dx = reqDx; dy = reqDy; }
    reqDx = 0;
    reqDy = 0;
  }

  Point head = snake[0];
  head.x += dx;
  head.y += dy;

  if (head.x < 0 || head.x >= COLS || head.y < 0 || head.y >= ROWS) { gameOver(); return; }
  for (int i = 0; i < length - 1; i++) {        // the tail moves away in this same step
    if (snake[i].x == head.x && snake[i].y == head.y) { gameOver(); return; }
  }

  bool ate = (head.x == apple.x && head.y == apple.y);
  if (!ate) drawCell(snake[length - 1].x, snake[length - 1].y, ST77XX_BLACK);
  if (ate && length < MAX_LEN) length++;
  for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
  snake[0] = head;

  if (length > 1) drawCell(snake[1].x, snake[1].y, ST77XX_WHITE);   // the old head, now body
  drawCell(head.x, head.y, ST77XX_GREEN);
  if (ate) {
    placeApple();
    drawCell(apple.x, apple.y, ST77XX_RED);
    drawScore();
  }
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
