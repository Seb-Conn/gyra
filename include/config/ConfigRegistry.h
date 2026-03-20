#pragma once

#include <vector>

struct ConfigEntry {
    const char* name;
    void* ptr;
};

std::vector<ConfigEntry>& GetConfigEntries();