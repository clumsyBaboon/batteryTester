#include <Arduino.h>
#include "VoltageDivider.hpp"
#include "Button.hpp"
#include "Mosfet.hpp"
#include "Display.hpp"

VoltageDivider AABattery(47.0, 10.0, A3);
VoltageDivider Battery18650(47.0, 10.0, A2);
Button btnUp(3);
Button btnDown(4);
Mosfet MBattery(7);

const uint8_t menuSize = 4;
const char* const menu[menuSize] = {"Тест", "Тест с нгр", "Заряд", "Настройки"};

const Pt b18650[] PROGMEM = {
  {4200, 100}, {4100, 90}, {4000, 80}, {3900, 70}, {3820, 60},
  {3750, 50}, {3680, 40}, {3600, 30}, {3500, 20}, {3350, 10}, {3000, 0}
};

void setup() {
  Display::init();
  Serial.begin(9600);
  analogReference(INTERNAL);
  VoltageDivider::vRef = 1.06;

  Display::printMenu(menu, 0, 3, 0);
}

void loop() {
  static uint8_t status = 0; // 0 - Menu, 2 - Заряд
  static uint8_t selectedMenu = 0;

  switch (status) {
    case 0: {
      if (btnDown.getBtn()) {
        if (++selectedMenu >= menuSize) selectedMenu = 0;
        Display::printMenu(menu, 0, 3, selectedMenu);
        delay(50);
      }
      if (btnUp.getBtn()) {
        switch (selectedMenu) {
          case 2:
            status = 2;
            const float volts = Battery18650.getV();
            const int percent = Battery18650.socFromVoltage(b18650);
            Display::printBattery(percent, volts, "18650");
            break;
        }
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
  }

}
