#define PADDLE_W   4
#define PONG_MS    240
#define PONG_PAUSE 2000

CRGB PONG_PLAYER = CRGB::Green;
CRGB PONG_BOT    = CRGB::Red;
CRGB PONG_BALL   = CRGB::White;

int playerX = 6;
int botX    = 6;

int ballX  = 8;
int ballY  = 8;
int ballDX = 1;
int ballDY = 1;

bool pongWaiting = false;
unsigned long pongGoalTime = 0;
unsigned long pongLastStep = 0;
int botCounter = 0;

// Запуск и сброс мяча
void pongResetBall() {
  ballX = random(5, 11);
  ballY = random(7, 9);
  ballDX = random(0, 2) == 0 ? -1 : 1;
  ballDY = random(0, 2) == 0 ? -1 : 1;
  pongWaiting = false;
}

void pongStart() {
  playerX = 6;
  botX = 6;
  pongResetBall();
  pongDraw();
}

// Отрисовка
void pongDraw() {
  FastLED.clear();

  for (int i = 0; i < PADDLE_W; i++) {
    setPixel(botX + i, 0, PONG_BOT);
    setPixel(playerX + i, HEIGHT - 1, PONG_PLAYER);
  }

  if (!pongWaiting) {
    setPixel(ballX, ballY, PONG_BALL);
  }

  FastLED.show();
}

// Логика игры и обновление
void pongMoveBot() {
  botCounter++;
  if (botCounter % 2 != 0) return;

  int center = botX + PADDLE_W / 2;
  if (ballX < center - 1) botX--;
  if (ballX > center)     botX++;

  if (botX < 0) botX = 0;
  if (botX > WIDTH - PADDLE_W) botX = WIDTH - PADDLE_W;
}

void pongStep() {
  if (pongWaiting) {
    if (millis() - pongGoalTime >= PONG_PAUSE) {
      pongResetBall();
    }
    return;
  }

  pongMoveBot();

  int newX = ballX + ballDX;
  int newY = ballY + ballDY;

  if (newX < 0 || newX >= WIDTH) {
    ballDX = -ballDX;
    newX = ballX + ballDX;
  }

  if (newY == HEIGHT - 1 && newX >= playerX && newX < playerX + PADDLE_W) {
    ballDY = -1;
    newY = ballY + ballDY;
  }

  if (newY == 0 && newX >= botX && newX < botX + PADDLE_W) {
    ballDY = 1;
    newY = ballY + ballDY;
  }

  if (newY < 0 || newY >= HEIGHT) {
    pongWaiting = true;
    pongGoalTime = millis();
    return;
  }

  ballX = newX;
  ballY = newY;
}

void pongUpdate() {
  if (millis() - pongLastStep >= PONG_MS) {
    pongLastStep = millis();
    pongStep();
    pongDraw();
  }
}

// Управление
void pongLeft() {
  if (playerX > 0) playerX--;
  pongDraw();
}

void pongRight() {
  if (playerX < WIDTH - PADDLE_W) playerX++;
  pongDraw();
}
