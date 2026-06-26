#include <Wire.h>
#include <U8g2lib.h>
#define BUTTON1 23
#define BUTTON2 19

bool button1WasPressed = false;
bool button2WasPressed = false;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

#define CELL 4
#define COLS 32
#define ROWS 16
#define MAX_SNAKE 512

int snakeX[MAX_SNAKE];
int snakeY[MAX_SNAKE];
int snakeLen = 5;

int dir = 0;
int nextDir = 0;

int appleX;
int appleY;

bool gameOver = false;
bool gameWon = false;

int speeds[] = {200, 120, 33};
int speedIndex = 0;

unsigned long lastMinute = 0;
int minuteCount = 0;

// line1 and line2 for each message — line2 can be empty ""
const char* lostLine1[] = {
  "Get better.",
  "Are you actually",
  "Maybe next time.",
  "How are you",
  "Skill issue.",
  "Incredible...",
  "Just... wow.",
  "Try again. I fully",
  "Tragic.",
  "Not even close.",
  "Seriously,"
};
const char* lostLine2[] = {
  "",
  "blind?",
  "",
  "this bad?",
  "",
  "Incredibly bad.",
  "",
  "believe in you.",
  "",
  "",
  "just give up."
};

#define MSG_COUNT (sizeof(lostLine1) / sizeof(lostLine1[0]))

void showGameOver() {
  randomSeed(millis());
  int i = random(0, MSG_COUNT);
  display.clearBuffer();
  display.setFont(u8g2_font_6x10_tr);
  display.drawStr(10, 25, lostLine1[i]);
  if (lostLine2[i][0] != '\0')  // only draw line2 if not empty
    display.drawStr(10, 38, lostLine2[i]);
  display.drawStr(10, 55, "Press Reset");
  display.sendBuffer();
}

void placeApple() {
  bool onSnake = true;
  while (onSnake) {
    int newX = random(0, COLS);
    int newY = random(0, ROWS);
    onSnake = false;

    for (int i = 0; i < snakeLen; i++) {
      if (snakeX[i] == newX && snakeY[i] == newY) {
        onSnake = true;
        break;
      }
    }

    if (!onSnake) {
      appleX = newX;
      appleY = newY;
    }
  }
}


void setup() {
  display.begin();
  randomSeed(analogRead(0));
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);

  int startX = random(10, 22);
  int startY = random(2, 14);

  for (int i = 0; i < snakeLen; i++) {
    snakeX[i] = startX - i;
    snakeY[i] = startY;
  }

  placeApple();
  lastMinute = millis();
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(BUTTON1) == LOW && !button1WasPressed) {
    button1WasPressed = true;
    nextDir = (dir + 3) % 4;
  }
  if (digitalRead(BUTTON1) == HIGH) button1WasPressed = false;

  if (digitalRead(BUTTON2) == LOW && !button2WasPressed) {
    button2WasPressed = true;
    nextDir = (dir + 1) % 4;
  }
  if (digitalRead(BUTTON2) == HIGH) button2WasPressed = false;

  if (gameOver || gameWon) return;

  if (minuteCount < 2 && now - lastMinute >= 60000UL)
  {
    lastMinute = now;
    minuteCount++;
    if (minuteCount == 1) speedIndex++;
    if (minuteCount == 2) speedIndex++;
  }

  dir = nextDir;

  int newX = snakeX[0];
  int newY = snakeY[0];
  if (dir == 0) newX++;
  if (dir == 1) newY++;
  if (dir == 2) newX--;
  if (dir == 3) newY--;

  if (newX < 0 || newX >= COLS || newY < 0 || newY >= ROWS) {
    gameOver = true;
    showGameOver();
    return;
  }

  for (int i = 0; i < snakeLen; i++) {
    if (snakeX[i] == newX && snakeY[i] == newY) {
      gameOver = true;
      showGameOver();
      return;
    }
  }

  bool ate = (newX == appleX && newY == appleY);

  if (!ate) {
    for (int i = snakeLen - 1; i > 0; i--) {
      snakeX[i] = snakeX[i - 1];
      snakeY[i] = snakeY[i - 1];
    }
  } else {
    snakeLen++;
    for (int i = snakeLen - 1; i > 0; i--) {
      snakeX[i] = snakeX[i - 1];
      snakeY[i] = snakeY[i - 1];
    }
    if (snakeLen >= MAX_SNAKE) {
      gameWon = true;
      display.clearBuffer();
      display.setFont(u8g2_font_6x10_tr);
      display.drawStr(5, 25, "Congrats on");
      display.drawStr(5, 38, "wasting your time.");
      display.sendBuffer();
      return;
    }
    placeApple();
  }

  snakeX[0] = newX;
  snakeY[0] = newY;

  display.clearBuffer();
  for (int i = 0; i < snakeLen; i++) {
    display.drawBox(snakeX[i] * CELL, snakeY[i] * CELL, CELL - 1, CELL - 1);
  }
  display.drawBox(appleX * CELL, appleY * CELL, CELL - 1, CELL - 1);
  display.sendBuffer();

  delay(speeds[speedIndex]);
}