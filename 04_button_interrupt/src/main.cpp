#include <Arduino.h>

#define BUTTON_PIN 0    // GPIO 0 = встроенная кнопка BOOT
#define LED_PIN    2    // Встроенный синий LED

// ─── Переменные, которые меняются в ISR ───
// volatile — обязательно! Без него компилятор может "закэшировать"
// значение и не заметить, что ISR его изменила.
volatile int press_count = 0;
volatile unsigned long last_isr_time = 0;

const unsigned long DEBOUNCE_MS = 200;  // Антидребезг в ISR
 
// ─── Обработчик прерывания ───
// IRAM_ATTR — размещает функцию в быстрой памяти (обязательно для ESP32).
// Должна быть максимально короткой: только счётчик и время.
void IRAM_ATTR button_isr() {
    unsigned long now = millis();

    // Антидребезг: игнорируем повторные срабатывания в течение 200 мс
    if ((now - last_isr_time) > DEBOUNCE_MS) {
      last_isr_time = now;
      press_count = press_count+1;
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println("=== Button Interrupt (BOOT) ===");
    Serial.println("Press BOOT button!");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    // Регистрируем прерывание:
    // digitalPinToInterrupt(0) — преобразует номер пина в номер прерывания
    // button_isr              — наша функция-обработчик
    // FALLING                 — срабатывать при переходе HIGH → LOW (нажатие)
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), button_isr, CHANGE);
}

void loop() {
    // Эта переменная хранит последнее выведенное значение
    static int last_printed = 0;

    // Если счётчик изменился — выводим в монитор
    if (press_count != last_printed) {
        last_printed = press_count;

        Serial.print("Press #");
        Serial.println(press_count);

        // Мигаем LED для индикации
        digitalWrite(LED_PIN, HIGH);
        delay(100);
        digitalWrite(LED_PIN, LOW);
    }

    // Здесь может быть ЛЮБАЯ долгая задача.
    // Попробуй раскомментировать строку ниже — кнопка всё равно будет работать!
    // delay(3000);
}