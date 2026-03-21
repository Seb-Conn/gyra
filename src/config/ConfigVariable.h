#pragma once

#include "config/ConfigRegistry.h"

template<typename T>
class ConfigVariable {
    public:
    ConfigVariable(const char* name, T defaultValue, float minValue = 0.0f, float maxValue = 0.0f) 
        : name(name), value(defaultValue) {
        // Register this variable in the global registry
        GetConfigEntries().push_back({
            name, 
            &value,
            static_cast<float>(defaultValue),

            static_cast<float>(minValue),
            static_cast<float>(maxValue),
        });
    };

    operator T() const { return value; }

    T& operator=(const T& newValue) {
        value = newValue;
        return value;
    }

    private:
    const char* name;
    T value;
};