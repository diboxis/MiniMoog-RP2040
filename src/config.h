#pragma once
#include <Arduino.h>

// RP2040 Zero pin map. PCM5102 BCLK and LRCK must be adjacent for this I2S driver.
constexpr uint8_t PIN_I2S_BCLK = 18; // PCM5102 BCK
constexpr uint8_t PIN_I2S_LRCK = 19; // PCM5102 LCK / LRCK (BCLK + 1)
constexpr uint8_t PIN_I2S_DOUT = 20; // PCM5102 DIN

constexpr uint8_t PIN_MIDI_RX = 1;   // DIN-5 MIDI through optocoupler -> UART1 RX
constexpr uint8_t PIN_PREV = 6;       // momentary switch to GND
constexpr uint8_t PIN_NEXT = 7;       // momentary switch to GND
constexpr uint8_t PIN_ENC_A = 8;     // rotary encoder A
constexpr uint8_t PIN_ENC_B = 9;     // rotary encoder B

constexpr uint32_t AUDIO_SAMPLE_RATE = 44100;
constexpr uint8_t MIDI_CHANNEL = 0;   // 0 = MIDI channel 1
constexpr uint8_t PRESET_COUNT = 32;
