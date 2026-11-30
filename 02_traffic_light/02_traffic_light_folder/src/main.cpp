#include <Arduino.h>

#define LED_RED    2
#define LED_YELLOW 4
#define LED_GREEN  5

void all_off() {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, LOW);
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println("=== Traffic Light v1.0 ===");

    pinMode(LED_RED, OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);

    all_off();
}

void loop() {
    // Фаза 1: красный — 3 сек
    Serial.println("RED ON");
    delay(1000);
    digitalWrite(LED_RED, HIGH);
    delay(2000);

    // Фаза 2: красный + жёлтый — 1 сек
    Serial.println("RED + YELLOW ON");
    digitalWrite(LED_YELLOW, HIGH);
    delay(1000);

    // Фаза 3: зелёный — 3 сек
    Serial.println("GREEN ON");
    digitalWrite(LED_GREEN, HIGH);
    delay(2000);

    // Фаза 4: жёлтый — 1 сек
    Serial.println("YELLOW ON");
    digitalWrite(LED_YELLOW, HIGH);
    delay(1000);
    all_off();
}