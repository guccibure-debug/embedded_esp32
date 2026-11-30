#include <Arduino.h>

#define LED_PIN    2
#define BUTTON_PIN 0

const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;

volatile int brightness = 0;          // Текущая яркость (0..255)
volatile bool button_pressed = false; // Флаг нажатия
volatile unsigned long last_isr_time = 0;
const unsigned long DEBOUNCE_MS = 50;

void IRAM_ATTR button_isr() {
    unsigned long now = millis();
    if ((now - last_isr_time) < DEBOUNCE_MS) return;
    last_isr_time = now;

    if (digitalRead(BUTTON_PIN) == LOW) {
        button_pressed = true;
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("=== PWM Button Control ===");
    Serial.println("Press BOOT to change brightness");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);
    ledcWrite(LED_PIN, 0);

    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), button_isr, FALLING);
}

void loop() {
    if (button_pressed) {
        button_pressed = false;

        // Увеличиваем яркость на 25, по кругу 0..255
        brightness += 25;
        if (brightness > 255) brightness = 0;

        ledcWrite(LED_PIN, brightness);

        Serial.print("Brightness: ");
        Serial.println(brightness);
    }

    // Здесь может быть любая другая логика — кнопка работает независимо
}