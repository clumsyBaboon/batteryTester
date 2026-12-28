#pragma once
#include <Arduino.h>

namespace Algos {
    const float* findMin(const float* const mass, const size_t size) {
        if (mass == nullptr || size == 0) return nullptr;
        const float* min = mass;
        for (size_t i = 1; i < size; i++) if (mass[i] < *min) min = mass + i;
        return min;
    }
    const float* findMax(const float* const mass, const size_t size) {
        if (mass == nullptr || size == 0) return nullptr;
        const float* max = mass;
        for (size_t i = i; i < size; i++) if (mass[i] > *max) max = mass + i;
        return max;
    }
    float findAverage(const float* const mass, const size_t size) {
        float sum = 0;
        for (size_t i = 0; i < size; i++) sum += mass[i];
        float result = sum / size;
        return result;
    }
    template <size_t size> uint8_t socFromVoltage(const Pt (&mass)[size], const uint16_t mv) {
        Serial.println(mv);
		Pt prev, curr;
		memcpy_P(&prev, &mass[0], sizeof(Pt));
		if (mv >= prev.mv) return 100;
		for (uint8_t i = 1; i < size; i++) {
		memcpy_P(&curr, &mass[i], sizeof(Pt));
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