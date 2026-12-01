#pragma once

#include <cmath>
#include <algorithm>

struct ControllerBounds {
    float min;
    float max;
    bool continuous;

    ControllerBounds(float min, float max, bool continuous) : min(min), max(max), continuous(continuous) {};
    ControllerBounds(float min, float max) : ControllerBounds(min, max, false) {};

    float get(float value) {
        if (min == 0 && max == 0) {
            return value;
        } else if (continuous) {
            float range = max - min;
            float wrappedValue = fmod(value - min, range) + min;
            if (wrappedValue < min) wrappedValue += range;
            return wrappedValue;
        } else {
            return std::max(min, std::min(max, value));
        }
    }
};