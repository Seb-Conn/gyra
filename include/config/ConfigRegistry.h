#pragma once

#include <vector>

struct ConfigEntry {
    const char* name;
    void* ptr;
    void (*setFromFloat)(void* ptr, float value);
};

std::vector<ConfigEntry>& GetConfigEntries();
bool SetConfigValue(const char* name, const char* value);
