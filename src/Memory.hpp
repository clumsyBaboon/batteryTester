#pragma once
#include <EEPROM.h>

#define SETTINGS_CODE_POS 0
#define SETTINGS_CODE 3
#define SETTINGS_POS 1

struct Settings {
    uint8_t brightness;
    float vRef;
};

namespace Memory {
    void init(Settings& settings) {
        if (EEPROM.read(SETTINGS_CODE_POS) == SETTINGS_CODE) {
            EEPROM.get(SETTINGS_POS, settings);
        } else {
            Settings defaultSettings { 255, 1.1 };
            EEPROM.put(SETTINGS_POS, defaultSettings);
            EEPROM.write(SETTINGS_CODE_POS, SETTINGS_CODE);
            settings = defaultSettings;
        }
        Serial.print("Brightness: ");
        Serial.print(settings.brightness);
        Serial.print(" vRef: ");
        Serial.println(settings.vRef);
    }

    void save(Settings& settings) {
        EEPROM.put(SETTINGS_POS, settings);
    }
};