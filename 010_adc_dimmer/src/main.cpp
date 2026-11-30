#include <Arduino.h>

#define POT_PIN     34   // Пин АЦП (ADC1)
#define LED_PIN     2    // Встроенный светодиод

const int PWM_CHANNEL = 0;
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;

unsigned long lastPrintTime = 0;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== ADC Dimmer demo ===");

    // Настраиваем PWM для светодиода
    ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);

    // GPIO 34 — вход по умолчанию, но можно явно указать
    pinMode(POT_PIN, INPUT);
}

void loop() {
    // Читаем «сырое» значение АЦП (0-4095)
    int raw = analogRead(POT_PIN);

    // Читаем напряжение в милливольтах (калиброванное значение)
    int millivolts = analogReadMilliVolts(POT_PIN);

    // Преобразуем в яркость для PWM (0-255)
    // raw: 0-4095 → brightness: 0-255
    int brightness = map(raw, 0, 4095, 0, 255);

    // Записываем в PWM
    ledcWrite(PWM_CHANNEL, brightness);

    // Выводим в монитор раз в 200 мс (чтобы не засорять)
    if (millis() - lastPrintTime >= 200) {
        lastPrintTime = millis();
        Serial.print("Raw: ");
        Serial.print(raw);
        Serial.print(" | Voltage: ");
        Serial.print(millivolts);
        Serial.print(" mV | Brightness: ");
        Serial.println(brightness);
    }

    delay(20);  // Небольшая пауза, чтобы АЦП стабилизировался
}