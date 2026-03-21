#pragma once

#include <vector>

struct ConfigEntry {
    const char* name;
    void* ptr;
    float defaultValue;

    float minValue;
    float maxValue;
};

std::vector<ConfigEntry>& GetConfigEntries();