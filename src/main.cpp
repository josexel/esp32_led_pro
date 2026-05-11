#include <Arduino.h>
#include "config.h"
#include "LedController.h"

LedController led(LED_PIN);

void setup() {
    Serial.begin(115200);

    led.begin();

    Serial.println("Sistema LED Profesional Iniciado");
}

void loop() {
    led.blink(500);
}