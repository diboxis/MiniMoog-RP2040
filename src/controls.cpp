#include "controls.h"
#include "config.h"

static bool prevLast = HIGH, nextLast = HIGH;
static uint8_t encoderLast = 0;
static int presetDelta = 0;
static int cutoffDelta = 0;
static uint32_t lastButtonMs = 0;

void controlsBegin() {
    pinMode(PIN_PREV, INPUT_PULLUP);
    pinMode(PIN_NEXT, INPUT_PULLUP);
    pinMode(PIN_ENC_A, INPUT_PULLUP);
    pinMode(PIN_ENC_B, INPUT_PULLUP);
    encoderLast = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
}

void controlsUpdate() {
    const uint32_t now = millis();
    bool p = digitalRead(PIN_PREV);
    bool n = digitalRead(PIN_NEXT);
    if (prevLast == HIGH && p == LOW && now - lastButtonMs > 140) {
        presetDelta--;
        lastButtonMs = now;
    }
    if (nextLast == HIGH && n == LOW && now - lastButtonMs > 140) {
        presetDelta++;
        lastButtonMs = now;
    }
    prevLast = p;
    nextLast = n;

    uint8_t enc = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
    // Quadrature transition table; one detent typically produces four transitions.
    static const int8_t table[16] = {
         0,-1, 1, 0,  1, 0, 0,-1, -1, 0, 0, 1,  0, 1,-1, 0
    };
    static int8_t accum = 0;
    accum += table[(encoderLast << 2) | enc];
    if (accum >= 4) { cutoffDelta++; accum = 0; }
    if (accum <= -4) { cutoffDelta--; accum = 0; }
    encoderLast = enc;
}

int getPresetChange() {
    int v = presetDelta;
    presetDelta = 0;
    return v;
}
int getCutoffDelta() {
    int v = cutoffDelta;
    cutoffDelta = 0;
    return v;
}
