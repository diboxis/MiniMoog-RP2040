#include "synth.h"
#include "midi.h"
#include "config.h"
#include <math.h>

static uint8_t presetIndex = 0;
static float cutoff = 0.72f;
static float phase1 = 0.0f, phase2 = 0.0f, phase3 = 0.0f;
static float filter1 = 0.0f, filter2 = 0.0f, filter3 = 0.0f, filter4 = 0.0f;
static float env = 0.0f;
static bool previousGate = false;
static float filterAlpha = 0.1f;

static float clamp01(float x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }

void synthBegin() {
    synthSetPreset(0);
}

void synthSetPreset(uint8_t index) {
    presetIndex = index % PRESET_COUNT;
    cutoff = factoryPresets[presetIndex].cutoff;
    float hz = 90.0f * powf(180.0f, cutoff); // approx. 90 Hz .. 16.2 kHz
    filterAlpha = 1.0f - expf(-2.0f * 3.14159265f * hz / AUDIO_SAMPLE_RATE);
}

void synthAdjustCutoff(int delta) {
    if (!delta) return;
    cutoff = clamp01(cutoff + delta * 0.012f);
    float hz = 90.0f * powf(180.0f, cutoff);
    filterAlpha = 1.0f - expf(-2.0f * 3.14159265f * hz / AUDIO_SAMPLE_RATE);
}

void synthRender(int16_t& left, int16_t& right) {
    const Preset& p = factoryPresets[presetIndex];
    bool gate = midiNoteIsOn();
    if (gate && !previousGate) { /* attack begins below */ }
    previousGate = gate;

    float target = gate ? 1.0f : 0.0f;
    float rate = gate ? (1.0f / (p.attack * AUDIO_SAMPLE_RATE + 1.0f))
                      : (1.0f / (p.release * AUDIO_SAMPLE_RATE + 1.0f));
    env += (target - env) * rate;

    float note = static_cast<float>(midiCurrentNote()) + midiPitchBend() * 2.0f;
    float f1 = 440.0f * powf(2.0f, (note - 69.0f) / 12.0f);
    float f2 = f1 * 1.003f;
    float f3 = f1 * 0.5f;

    phase1 += f1 / AUDIO_SAMPLE_RATE; if (phase1 >= 1.0f) phase1 -= 1.0f;
    phase2 += f2 / AUDIO_SAMPLE_RATE; if (phase2 >= 1.0f) phase2 -= 1.0f;
    phase3 += f3 / AUDIO_SAMPLE_RATE; if (phase3 >= 1.0f) phase3 -= 1.0f;

    auto osc = [&p](float phase) -> float {
        if (p.waveform == 1) return phase < 0.5f ? 1.0f : -1.0f;
        return 2.0f * phase - 1.0f;
    };

    float raw = (osc(phase1) + p.osc2Level * osc(phase2) +
                 p.osc3Level * osc(phase3)) / (1.0f + p.osc2Level + p.osc3Level);
    raw *= env * (midiVelocity() / 127.0f) * 0.55f;

    // Four cascaded one-pole stages are a temporary 24 dB/octave low-pass.
    // The nonlinear Moog ladder implementation will replace this stage.
    filter1 += filterAlpha * (raw - filter1);
    filter2 += filterAlpha * (filter1 - filter2);
    filter3 += filterAlpha * (filter2 - filter3);
    filter4 += filterAlpha * (filter3 - filter4);

    float out = filter4 * 26000.0f;
    if (out > 32767.0f) out = 32767.0f;
    if (out < -32768.0f) out = -32768.0f;
    left = right = static_cast<int16_t>(out);
}

uint8_t synthPresetIndex() { return presetIndex; }
float synthCutoff() { return cutoff; }
