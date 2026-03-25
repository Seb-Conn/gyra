#pragma once

#include <functional>

struct UpdatableFunction {    
    std::function<void(float)> updateFunction;
    int lastUpdateMillis;
    int interval; // in milliseconds
};

class Updatable {
public:
    static const int MAX_OBJECTS = 32;

    Updatable();

    static void updateAll(float dt);
    static void registerFunction(std::function<void(float)>, int interval);
private:
    static int objectCount;
    static UpdatableFunction registry[MAX_OBJECTS];
};