#include <Arduino.h>
#include "VoltageDivider.hpp"
#include "Button.hpp"
#include "Mosfet.hpp"
#include "Display.hpp"
#include "Memory.hpp"

VoltageDivider AABattery(47.0, 10.0, A3);
VoltageDivider Battery18650(47.0, 10.0, A2);
Button btnUp(3);
Button btnDown(4);
Mosfet MBattery(7);

Settings globalSettings;

const uint8_t menuSize = 4;
const char* const menu[menuSize] = {"Тест", "Тест с нгр", "Заряд", "Настройки"};
const uint8_t settingsMenuSize = 3;
const char* const settingsMenu[settingsMenuSize] = {"Яркость", "vRef", "Назад"};

const Pt b18650[] PROGMEM = {
    {4200, 100}, {4100, 90}, {4000, 80}, {3900, 70}, {3820, 60},
    {3750, 50}, {3680, 40}, {3600, 30}, {3500, 20}, {3350, 10}, {3000, 0}
};

void setup() {
    Display::init();
    Serial.begin(9600);
    analogReference(INTERNAL);

    Memory::init(globalSettings);
    Display::setBrightness(globalSettings.brightness);
    VoltageDivider::vRef = globalSettings.vRef;

    Display::printMenu(menu, 0, 3, 0);
}

void loop() {
    static uint8_t status = 0; // 0 - Меню, 2 - Заряд, 3 - Настройки, 4 - Яркость, 5 - vRef
    static uint8_t selectedMenu = 0;
    static uint8_t selectedSettingsMenu = 0;

    switch (status) {
        case 0: {
            if (btnDown.getBtn()) {
                if (++selectedMenu >= menuSize) selectedMenu = 0;
                Display::printMenu(menu, 0, 3, selectedMenu);
                delay(50);
            }
            if (btnUp.getBtn()) {
                switch (selectedMenu) {
                    case 2: {
                        status = 2;
                        const float volts = Battery18650.getV();
                        const int percent = Battery18650.socFromVoltage(b18650);
                        Display::printBattery(percent, volts, "18650");
                        break;
                    }
                    case 3: {
                        status = 3;
                        selectedSettingsMenu = 0;
                        Display::printMenu(settingsMenu, 0, 2, selectedSettingsMenu);
                        break;
                    }
                    }
                delay(50);
            }
            break;
        }
        case 2: {
            if (btnUp.getBtn() || btnDown.getBtn()) {
                status = 0;
                Display::printMenu(menu, 0, 3, selectedMenu);
            }
            break;
        }
        case 3: {
            if (btnDown.getBtn()) {
                if (++selectedSettingsMenu >= settingsMenuSize) selectedSettingsMenu = 0;
                Display::printMenu(settingsMenu, 0, 2, selectedSettingsMenu);
                delay(50);
            }
            if (btnUp.getBtn()) {
                switch (selectedSettingsMenu) {
                case 0: {
                    status = 4;
                    Display::clear();
                    Display::printMiddle("Яркость", 0, 2, true);
                    Display::printMiddle(globalSettings.brightness, 3, 4);
                    break;
                }
                case 1: {
                    status = 5;
                    Display::clear();
                    Display::printMiddle("vRef", 0, 2, true);
                    Display::printMiddle(globalSettings.vRef, 3, 4);
                    break;
                }
                case 2: {
                    status = 0;
                    Display::printMenu(menu, 0, 3, selectedMenu);
                    break;
                }
                }
            }
            break;
        }
        case 4: {
            if (btnDown.getBtn()) {
                globalSettings.brightness += 5;
                if (globalSettings.brightness == 4) globalSettings.brightness = 5;
                Display::printMiddle(globalSettings.brightness, 3, 4);
                Display::setBrightness(globalSettings.brightness);
                delay(50);
            }
            if (btnUp.getBtn()) {
                status = 3;
                Display::printMenu(settingsMenu, 0, 2, selectedSettingsMenu);
                Memory::save(globalSettings);
                delay(50);
            }
            break;
        }
        case 5: {
            if (btnDown.getBtn()) {
                if ((globalSettings.vRef += 0.01) > 1.20) globalSettings.vRef = 1.0;
                Display::printMiddle(globalSettings.vRef, 3, 4);
                VoltageDivider::vRef = globalSettings.vRef;
                delay(50);
            }
            if (btnUp.getBtn()) {
                status = 3;
                Display::printMenu(settingsMenu, 0, 2, selectedSettingsMenu);
                Memory::save(globalSettings);
                delay(50);
            }
            break;
        }
    }

}
