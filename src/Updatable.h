#pragma once

#include "network/Telemetry.h"

class Updatable {
public:
    static const int MAX_OBJECTS = 16;
    static Updatable* objects[MAX_OBJECTS];
    static int objectCount;

    Updatable() {
        if (objectCount < MAX_OBJECTS) {
            objects[objectCount++] = this;
        } else {
            SendError("Maximum number of Updatable objects reached!");
        }
    }

    virtual void update(float dt) = 0;

    static void updateAll(float dt) {
        for (int i = 0; i < objectCount; i++) {
            if (objects[i]) {
                objects[i]->update(dt);
            }
        }
    }
};

Updatable* Updatable::objects[MAX_OBJECTS];
int Updatable::objectCount = 0;