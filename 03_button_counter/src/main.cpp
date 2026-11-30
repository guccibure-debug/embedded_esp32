#include <Arduino.h>

#define BUTTON_PIN 0    // GPIO 0 = встроенная кнопка BOOT
#define LED_PIN    2    // Встроенный синий LED

int press_count = 0; // Счётчик нажатий
int last_state = HIGH; // Предыдущее состояние кнопки
unsigned long last_press_time = 0; // Время последнего нажатия
const unsigned long DEBOUNCE_MS = 50;// Антидребезг: 50 мс

void setup() {
    Serial.begin(115200); // Скорость Serial-порта
    delay(500); // Пауза, чтобы Serial успел запуститься
    Serial.println("=== Button Counter (BOOT) ===");
    Serial.println("Press the BOOT button!");

    pinMode(BUTTON_PIN, INPUT_PULLUP);  // Внутренний подтягивающий резистор
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    int current_state = digitalRead(BUTTON_PIN);
    unsigned long now = millis();

    if (current_state != last_state && (now - last_press_time) > DEBOUNCE_MS) {
        last_press_time = now;

        if (current_state == LOW) {   // Нажатие (pull-up = LOW)
            press_count++;
            Serial.print("Press #");
            Serial.println(press_count);

            digitalWrite(LED_PIN, HIGH);
            delay(100);
            digitalWrite(LED_PIN, LOW);
        }
    }

    last_state = current_state;
}