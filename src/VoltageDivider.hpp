#pragma once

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
};