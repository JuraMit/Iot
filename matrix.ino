#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <FastLED.h>

// Настройки Wi-Fi
const char* WIFI_NAME     = "iPhone urami";
const char* WIFI_PASSWORD = "66766766";

// Настройки матрицы
#define DATA_PIN    13
#define WIDTH       16
#define HEIGHT      16
#define NUM_LEDS    256
#define BRIGHTNESS  10

// Физические кнопки (вторая ножка каждой кнопки на GND)
#define BTN_LEFT    14
#define BTN_RIGHT   27
#define BTN_UP      26
#define BTN_DOWN    25
#define PONG_BTN_MS 90
#define GAME_BTN_MS 220

// Ориентация матрицы
const bool SERPENTINE = true;
const bool SWAP_XY    = true;
const bool FLIP_X     = false;
const bool FLIP_Y     = false;

// Режимы работы
#define MODE_MENU   0
#define MODE_PONG   1
#define MODE_TETRIS 2
#define MODE_G2048  3
#define MODE_DRAW   4
#define MODE_SAND   5

// Направления
#define DIR_LEFT  0
#define DIR_RIGHT 1
#define DIR_UP    2
#define DIR_DOWN  3

// Общие переменные
CRGB leds[NUM_LEDS];
WebServer server(80);
int mode = MODE_MENU;

unsigned long lastBtnLeft  = 0;
unsigned long lastBtnRight = 0;
unsigned long lastBtnUp    = 0;
unsigned long lastBtnDown  = 0;

// Координаты (x, y) в индекс светодиода
int XY(int x, int y) {
  if (FLIP_X) x = WIDTH - 1 - x;
  if (FLIP_Y) y = HEIGHT - 1 - y;

  if (SWAP_XY) {
    int temp = x;
    x = y;
    y = temp;
  }

  if (SERPENTINE && y % 2 == 1) {
    return y * WIDTH + (WIDTH - 1 - x);
  }
  return y * WIDTH + x;
}

// Отрисовка одной точки и служебные функции
void setPixel(int x, int y, CRGB color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
  leds[XY(x, y)] = color;
}

void setMode(int newMode) {
  mode = newMode;
  FastLED.clear(true);
}

bool blinkOn(unsigned long startTime) {
  return ((millis() - startTime) / 250) % 2 == 0;
}

// Тест углов при старте
void showCorners() {
  FastLED.clear();
  setPixel(0, 0, CRGB::Red);
  setPixel(WIDTH - 1, 0, CRGB::Green);
  setPixel(0, HEIGHT - 1, CRGB::Blue);
  FastLED.show();
  delay(3000);
  FastLED.clear(true);
}

// Обработка физических кнопок
bool canPressBtn(unsigned long &lastTime) {
  unsigned long now = millis();
  unsigned long waitMs = (mode == MODE_PONG) ? PONG_BTN_MS : GAME_BTN_MS;
  if (now - lastTime < waitMs) return false;
  lastTime = now;
  return true;
}

void checkButtons() {
  if (digitalRead(BTN_LEFT) == LOW && canPressBtn(lastBtnLeft)) {
    if (mode == MODE_PONG)   pongLeft();
    if (mode == MODE_TETRIS) tetrisLeft();
    if (mode == MODE_G2048)  g2048Move(DIR_LEFT);
  }

  if (digitalRead(BTN_RIGHT) == LOW && canPressBtn(lastBtnRight)) {
    if (mode == MODE_PONG)   pongRight();
    if (mode == MODE_TETRIS) tetrisRight();
    if (mode == MODE_G2048)  g2048Move(DIR_RIGHT);
  }

  if (digitalRead(BTN_UP) == LOW && canPressBtn(lastBtnUp)) {
    if (mode == MODE_TETRIS) tetrisRotate();
    if (mode == MODE_G2048)  g2048Move(DIR_UP);
  }

  if (digitalRead(BTN_DOWN) == LOW && canPressBtn(lastBtnDown)) {
    if (mode == MODE_TETRIS) tetrisDown();
    if (mode == MODE_G2048)  g2048Move(DIR_DOWN);
  }
}

// setup и loop
void setup() {
  Serial.begin(115200);

  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_UP,    INPUT_PULLUP);
  pinMode(BTN_DOWN,  INPUT_PULLUP);

  sandInitSensor();

  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 3000);
  showCorners();

  Serial.print("Wi-Fi: ");
  Serial.println(WIFI_NAME);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP: http://");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("pong")) {
    Serial.println("mDNS: http://pong.local");
  }

  server.on("/",           handleMenu);
  server.on("/pong",       handlePong);
  server.on("/tetris",     handleTetris);
  server.on("/2048",       handleG2048);
  server.on("/draw",       handleDraw);
  server.on("/sand",       handleSand);
  server.on("/sand_spawn", handleSandSpawn);

  server.on("/left",       handleLeft);
  server.on("/right",      handleRight);
  server.on("/up",         handleUp);
  server.on("/down",       handleDown);

  server.on("/pixel",      handlePixel);
  server.on("/clear",      handleClear);
  server.begin();
}

void loop() {
  server.handleClient();
  checkButtons();

  if (mode == MODE_PONG)   pongUpdate();
  if (mode == MODE_TETRIS) tetrisUpdate();
  if (mode == MODE_G2048)  g2048Update();
  if (mode == MODE_SAND)   sandUpdate();
}
