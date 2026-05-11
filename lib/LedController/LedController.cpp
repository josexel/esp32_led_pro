#include <Arduino.h>
#include "LedController.h"

LedController::LedController(int pin) {
    _pin = pin;
}

void LedController::begin() {
    pinMode(_pin, OUTPUT);
}

void LedController::turnOn() {
    digitalWrite(_pin, HIGH);
}

void LedController::turnOff() {
    digitalWrite(_pin, LOW);
}

void LedController::blink(int delayTime) {
    turnOn();
    delay(delayTime);

    turnOff();
    delay(delayTime);
}