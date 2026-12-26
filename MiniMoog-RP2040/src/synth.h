#pragma once
#include <Arduino.h>
#include "presets.h"

void synthBegin();
void synthSetPreset(uint8_t index);
void synthAdjustCutoff(int delta);
void synthRender(int16_t& left, int16_t& right);
uint8_t synthPresetIndex();
float synthCutoff();
