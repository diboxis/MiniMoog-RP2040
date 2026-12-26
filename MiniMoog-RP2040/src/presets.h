#pragma once
#include <Arduino.h>
#include "config.h"

struct Preset {
    const char* name;
    float cutoff;       // normalized 0..1
    float resonance;    // reserved for the Moog ladder filter stage
    float osc2Level;
    float osc3Level;
    float attack;
    float decay;
    float sustain;
    float release;
    uint8_t waveform;   // 0=saw, 1=pulse
};

// These are starter patches for the first playable firmware.
// The DSP is intentionally a lightweight placeholder; the FMini/Model-D
// filter and oscillator code will replace it in a later development stage.
extern const Preset factoryPresets[PRESET_COUNT];
