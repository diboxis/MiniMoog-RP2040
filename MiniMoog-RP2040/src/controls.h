#pragma once
#include <Arduino.h>
void controlsBegin();
void controlsUpdate();
int getPresetChange(); // -1 previous, +1 next, 0 none
int getCutoffDelta();
