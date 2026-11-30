#include <Arduino.h>

// Пины
const int RED_PIN    = 2;
const int YELLOW_PIN = 4;
const int GREEN_PIN  = 5;

// Настройки ШИМ
const int PWM_FREQ  = 5000;
const int PWM_RES   = 8;

// Тайминги
const int FADE_STEP_MS = 5;
const int BLINK_MS     = 200;
const int BLINK_COUNT  = 3;

// ---------- Прототипы (forward declarations) ----------
void fadeIn(int pin, int durationMs);
void fadeOut(int pin, int durationMs);
void blinkYellow(int count, int onMs);

// ---------- setup / loop ----------
void setup() {
  pinMode(YELLOW_PIN, OUTPUT);
  digitalWrite(YELLOW_PIN, LOW);

  ledcAttach(RED_PIN,   PWM_FREQ, PWM_RES);
  ledcAttach(GREEN_PIN, PWM_FREQ, PWM_RES);
  ledcWrite(RED_PIN,   0);
  ledcWrite(GREEN_PIN, 0);
}

void loop() {
  // Красный
  fadeIn(RED_PIN, 1000);
  delay(2000);
  fadeOut(RED_PIN, 1000);

  // Жёлтый
  blinkYellow(BLINK_COUNT, BLINK_MS);

  // Зелёный
  fadeIn(GREEN_PIN, 1000);
  delay(2000);
  fadeOut(GREEN_PIN, 1000);

  delay(300);
}

// ---------- Реализация ----------
void fadeIn(int pin, int durationMs) {
  int steps = durationMs / FADE_STEP_MS;
  for (int i = 0; i <= steps; i++) {
    int duty = map(i, 0, steps, 0, 255);
    ledcWrite(pin, duty);
    delay(FADE_STEP_MS);
  }
  ledcWrite(pin, 255);
}

void fadeOut(int pin, int durationMs) {
  int steps = durationMs / FADE_STEP_MS;
  for (int i = 0; i <= steps; i++) {
    int duty = map(i, 0, steps, 255, 0);
    ledcWrite(pin, duty);
    delay(FADE_STEP_MS);
  }
  ledcWrite(pin, 0);
}

void blinkYellow(int count, int onMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(YELLOW_PIN, HIGH);
    delay(onMs);
    digitalWrite(YELLOW_PIN, LOW);
    delay(onMs);
  }
}