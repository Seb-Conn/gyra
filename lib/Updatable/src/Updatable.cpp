#include "Updatable.h"
#include <esp32-hal.h>
#include <functional>

void Updatable::updateAll(float dt) {
    for (int i = 0; i < objectCount; i++) {
        int functionDt = millis() - registry[i].lastUpdateMillis;

        if (functionDt >= registry[i].interval) {
            registry[i].lastUpdateMillis = millis();
            if (registry[i].updateFunction) {
                registry[i].updateFunction(functionDt);
            }
        }
    }
}

void Updatable::registerFunction(std::function<void(float)> func, int interval) {
    UpdatableFunction updatableFunc;
    
    updatableFunc.updateFunction = func;
    updatableFunc.interval = interval;
    updatableFunc.lastUpdateMillis = 0;

    registry[objectCount] = updatableFunc;
    objectCount++;
}

UpdatableFunction Updatable::registry[Updatable::MAX_OBJECTS];
int Updatable::objectCount = 0;