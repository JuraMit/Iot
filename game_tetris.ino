#define T_W       10
#define T_H       16
#define T_LEFT    3
#define T_FALL_MS 600
#define T_OVER_MS 3000

CRGB T_COLORS[8] = {
  CRGB::Black,
  CRGB::Cyan,
  CRGB::Yellow,
  CRGB::Purple,
  CRGB::Green,
  CRGB::Red,
  CRGB::Blue,
  CRGB::Orange
};
CRGB T_WALL = CRGB(100, 100, 100);

int T_SHAPES[7][4][2] = {
  { {-1, 0}, {0, 0}, {1, 0}, {2, 0} },
  { { 0, 0}, {1, 0}, {0, 1}, {1, 1} },
  { {-1, 0}, {0, 0}, {1, 0}, {0, 1} },
  { { 0, 0}, {1, 0}, {-1, 1}, {0, 1} },
  { {-1, 0}, {0, 0}, {0, 1}, {1, 1} },
  { {-1, 0}, {0, 0}, {1, 0}, {1, 1} },
  { {-1, 0}, {0, 0}, {1, 0}, {-1, 1} }
};

int tField[T_H][T_W];

int tCellX[4];
int tCellY[4];
int tPosX = 0;
int tPosY = 0;
int tType = 0;

unsigned long tLastFall = 0;
bool tOver = false;
unsigned long tOverTime = 0;

// Работа с фигурами и стаканом
bool tFits(int cx[], int cy[], int px, int py) {
  for (int i = 0; i < 4; i++) {
    int x = px + cx[i];
    int y = py + cy[i];
    if (x < 0 || x >= T_W) return false;
    if (y >= T_H) return false;
    if (y >= 0 && tField[y][x] != 0) return false;
  }
  return true;
}

void tNewPiece() {
  tType = random(0, 7);
  for (int i = 0; i < 4; i++) {
    tCellX[i] = T_SHAPES[tType][i][0];
    tCellY[i] = T_SHAPES[tType][i][1];
  }
  tPosX = 4;
  tPosY = 0;

  if (!tFits(tCellX, tCellY, tPosX, tPosY)) {
    tOver = true;
    tOverTime = millis();
  }
}

void tClearLines() {
  for (int y = T_H - 1; y >= 0; y--) {
    bool full = true;
    for (int x = 0; x < T_W; x++) {
      if (tField[y][x] == 0) full = false;
    }

    if (full) {
      for (int yy = y; yy > 0; yy--) {
        for (int x = 0; x < T_W; x++) {
          tField[yy][x] = tField[yy - 1][x];
        }
      }
      for (int x = 0; x < T_W; x++) {
        tField[0][x] = 0;
      }
      y++;
    }
  }
}

void tLock() {
  for (int i = 0; i < 4; i++) {
    int x = tPosX + tCellX[i];
    int y = tPosY + tCellY[i];
    if (y < 0) {
      tOver = true;
      tOverTime = millis();
      return;
    }
    tField[y][x] = tType + 1;
  }
  tClearLines();
  tNewPiece();
}

void tStepDown() {
  if (tFits(tCellX, tCellY, tPosX, tPosY + 1)) {
    tPosY++;
  } else {
    tLock();
  }
}

// Отрисовка и цикл игры
void tetrisDraw() {
  FastLED.clear();

  if (tOver && !blinkOn(tOverTime)) {
    FastLED.show();
    return;
  }

  for (int y = 0; y < T_H; y++) {
    setPixel(T_LEFT - 1, y, T_WALL);
    setPixel(T_LEFT + T_W, y, T_WALL);
  }

  for (int y = 0; y < T_H; y++) {
    for (int x = 0; x < T_W; x++) {
      if (tField[y][x] != 0) {
        setPixel(T_LEFT + x, y, T_COLORS[tField[y][x]]);
      }
    }
  }

  if (!tOver) {
    for (int i = 0; i < 4; i++) {
      setPixel(T_LEFT + tPosX + tCellX[i], tPosY + tCellY[i], T_COLORS[tType + 1]);
    }
  }

  FastLED.show();
}

void tetrisStart() {
  for (int y = 0; y < T_H; y++) {
    for (int x = 0; x < T_W; x++) {
      tField[y][x] = 0;
    }
  }
  tOver = false;
  tNewPiece();
  tLastFall = millis();
  tetrisDraw();
}

void tetrisUpdate() {
  if (tOver) {
    if (millis() - tOverTime >= T_OVER_MS) {
      tetrisStart();
    } else {
      tetrisDraw();
    }
    return;
  }

  if (millis() - tLastFall >= T_FALL_MS) {
    tLastFall = millis();
    tStepDown();
    tetrisDraw();
  }
}

// Управление
void tetrisLeft() {
  if (tOver) return;
  if (tFits(tCellX, tCellY, tPosX - 1, tPosY)) tPosX--;
  tetrisDraw();
}

void tetrisRight() {
  if (tOver) return;
  if (tFits(tCellX, tCellY, tPosX + 1, tPosY)) tPosX++;
  tetrisDraw();
}

void tetrisDown() {
  if (tOver) return;
  tStepDown();
  tLastFall = millis();
  tetrisDraw();
}

void tetrisRotate() {
  if (tOver) return;
  if (tType == 1) return;

  int newX[4];
  int newY[4];
  for (int i = 0; i < 4; i++) {
    newX[i] = -tCellY[i];
    newY[i] = tCellX[i];
  }

  if (tFits(newX, newY, tPosX, tPosY)) {
    for (int i = 0; i < 4; i++) {
      tCellX[i] = newX[i];
      tCellY[i] = newY[i];
    }
  }
  tetrisDraw();
}
