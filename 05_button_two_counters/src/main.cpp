#include <Arduino.h>

#define BUTTON_PIN 0    // GPIO 0 = встроенная кнопка BOOT
#define LED_PIN    2    // Встроенный синий LED

// ─── Переменные, которые меняются в ISR ───
volatile int press_count = 0;      // Счётчик нажатий (HIGH → LOW)
volatile int release_count = 0;    // Счётчик отпусканий (LOW → HIGH)
volatile unsigned long last_isr_time = 0;

const unsigned long DEBOUNCE_MS = 50;  // Антидребезг

// ─── Обработчик прерывания ───
void IRAM_ATTR button_isr() {
    unsigned long now = millis();

    // Антидребезг: игнорируем события чаще, чем раз в DEBOUNCE_MS
    if ((now - last_isr_time) < DEBOUNCE_MS) {
        return;
    }
    last_isr_time = now;

    // Разбираемся, что произошло: читаем пин внутри ISR
    if (digitalRead(BUTTON_PIN) == LOW) {
        // Пин прижат к GND → кнопка НАЖАТА
        press_count++;
    } else {
        // Пин подтянут к 3.3 В → кнопка ОТПУЩЕНА
        release_count++;
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println("=== Two Counters (CHANGE) ===");
    Serial.println("Press BOOT button!");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    // CHANGE — срабатывать на ЛЮБОЕ изменение (нажатие и отпускание)
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), button_isr, CHANGE);
}

void loop() {
    static int last_press = 0;
    static int last_release = 0;

    // Выводим только при изменении — чтобы не засорять монитор
    if (press_count != last_press || release_count != last_release) {
        last_press = press_count;
        last_release = release_count;

        Serial.print("Presses: ");
        Serial.print(press_count);
        Serial.print(" | Releases: ");
        Serial.println(release_count);

        // Мигаем LED на каждое событие
        digitalWrite(LED_PIN, HIGH);
        delay(50);
        digitalWrite(LED_PIN, LOW);
    }
}