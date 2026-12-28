#pragma once
#include <GyverOLED.h>
#include "Algo.hpp"

GyverOLED<SSD1306_128x64, OLED_NO_BUFFER> oled;

namespace Display {
    size_t utf8_len(const char* const str) {
        size_t count = 0;
        const char* left = str;
        while (*left != '\0') {
            if ((*left & 0xC0) != 0x80) count++;
            left++;
        }
        return count;
    }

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
    void printMiddle(const char* text, uint8_t row, uint8_t scale, bool invert = false) {
        int16_t charW = 6 * scale;
        uint8_t charH = 8 * scale;
        int16_t textW = utf8_len(text) * charW;
        int16_t x;
        if (128 - textW < 0) x = 0;
        else x = (128 - textW) / 2;

        oled.setScale(scale);
        oled.rect(0, row * 8, 128, row * 8 + charH, invert ? OLED_FILL : OLED_CLEAR);
        oled.invertText(invert);
        oled.setCursor(x, row);
        oled.print(text);
        oled.invertText(false);
    }
    void printMiddle(const uint8_t val, uint8_t row, uint8_t scale, bool invert = false) {
        char str[4];
        snprintf(str, sizeof(str), "%u", val);
        printMiddle(str, row, scale, invert);
    }
    void printMiddle(const float val, uint8_t row, uint8_t scale, bool invert = false) {
        char str[5];
        dtostrf(val, 3, 2, str);
        printMiddle(str, row, scale, invert);
    }
    void clear() { oled.clear(); }
    void setBrightness(uint8_t brightness) { oled.setContrast(brightness); }
    void printTesting() {
        oled.clear();
        const char* const str = "Тест";
        printMiddle(str, 0, 3);
    }
    template <size_t sizeB> void printResult(const float* mass, const size_t size, const Pt (&bAA)[sizeB]) {
        const float& min = *Algos::findMin(mass, size);
        const float& max = *Algos::findMax(mass, size);
        const float avg = Algos::findAverage(mass, size);
        const uint8_t percents = Algos::socFromVoltage(bAA, avg * 1000);
        char percentsC[5]; snprintf(percentsC, sizeof(percentsC), "%u%%", percents);

        oled.clear();
        oled.setScale(2);
        oled.home();
        oled.print("Мин: "); oled.print(min); oled.println("V");
        oled.print("Макс:"); oled.print(max); oled.println("V");
        oled.print("Срдн:"); oled.print(avg); oled.print("V");
        printMiddle(percentsC, 6, 2);
    }
};