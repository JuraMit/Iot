// Главное меню
const char MENU_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Матрица</title>
  <style>
    body { margin: 0; min-height: 100vh; display: flex; flex-direction: column;
           align-items: center; justify-content: center; gap: 20px;
           background: #111; font-family: sans-serif; }
    a    { width: 280px; padding: 24px 0; font-size: 32px; text-align: center;
           color: #fff; border-radius: 16px; text-decoration: none; }
  </style>
</head>
<body>
  <a href="/pong"   style="background:#2a9d4b">PONG</a>
  <a href="/tetris" style="background:#d8743a">Тетрис</a>
  <a href="/2048"   style="background:#b8962e">2048</a>
  <a href="/draw"   style="background:#3a6fd8">Рисование</a>
  <a href="/sand"   style="background:#8a5ad8">Песочница</a>
</body>
</html>
)html";

// Страница PONG
const char PONG_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>PONG</title>
  <style>
    body   { margin: 0; height: 100vh; display: flex; flex-direction: column;
             background: #111; font-family: sans-serif;
             user-select: none; -webkit-user-select: none; }
    .back  { margin: 10px; padding: 14px; font-size: 22px; text-align: center;
             color: #fff; background: #555; border-radius: 12px; text-decoration: none; }
    .row   { flex: 1; display: flex; }
    button { flex: 1; margin: 10px; font-size: 80px; color: #fff;
             background: #2a9d4b; border: none; border-radius: 16px;
             touch-action: none; -webkit-touch-callout: none; }
    button:active { background: #1f7a39; }
  </style>
</head>
<body>
  <a class="back" href="/">&larr; Меню</a>

  <div class="row">
    <button onpointerdown="press('left')"  onpointerup="release()" onpointerleave="release()">&#9664;</button>
    <button onpointerdown="press('right')" onpointerup="release()" onpointerleave="release()">&#9654;</button>
  </div>

  <script>
    var timer = null;

    function send(dir) {
      fetch('/' + dir);
    }

    function press(dir) {
      send(dir);
      clearInterval(timer);
      timer = setInterval(function() { send(dir); }, 100);
    }

    function release() {
      clearInterval(timer);
    }

    document.oncontextmenu = function() { return false; };
  </script>
</body>
</html>
)html";

// Страница Тетрис
const char TETRIS_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>Тетрис</title>
  <style>
    body   { margin: 0; height: 100vh; display: flex; flex-direction: column;
             background: #111; font-family: sans-serif;
             user-select: none; -webkit-user-select: none; }
    .back  { margin: 10px; padding: 14px; font-size: 22px; text-align: center;
             color: #fff; background: #555; border-radius: 12px; text-decoration: none; }
    .pad   { flex: 1; display: grid; grid-template-columns: 1fr 1fr 1fr;
             grid-template-rows: 1fr 1fr 1fr; gap: 10px; padding: 10px; }
    button { font-size: 60px; color: #fff; background: #d8743a; border: none;
             border-radius: 16px; touch-action: none; -webkit-touch-callout: none; }
    button:active { background: #a8562a; }
  </style>
</head>
<body>
  <a class="back" href="/">&larr; Меню</a>

  <div class="pad">
    <div></div>
    <button onpointerdown="send('up')">&#10227;</button>
    <div></div>

    <button onpointerdown="send('left')">&#9664;</button>
    <div></div>
    <button onpointerdown="send('right')">&#9654;</button>

    <div></div>
    <button onpointerdown="send('down')">&#9660;</button>
    <div></div>
  </div>

  <script>
    function send(dir) {
      fetch('/' + dir);
    }
    document.oncontextmenu = function() { return false; };
  </script>
</body>
</html>
)html";

// Страница 2048
const char G2048_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>2048</title>
  <style>
    body   { margin: 0; height: 100vh; display: flex; flex-direction: column;
             background: #111; font-family: sans-serif; color: #fff;
             user-select: none; -webkit-user-select: none; }
    .back  { margin: 10px; padding: 14px; font-size: 22px; text-align: center;
             color: #fff; background: #555; border-radius: 12px; text-decoration: none; }
    .pad   { flex: 1; display: grid; grid-template-columns: 1fr 1fr 1fr;
             grid-template-rows: 1fr 1fr 1fr; gap: 10px; padding: 10px; }
    button { font-size: 60px; color: #fff; background: #b8962e; border: none;
             border-radius: 16px; touch-action: none; -webkit-touch-callout: none; }
    button:active { background: #8a7022; }
    .legend { display: flex; flex-wrap: wrap; justify-content: center;
              gap: 8px; padding: 10px; font-size: 14px; }
    .item   { display: flex; flex-direction: column; align-items: center; width: 40px; }
    .item span { width: 28px; height: 28px; border-radius: 4px; margin-bottom: 4px; }
  </style>
</head>
<body>
  <a class="back" href="/">&larr; Меню</a>

  <div class="pad">
    <div></div>
    <button onpointerdown="send('up')">&#9650;</button>
    <div></div>

    <button onpointerdown="send('left')">&#9664;</button>
    <div></div>
    <button onpointerdown="send('right')">&#9654;</button>

    <div></div>
    <button onpointerdown="send('down')">&#9660;</button>
    <div></div>
  </div>

  <div class="legend">
    <div class="item"><span style="background:#0000ff"></span>2</div>
    <div class="item"><span style="background:#00ffff"></span>4</div>
    <div class="item"><span style="background:#00ff00"></span>8</div>
    <div class="item"><span style="background:#80ff00"></span>16</div>
    <div class="item"><span style="background:#ffff00"></span>32</div>
    <div class="item"><span style="background:#ff6400"></span>64</div>
    <div class="item"><span style="background:#ff0000"></span>128</div>
    <div class="item"><span style="background:#ff0064"></span>256</div>
    <div class="item"><span style="background:#ff00ff"></span>512</div>
    <div class="item"><span style="background:#6400ff"></span>1024</div>
    <div class="item"><span style="background:#ffffff"></span>2048</div>
  </div>

  <script>
    function send(dir) {
      fetch('/' + dir);
    }
    document.oncontextmenu = function() { return false; };
  </script>
</body>
</html>
)html";

// Страница Рисование
const char DRAW_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>Рисование</title>
  <style>
    body   { margin: 0; padding: 10px; background: #111; font-family: sans-serif;
             color: #fff; display: flex; flex-direction: column; align-items: center; }
    .top   { display: flex; gap: 10px; width: 100%; max-width: 500px; margin-bottom: 10px; }
    .back  { flex: 1; padding: 14px; font-size: 20px; text-align: center;
             color: #fff; background: #555; border-radius: 12px; text-decoration: none; }
    .clear { flex: 1; padding: 14px; font-size: 20px; color: #fff;
             background: #b03030; border: none; border-radius: 12px; }
    input  { width: 70px; height: 56px; border: none; border-radius: 12px; padding: 0; }
    #grid  { display: grid; grid-template-columns: repeat(16, 1fr);
             width: 95vw; max-width: 500px; aspect-ratio: 1; gap: 2px; }
    .cell  { background: #000; border: 1px solid #333; }
  </style>
</head>
<body>
  <div class="top">
    <a class="back" href="/">&larr; Меню</a>
    <button class="clear" onclick="clearAll()">Очистить</button>
    <input type="color" id="color" value="#ff0000">
  </div>

  <div id="grid"></div>

  <script>
    var grid = document.getElementById('grid');

    for (var y = 0; y < 16; y++) {
      for (var x = 0; x < 16; x++) {
        var cell = document.createElement('div');
        cell.className = 'cell';
        cell.dataset.x = x;
        cell.dataset.y = y;
        cell.onclick = paint;
        grid.appendChild(cell);
      }
    }

    function paint() {
      var color = document.getElementById('color').value;
      this.style.background = color;
      fetch('/pixel?x=' + this.dataset.x + '&y=' + this.dataset.y + '&c=' + color.substring(1));
    }

    function clearAll() {
      fetch('/clear');
      var cells = document.getElementsByClassName('cell');
      for (var i = 0; i < cells.length; i++) {
        cells[i].style.background = '#000';
      }
    }
  </script>
</body>
</html>
)html";

// Страница Песочница
const char SAND_PAGE[] = R"html(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>Песочница</title>
  <style>
    body   { margin: 0; padding: 12px; background: #111; font-family: sans-serif;
             color: #fff; display: flex; flex-direction: column; gap: 14px; }
    .back  { display: block; padding: 14px; font-size: 22px; text-align: center;
             color: #fff; background: #555; border-radius: 12px; text-decoration: none; }
    button { padding: 20px; font-size: 22px; color: #fff; border: none;
             border-radius: 14px; }
    .add   { background: #8a5ad8; }
    .clear { background: #b03030; }
    p      { margin: 0; color: #bbb; font-size: 16px; line-height: 1.4; }
  </style>
</head>
<body>
  <a class="back" href="/">&larr; Меню</a>
  <button class="add" onclick="fetch('/sand_spawn')">Добавить песок</button>
  <button class="clear" onclick="fetch('/clear')">Очистить</button>
  <p>Наклоняй датчик MPU-6050 — песок будет ссыпаться в сторону наклона.</p>
</body>
</html>
)html";

// Обработчики маршрутов
void handleMenu() {
  setMode(MODE_MENU);
  server.send(200, "text/html", MENU_PAGE);
}

void handlePong() {
  setMode(MODE_PONG);
  pongStart();
  server.send(200, "text/html", PONG_PAGE);
}

void handleTetris() {
  setMode(MODE_TETRIS);
  tetrisStart();
  server.send(200, "text/html", TETRIS_PAGE);
}

void handleG2048() {
  setMode(MODE_G2048);
  g2048Start();
  server.send(200, "text/html", G2048_PAGE);
}

void handleDraw() {
  setMode(MODE_DRAW);
  server.send(200, "text/html", DRAW_PAGE);
}

void handleSand() {
  setMode(MODE_SAND);
  sandStart();
  server.send(200, "text/html", SAND_PAGE);
}

void handleSandSpawn() {
  if (mode == MODE_SAND) {
    sandAddBurst();
  }
  server.send(200, "text/plain", "ok");
}

// Обработчики кнопок из браузера
void handleLeft() {
  if (mode == MODE_PONG)   pongLeft();
  if (mode == MODE_TETRIS) tetrisLeft();
  if (mode == MODE_G2048)  g2048Move(DIR_LEFT);
  server.send(200, "text/plain", "ok");
}

void handleRight() {
  if (mode == MODE_PONG)   pongRight();
  if (mode == MODE_TETRIS) tetrisRight();
  if (mode == MODE_G2048)  g2048Move(DIR_RIGHT);
  server.send(200, "text/plain", "ok");
}

void handleUp() {
  if (mode == MODE_TETRIS) tetrisRotate();
  if (mode == MODE_G2048)  g2048Move(DIR_UP);
  server.send(200, "text/plain", "ok");
}

void handleDown() {
  if (mode == MODE_TETRIS) tetrisDown();
  if (mode == MODE_G2048)  g2048Move(DIR_DOWN);
  server.send(200, "text/plain", "ok");
}

// Рисование и очистка
void handlePixel() {
  int x = server.arg("x").toInt();
  int y = server.arg("y").toInt();
  String c = server.arg("c");
  long color = strtol(c.c_str(), NULL, 16);

  setPixel(x, y, CRGB(color));
  FastLED.show();
  server.send(200, "text/plain", "ok");
}

void handleClear() {
  if (mode == MODE_SAND) {
    sandClearAll();
  } else {
    FastLED.clear(true);
  }
  server.send(200, "text/plain", "ok");
}
