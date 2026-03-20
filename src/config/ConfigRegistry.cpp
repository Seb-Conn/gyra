#include "config/ConfigRegistry.h"

std::vector<ConfigEntry>& GetConfigEntries() {
    static std::vector<ConfigEntry>* registry;
    return *registry;
}