#pragma once

#include "ODriveAxis.h"

void initODrive();

ODriveAxis& getODriveAxis(bool axisNumber);

void rebootOdrive();
void clearODriveErrors();

void ODriveEnable();
void ODriveDisable();