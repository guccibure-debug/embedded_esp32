#include <Arduino.h>

#define LED_PIN 2   // Встроенный светодиод на большинстве ESP32

void setup() {
    // setup() выполняется ОДИН РАЗ при включении
    pinMode(LED_PIN, OUTPUT);   // Настраиваем пин как выход
}

void loop() {
    // loop() выполняется БЕСКОНЕЧНО  
    digitalWrite(LED_PIN, HIGH);  // LED ON

} 