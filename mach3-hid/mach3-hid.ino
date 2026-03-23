/*
 * CH Products Mach 3 — USB HID Firmware
 * Teensy 4.1 | USB Type: Serial + Keyboard + Mouse + Joystick (serialhid)
 *
 * Подключение:
 *   A0 (pin 14) — ось X (вайпер потенциометра)
 *   A1 (pin 15) — ось Y (вайпер потенциометра)
 *   pin 0       — BTN1 (рукоятка)
 *   pin 1       — BTN2 (корпус левая)
 *   pin 2       — BTN3 (корпус правая)
 *   3.3V        — левая нога потенциометров
 *   GND         — правая нога потенциометров + общий кнопок
 *
 * Режимы:
 *   Удержать BTN1 2 секунды — переключить Joystick ↔ Mouse
 *   Joystick: стандартный HID геймпад (macOS / Windows / Linux / iPad)
 *   Mouse:    оси двигают курсор, BTN2 = ЛКМ, BTN3 = ПКМ
 */

#define PIN_X     A0
#define PIN_Y     A1
#define PIN_BTN1   0
#define PIN_BTN2   1
#define PIN_BTN3   2

#define MODE_JOYSTICK 0
#define MODE_MOUSE    1

// Чувствительность мыши (пикселей за цикл при максимальном отклонении)
#define MOUSE_SPEED   10

// Мёртвая зона по центру (0–511, чем больше — тем больше люфт в центре)
#define DEADZONE      40

int mode = MODE_JOYSTICK;

// Калибровка центра
int centerX = 512;
int centerY = 512;

// Удержание BTN2 + BTN3 одновременно для смены режима
unsigned long comboStartTime = 0;
bool comboActive     = false;
bool modeSwitched    = false;

void setup() {
  analogReadResolution(12);  // 0–4095
  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);
  pinMode(PIN_BTN3, INPUT_PULLUP);
  Joystick.useManualSend(true);

  // Калибровка центра — держи джойстик в покое при включении
  long sumX = 0, sumY = 0;
  for (int i = 0; i < 32; i++) {
    sumX += analogRead(PIN_X);
    sumY += analogRead(PIN_Y);
    delay(5);
  }
  centerX = (sumX / 32) >> 2;  // 0–1023
  centerY = (sumY / 32) >> 2;
}

// Применить мёртвую зону к значению -512..511
int applyDeadzone(int val) {
  if (abs(val) < DEADZONE) return 0;
  return val;
}

void loop() {
  unsigned long now = millis();

  // Читаем оси относительно откалиброванного центра
  int rawX = -((analogRead(PIN_X) >> 2) - centerX);  // X инвертирован
  int rawY =  ((analogRead(PIN_Y) >> 2) - centerY);

  int axisX = applyDeadzone(rawX);
  int axisY = applyDeadzone(rawY);

  bool btn1 = !digitalRead(PIN_BTN1);
  bool btn2 = !digitalRead(PIN_BTN2);
  bool btn3 = !digitalRead(PIN_BTN3);

  // Смена режима: удержать BTN2 + BTN3 одновременно 2 секунды
  bool combo = btn2 && btn3;
  if (combo && !comboActive) {
    comboStartTime = now;
    modeSwitched   = false;
    comboActive    = true;
  }
  if (!combo) comboActive = false;
  if (combo && !modeSwitched && (now - comboStartTime) >= 2000) {
    mode = (mode == MODE_JOYSTICK) ? MODE_MOUSE : MODE_JOYSTICK;
    modeSwitched = true;
    for (int i = 1; i <= 3; i++) Joystick.button(i, false);
    Joystick.send_now();
    Mouse.release(MOUSE_LEFT);
    Mouse.release(MOUSE_RIGHT);
  }

  if (mode == MODE_JOYSTICK) {
    // Joystick: оси 0–1023, центр = 512
    Joystick.X(axisX + 512);
    Joystick.Y(axisY + 512);
    Joystick.button(1, btn1);
    Joystick.button(2, btn2);
    Joystick.button(3, btn3);
    Joystick.send_now();

  } else {
    // Mouse: оси → скорость курсора
    int moveX = map(axisX, -512, 511, -MOUSE_SPEED, MOUSE_SPEED);
    int moveY = map(axisY, -512, 511, -MOUSE_SPEED, MOUSE_SPEED);
    if (axisX != 0 || axisY != 0) Mouse.move(moveX, moveY, 0);

    if (btn1 || btn3) Mouse.press(MOUSE_LEFT);  else Mouse.release(MOUSE_LEFT);
    if (btn2)         Mouse.press(MOUSE_RIGHT); else Mouse.release(MOUSE_RIGHT);
  }

  delay(10);
}
