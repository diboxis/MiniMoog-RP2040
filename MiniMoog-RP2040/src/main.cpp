#include <Arduino.h>
#include <I2S.h>
#include "config.h"
#include "controls.h"
#include "midi.h"
#include "synth.h"

// Arduino-Pico core implements I2S using PIO + DMA.
// LRCLK is automatically assigned to BCLK + 1.
I2S i2s(OUTPUT, PIN_I2S_BCLK, PIN_I2S_DOUT);

void setup() {
    controlsBegin();
    midiBegin();
    synthBegin();

    i2s.setBitsPerSample(16);
    if (!i2s.begin(AUDIO_SAMPLE_RATE)) {
        // No display: signal I2S initialization failure with onboard LED.
        pinMode(LED_BUILTIN, OUTPUT);
        while (true) {
            digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
            delay(150);
        }
    }
}

void loop() {
    midiPoll();
    controlsUpdate();

    int presetStep = getPresetChange();
    if (presetStep) {
        int next = static_cast<int>(synthPresetIndex()) + presetStep;
        while (next < 0) next += PRESET_COUNT;
        synthSetPreset(static_cast<uint8_t>(next % PRESET_COUNT));
    }

    int cutoffStep = getCutoffDelta();
    if (cutoffStep) synthAdjustCutoff(cutoffStep);

    int16_t l, r;
    synthRender(l, r);
    i2s.write16(l, r);
}
