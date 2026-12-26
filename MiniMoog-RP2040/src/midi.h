#pragma once
#include <Arduino.h>
void midiBegin();
void midiPoll();
bool midiNoteIsOn();
uint8_t midiCurrentNote();
uint8_t midiVelocity();
float midiPitchBend();
