#pragma once
#include "config/ConfigRegistry.h"

template<typename T>
class ConfigVariable {
    public:
    ConfigVariable(const char* name, T defaultValue) 
        : name(name), value(defaultValue) {
        // Register this variable in the global registry
        GetConfigEntries().push_back({
            name, 
            &value, 
            ConfigVariable<T>::set
        });
    };

    operator T() const { return value; }

    T& get() { return value; }

    private:
    const char* name;
    T value;

    static void set(void* ptr. float value) {
        *static_cast<T*>(ptr) = static_cast<T>(value);
    }
};