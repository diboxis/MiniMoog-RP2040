#include "midi.h"
#include "config.h"

static bool noteOn = false;
static uint8_t currentNote = 60;
static uint8_t velocity = 0;
static int bend14 = 8192;
static uint8_t runningStatus = 0, data1 = 0, dataCount = 0;

void midiBegin() {
    Serial1.setRX(PIN_MIDI_RX);
    Serial1.begin(31250);
}

static void handleMessage(uint8_t status, uint8_t d1, uint8_t d2) {
    uint8_t type = status & 0xF0;
    uint8_t channel = status & 0x0F;
    if (channel != MIDI_CHANNEL) return;

    if (type == 0x90) {
        if (d2 == 0) {
            if (d1 == currentNote) noteOn = false;
        } else {
            currentNote = d1;
            velocity = d2;
            noteOn = true;
        }
    } else if (type == 0x80) {
        if (d1 == currentNote) noteOn = false;
    } else if (type == 0xE0) {
        bend14 = (static_cast<int>(d2) << 7) | d1;
    } else if (type == 0xB0 && d1 == 64) {
        // Sustain is reserved for the envelope implementation.
    }
}

void midiPoll() {
    while (Serial1.available()) {
        uint8_t b = static_cast<uint8_t>(Serial1.read());
        if (b & 0x80) {
            runningStatus = b;
            dataCount = 0;
        } else if (runningStatus) {
            if (dataCount == 0) {
                data1 = b;
                dataCount = 1;
            } else {
                handleMessage(runningStatus, data1, b);
                dataCount = 0;
            }
        }
    }
}
bool midiNoteIsOn() { return noteOn; }
uint8_t midiCurrentNote() { return currentNote; }
uint8_t midiVelocity() { return velocity; }
float midiPitchBend() { return (bend14 - 8192) / 8192.0f; }
