#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

class LedController {
public:
    LedController(int pin);

    void begin();
    void turnOn();
    void turnOff();
    void blink(int delayTime);

private:
    int _pin;
};

#endif