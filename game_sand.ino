#include <Wire.h>

#define MPU_ADDR     0x68
#define SAND_STEP_MS 75

CRGB SAND_COLORS[6] = {
  CRGB::Black,
  CRGB(255, 200, 50),
  CRGB(255, 120, 20),
  CRGB(240, 220, 130),
  CRGB(210, 90, 40),
  CRGB(120, 200, 255)
};

int sand[HEIGHT][WIDTH];
bool mpuReady = false;
unsigned long lastSandStep = 0;

// Чтение акселерометра MPU-6050
void sandInitSensor() {
  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  mpuReady = (Wire.endTransmission() == 0);
}

bool sandReadTilt(int &tiltX, int &tiltY) {
  tiltX = 0;
  tiltY = 0;
  if (!mpuReady) return false;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;

  Wire.requestFrom(MPU_ADDR, 4, true);
  if (Wire.available() < 4) return false;

  int16_t rawX = (Wire.read() << 8) | Wire.read();
  int16_t rawY = (Wire.read() << 8) | Wire.read();

  tiltX = rawX / 170;
  tiltY = rawY / 170;
  return true;
}

// Управление песком и отрисовка
void sandAddBurst() {
  int added = 0;
  for (int attempt = 0; attempt < 60 && added < 18; attempt++) {
    int x = random(2, WIDTH - 2);
    int y = random(0, 4);
    if (sand[y][x] == 0) {
      sand[y][x] = random(1, 6);
      added++;
    }
  }
  sandDraw();
}

void sandClearAll() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      sand[y][x] = 0;
    }
  }
  sandDraw();
}

void sandDraw() {
  FastLED.clear();
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int c = sand[y][x];
      if (c > 0) {
        setPixel(x, y, SAND_COLORS[c]);
      }
    }
  }
  FastLED.show();
}

void sandStart() {
  sandClearAll();
  sandAddBurst();
  sandAddBurst();
  lastSandStep = millis();
}

// Физика песочницы
bool sandTryMove(int x, int y, int nx, int ny) {
  if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) return false;
  if (sand[ny][nx] != 0) return false;

  sand[ny][nx] = sand[y][x];
  sand[y][x] = 0;
  return true;
}

void sandStep(int dirX, int dirY) {
  if (dirX == 0 && dirY == 0) return;

  int startY = (dirY > 0) ? HEIGHT - 1 : 0;
  int endY   = (dirY > 0) ? -1 : HEIGHT;
  int stepY  = (dirY > 0) ? -1 : 1;

  int startX = (dirX > 0) ? WIDTH - 1 : 0;
  int endX   = (dirX > 0) ? -1 : WIDTH;
  int stepX  = (dirX > 0) ? -1 : 1;

  for (int y = startY; y != endY; y += stepY) {
    for (int x = startX; x != endX; x += stepX) {
      if (sand[y][x] == 0) continue;

      if (sandTryMove(x, y, x + dirX, y + dirY)) continue;

      if (dirX != 0 && dirY != 0) {
        if (random(0, 2) == 0) {
          if (sandTryMove(x, y, x + dirX, y)) continue;
          sandTryMove(x, y, x, y + dirY);
        } else {
          if (sandTryMove(x, y, x, y + dirY)) continue;
          sandTryMove(x, y, x + dirX, y);
        }
        continue;
      }

      if (dirY != 0) {
        int side = (random(0, 2) == 0) ? -1 : 1;
        if (!sandTryMove(x, y, x + side, y + dirY)) {
          sandTryMove(x, y, x - side, y + dirY);
        }
        continue;
      }

      if (dirX != 0) {
        int side = (random(0, 2) == 0) ? -1 : 1;
        if (!sandTryMove(x, y, x + dirX, y + side)) {
          sandTryMove(x, y, x + dirX, y - side);
        }
      }
    }
  }
}

void sandUpdate() {
  if (millis() - lastSandStep < SAND_STEP_MS) return;
  lastSandStep = millis();

  int tx = 0;
  int ty = 0;
  bool ok = sandReadTilt(tx, ty);

  int dirX = 0;
  int dirY = 0;

  if (ok) {
    if (tx > 20)  dirX = 1;
    if (tx < -20) dirX = -1;
    if (ty > 20)  dirY = 1;
    if (ty < -20) dirY = -1;
  }

  sandStep(dirX, dirY);
  sandDraw();
}
