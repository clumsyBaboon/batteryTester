#pragma once
#include <GyverOLED.h>

GyverOLED<SSD1306_128x64, OLED_NO_BUFFER> oled;

namespace Display {
  void init() {
    oled.init();
    oled.clear();
    oled.home();
    oled.setScale(2);
    oled.println("by clumsy");
    oled.print("Baboon");
    delay(800);
    oled.clear();
  }
  void printMenu(const char* const menu[], const uint8_t start, const uint8_t end, const uint8_t indexSelected) {
    oled.clear();
    oled.setScale(2);
    for (int i = start; i <= end; i++) {
        if (indexSelected == i) {
            oled.rect(0, 8 * i * 2, 128, 8 * i * 2 + 16, OLED_FILL);
            oled.invertText(true);
        }
        oled.setCursor(5, i * 2);
        oled.print(menu[i]);
        oled.invertText(false);
    }
  }
  void printBattery(const uint8_t percent, const float volts, const char* name) {
    oled.clear();
    oled.setScale(2);
    oled.home();
    oled.print("Зрд ");
    oled.print(name);
    oled.println(":");
    oled.print(percent);
    oled.println('%');
    oled.print(volts);
    oled.print("V");
  }
};