#pragma once

struct Pt {
  uint16_t mv;
  uint8_t pct;
};

class VoltageDivider {
private:
  const uint8_t pin;
  const float R1, R2;
  double rPreCalc;
  constexpr static float maxAnalog = 1023.0;
public:
  inline static float vRef;

  VoltageDivider(float R1, float R2, uint8_t pin) : pin(pin), R1(R1), R2(R2) {
    rPreCalc = (R1 + R2) / R2;
  }

  float getV() const {
    return analogRead(pin) * vRef * rPreCalc / maxAnalog;
  }

  template <size_t size> uint8_t socFromVoltage(const Pt (&mass)[size]) {
    const uint16_t mv = getV() * 1000;
    Serial.println(size);

    Pt prev, curr;
    memcpy_P(&prev, &mass[0], sizeof(Pt));
    if (mv >= prev.mv) return 100;
    for (uint8_t i = 1; i < size; i++) {
      memcpy_P(&curr, &mass[i], sizeof(Pt));
      Serial.print(mv);
      Serial.print(" | ");
      Serial.println(curr.mv);
      if (mv >= curr.mv) {
        uint16_t mv1 = prev.mv, mv2 = curr.mv;
        uint8_t p1 = prev.pct, p2 = curr.pct;
        return p2 + (uint8_t)(((uint32_t)(mv - mv2) * (p1 - p2)) / (mv1 - mv2));
      }
      prev = curr;
    }
    return 0;
  }
};