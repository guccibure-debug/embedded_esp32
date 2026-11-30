#include <Arduino.h>

#define LED_PIN 2

// Настройки ШИМ
const int PWM_FREQ = 5000;      // 5 кГц — глаз не видит мерцания
const int PWM_RESOLUTION = 8;   // 8 бит = 0..255
const int PWM_CHANNEL = 0;      // Канал LEDC (0..15)

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("=== PWM Breathing ===");

    // Новый API ESP32 Arduino 3.x:
    // Привязываем пин к каналу ШИМ с заданной частотой и разрешением
    ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);
}

void loop() {
    // Плавно увеличиваем яркость: 0 → 255
    for (int duty = 0; duty <= 255; duty++) {
        ledcWrite(LED_PIN, duty);   // Новый API: ledcWrite(pin, duty)
        delay(5);                    // 5 мс на шаг → ~1.3 сек на полный цикл
    }

    // Плавно уменьшаем: 255 → 0
    for (int duty = 255; duty >= 0; duty--) {
        ledcWrite(LED_PIN, duty);
        delay(5);
    }
}