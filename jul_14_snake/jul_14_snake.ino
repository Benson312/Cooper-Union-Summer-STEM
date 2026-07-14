#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int pinX = A0;
const int pinY = A1;

const int GRID_WIDTH = 16;
const int GRID_HEIGHT = 8;
int viewOffsetY = 0;

int snakeX[32];
int snakeY[32];
int snakeLength = 3;

int foodX = 0;
int foodY = 0;

int dir = 0;

unsigned long lastMoveTime = 0;
const unsigned long moveInterval = 400;

const int THRESH_HIGH = 700;
const int THRESH_LOW = 300;

const int ROTATION = 1;

byte headCharFor(int direction);

const byte CHAR_HEAD_RIGHT = 0;
const byte CHAR_HEAD_LEFT  = 1;
const byte CHAR_HEAD_UP    = 2;
const byte CHAR_HEAD_DOWN  = 3;
const byte CHAR_BODY       = 4;
const byte CHAR_FOOD       = 5;
const byte CHAR_WALL       = 6;

byte headRight[8] = {0x10,0x18,0x1C,0x1E,0x1C,0x18,0x10,0x00};
byte headLeft[8]  = {0x01,0x03,0x07,0x0F,0x07,0x03,0x01,0x00};
byte headDown[8]  = {0x1F,0x1F,0x0E,0x0E,0x04,0x04,0x00,0x00};
byte headUp[8]    = {0x00,0x00,0x04,0x04,0x0E,0x0E,0x1F,0x1F};
byte bodyBlock[8] = {0x0E,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x0E};
byte foodIcon[8]  = {0x04,0x0E,0x1F,0x1F,0x1F,0x0E,0x04,0x00};
byte wallBlock[8] = {0x1F,0x00,0x1F,0x00,0x1F,0x00,0x1F,0x00};

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.createChar(CHAR_HEAD_RIGHT, headRight);
  lcd.createChar(CHAR_HEAD_LEFT, headLeft);
  lcd.createChar(CHAR_HEAD_UP, headUp);
  lcd.createChar(CHAR_HEAD_DOWN, headDown);
  lcd.createChar(CHAR_BODY, bodyBlock);
  lcd.createChar(CHAR_FOOD, foodIcon);
  lcd.createChar(CHAR_WALL, wallBlock);

  randomSeed(analogRead(A2));

  snakeX[0] = 5; snakeY[0] = 3;
  snakeX[1] = 4; snakeY[1] = 3;
  snakeX[2] = 3; snakeY[2] = 3;

  spawnFood();

  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("SNAKE");
  lcd.setCursor(2, 1);
  lcd.print("Get Ready!");
  delay(1200);

  updateViewport();
  drawGame();
}

void loop() {
  readJoystick();

  unsigned long now = millis();
  if (now - lastMoveTime >= moveInterval) {
    lastMoveTime = now;
    moveSnake();
  }
}

void readJoystick() {
  int xVal = analogRead(pinX);
  int yVal = analogRead(pinY);

  int rawDir = -1;
  if (xVal > THRESH_HIGH) rawDir = 0;
  else if (yVal > THRESH_HIGH) rawDir = 1;
  else if (xVal < THRESH_LOW) rawDir = 2;
  else if (yVal < THRESH_LOW) rawDir = 3;

  if (rawDir == -1) return;

  int newDir = (rawDir + ROTATION) % 4;
  int opposite = (dir + 2) % 4;
  if (newDir != opposite) {
    dir = newDir;
  }
}

bool isWall(int x, int y) {
  return (x <= 0 || x >= GRID_WIDTH - 1 || y <= 0 || y >= GRID_HEIGHT - 1);
}

void moveSnake() {
  int nextX = snakeX[0];
  int nextY = snakeY[0];

  if (dir == 0) nextX++;
  else if (dir == 1) nextY++;
  else if (dir == 2) nextX--;
  else if (dir == 3) nextY--;

  if (isWall(nextX, nextY)) {
    wallCollisionScreen();
    while (true);
  }

  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }
  snakeX[0] = nextX;
  snakeY[0] = nextY;

  if (checkSelfCollision()) {
    gameOverScreen();
    while (true);
  }

  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    if (snakeLength < 32) {
      snakeLength++;
    }
    spawnFood();
  }

  updateViewport();
  drawGame();
}

void updateViewport() {
  int headY = snakeY[0];

  if (dir == 3) {
    viewOffsetY = headY - 1;
  } else if (dir == 1) {
    viewOffsetY = headY;
  } else {
    if (headY < viewOffsetY) {
      viewOffsetY = headY;
    } else if (headY > viewOffsetY + 1) {
      viewOffsetY = headY - 1;
    }
  }

  if (viewOffsetY < 0) viewOffsetY = 0;
  if (viewOffsetY > GRID_HEIGHT - 2) viewOffsetY = GRID_HEIGHT - 2;
}

byte headCharFor(int direction) {
  if (direction == 0) return CHAR_HEAD_RIGHT;
  if (direction == 1) return CHAR_HEAD_DOWN;
  if (direction == 2) return CHAR_HEAD_LEFT;
  return CHAR_HEAD_UP;
}

void drawGame() {
  lcd.clear();

  for (int screenRow = 0; screenRow < 2; screenRow++) {
    int virtualY = viewOffsetY + screenRow;

    for (int x = 0; x < GRID_WIDTH; x++) {
      if (isWall(x, virtualY)) {
        lcd.setCursor(x, screenRow);
        lcd.write(CHAR_WALL);
      }
    }
  }

  int foodScreenRow = foodY - viewOffsetY;
  if (foodScreenRow >= 0 && foodScreenRow < 2) {
    lcd.setCursor(foodX, foodScreenRow);
    lcd.write(CHAR_FOOD);
  }

  for (int i = 0; i < snakeLength; i++) {
    int screenRow = snakeY[i] - viewOffsetY;
    if (screenRow >= 0 && screenRow < 2) {
      lcd.setCursor(snakeX[i], screenRow);
      if (i == 0) {
        lcd.write(headCharFor(dir));
      } else {
        lcd.write(CHAR_BODY);
      }
    }
  }
}

void wallCollisionScreen() {
  int score = snakeLength - 3;

  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("HIT A WALL!");
  delay(600);

  lcd.setCursor(4, 1);
  lcd.print("Score:");
  lcd.print(score);
  delay(400);

  for (int i = 0; i < 3; i++) {
    delay(300);
    lcd.noBacklight();
    delay(150);
    lcd.backlight();
  }
}

void gameOverScreen() {
  int score = snakeLength - 3;

  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("GAME OVER");
  delay(600);

  lcd.setCursor(4, 1);
  lcd.print("Score:");
  lcd.print(score);
  delay(400);

  for (int i = 0; i < 3; i++) {
    delay(300);
    lcd.noBacklight();
    delay(150);
    lcd.backlight();
  }
}

void spawnFood() {
  bool onSnake;
  do {
    onSnake = false;
    foodX = random(1, GRID_WIDTH - 1);
    foodY = random(1, GRID_HEIGHT - 1);

    for (int i = 0; i < snakeLength; i++) {
      if (foodX == snakeX[i] && foodY == snakeY[i]) {
        onSnake = true;
        break;
      }
    }
  } while (onSnake);
}

boolean checkSelfCollision() {
  for (int i = 1; i < snakeLength; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      return true;
    }
  }
  return false;
}