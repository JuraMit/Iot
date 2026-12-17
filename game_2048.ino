#define G_WIN_MS  4000
#define G_OVER_MS 3000

CRGB G_COLORS[12] = {
  CRGB::Black,
  CRGB(0, 0, 255),
  CRGB(0, 255, 255),
  CRGB(0, 255, 0),
  CRGB(128, 255, 0),
  CRGB(255, 255, 0),
  CRGB(255, 100, 0),
  CRGB(255, 0, 0),
  CRGB(255, 0, 100),
  CRGB(255, 0, 255),
  CRGB(100, 0, 255),
  CRGB(255, 255, 255)
};

int g[4][4];
bool gWon = false;
bool gOver = false;
unsigned long gEndTime = 0;

// Добавление плитки и отрисовка
void gAddTile() {
  int empty = 0;
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (g[r][c] == 0) empty++;
    }
  }
  if (empty == 0) return;

  int target = random(0, empty);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (g[r][c] == 0) {
        if (target == 0) {
          if (random(0, 10) == 0) g[r][c] = 2;
          else                    g[r][c] = 1;
          return;
        }
        target--;
      }
    }
  }
}

void g2048Draw() {
  FastLED.clear();

  if (gOver && !blinkOn(gEndTime)) {
    FastLED.show();
    return;
  }

  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (g[r][c] == 0) continue;
      for (int dy = 0; dy < 3; dy++) {
        for (int dx = 0; dx < 3; dx++) {
          setPixel(c * 4 + dx, r * 4 + dy, G_COLORS[g[r][c]]);
        }
      }
    }
  }

  FastLED.show();
}

void g2048Start() {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      g[r][c] = 0;
    }
  }
  gWon = false;
  gOver = false;
  gAddTile();
  gAddTile();
  g2048Draw();
}

// Сдвиг и слияние линий
void gReadLine(int dir, int i, int line[]) {
  for (int k = 0; k < 4; k++) {
    if (dir == DIR_LEFT)  line[k] = g[i][k];
    if (dir == DIR_RIGHT) line[k] = g[i][3 - k];
    if (dir == DIR_UP)    line[k] = g[k][i];
    if (dir == DIR_DOWN)  line[k] = g[3 - k][i];
  }
}

void gWriteLine(int dir, int i, int line[]) {
  for (int k = 0; k < 4; k++) {
    if (dir == DIR_LEFT)  g[i][k]     = line[k];
    if (dir == DIR_RIGHT) g[i][3 - k] = line[k];
    if (dir == DIR_UP)    g[k][i]     = line[k];
    if (dir == DIR_DOWN)  g[3 - k][i] = line[k];
  }
}

bool gSlideLine(int line[]) {
  int result[4] = {0, 0, 0, 0};
  int count = 0;
  int last = 0;

  for (int k = 0; k < 4; k++) {
    int v = line[k];
    if (v == 0) continue;

    if (v == last) {
      result[count - 1] = v + 1;
      if (v + 1 == 11) gWon = true;
      last = 0;
    } else {
      result[count] = v;
      count++;
      last = v;
    }
  }

  bool changed = false;
  for (int k = 0; k < 4; k++) {
    if (line[k] != result[k]) changed = true;
    line[k] = result[k];
  }
  return changed;
}

bool gCanMove() {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (g[r][c] == 0) return true;
      if (c < 3 && g[r][c] == g[r][c + 1]) return true;
      if (r < 3 && g[r][c] == g[r + 1][c]) return true;
    }
  }
  return false;
}

// Ход и цикл игры
void g2048Move(int dir) {
  if (gWon || gOver) return;

  bool changed = false;
  for (int i = 0; i < 4; i++) {
    int line[4];
    gReadLine(dir, i, line);
    if (gSlideLine(line)) changed = true;
    gWriteLine(dir, i, line);
  }

  if (changed) gAddTile();

  if (gWon) {
    gEndTime = millis();
  } else if (!gCanMove()) {
    gOver = true;
    gEndTime = millis();
  }

  g2048Draw();
}

void g2048Update() {
  if (gWon) {
    if (millis() - gEndTime >= G_WIN_MS) {
      g2048Start();
    } else {
      fill_rainbow(leds, NUM_LEDS, millis() / 10, 8);
      FastLED.show();
    }
    return;
  }

  if (gOver) {
    if (millis() - gEndTime >= G_OVER_MS) {
      g2048Start();
    } else {
      g2048Draw();
    }
  }
}
