#pragma once
#include <Arduino.h>

class Button {
private:
    const uint8_t pin;
public:
    Button(uint8_t pin) : pin(pin) {
        pinMode(pin, INPUT_PULLUP);
    }

    bool getBtn() const {
        return !digitalRead(pin);
    }
};