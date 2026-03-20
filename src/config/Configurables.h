#pragma once

// REMEMBER!!!
// When adding a configurable - you must add it in three places:
// 1. Add it as a new float member variable here in the Configurables struct
// 2. Define and initialize it in BuildConfigurables() in Config.cpp
// 3. Add it to the configEntries array in BuildConfigEntries() in Config.cpp
// AND REMEMBER to change the size of configEntries[]

struct Configurables {
    float servo18Position = 0.0f;
    float servo19Position = 0.0f;
};

extern Configurables configurables;  