#include <Arduino.h>

#define LED_PIN 2

volatile bool led_state = false;
hw_timer_t *timer = NULL;

// Обработчик прерывания таймера
void IRAM_ATTR onTimer() {
    led_state = !led_state;
    digitalWrite(LED_PIN, led_state ? HIGH : LOW);
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("=== Hardware Timer Blink (Core 3.x) ===");

    pinMode(LED_PIN, OUTPUT);

    // 1. Создаём таймер с частотой 1 000 000 Гц (1 МГц = 1 тик/мкс)
    //    В Core 3.x делитель рассчитывается автоматически.
    timer = timerBegin(1000000);

    // 2. Привязываем обработчик (без третьего аргумента)
    timerAttachInterrupt(timer, &onTimer);

    // 3. Настраиваем аларм: 500000 тиков = 500 мс, автоперезапуск, без ограничения повторов (0)
    //    Функция timerAlarm заменила собой timerAlarmWrite + timerAlarmEnable.
    timerAlarm(timer, 500000, true, 0);

    Serial.println("Timer started, LED blinks every 500 ms");
}

void loop() {
    // loop() свободен
}