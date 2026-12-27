#pragma once
#include <Arduino.h>

class Mosfet {
private:
    const uint8_t pin;
public:
    Mosfet(uint8_t pin) : pin(pin) {
        pinMode(pin, OUTPUT);
    }
    void mosfetOn() const {
        digitalWrite(pin, HIGH);
    }
    void mosfetOff() const {
        digitalWrite(pin, LOW);
    }
};