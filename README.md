# MiniMoog-RP2040

Experimental monophonic MIDI synthesizer for RP2040 Zero + PCM5102 I2S DAC.

## Current starter firmware

This is **Stage 0 / bring-up firmware**, not yet a port of FMini-1 and not yet an authentic Minimoog Model D emulation.

Included:
- 32 factory patch parameter sets
- DIN MIDI input on UART1 RX
- Note On / Note Off, velocity and pitch bend
- PREV / NEXT preset buttons
- Rotary encoder for Cutoff
- I2S stereo output to PCM5102 at 44.1 kHz
- GitHub Actions build workflow

The current sound engine is deliberately simple: three saw/pulse oscillators and a four-stage one-pole low-pass. It gives us a first hardware/software integration target. The next DSP milestone is replacing this placeholder with the FMini oscillator and nonlinear Moog ladder filter.

## Pin map

| RP2040 Zero GPIO | Connection |
|---|---|
| GP18 | PCM5102 BCK / BCLK |
| GP19 | PCM5102 LCK / LRCK |
| GP20 | PCM5102 DIN |
| GP1 | MIDI optocoupler output |
| GP6 | PREV switch to GND |
| GP7 | NEXT switch to GND |
| GP8 | Encoder A |
| GP9 | Encoder B |
| 3V3 | Encoder supply, if required |
| GND | Common ground |

The I2S library requires LRCLK on BCLK + 1. PCM5102 SCK is normally left unconnected when the module is configured for its internal PLL; follow the exact breakout-board documentation. Connect DAC ground to RP2040 ground.

## DIN-5 MIDI input

Do not connect the MIDI socket directly to the RP2040 GPIO. Use a proper MIDI IN optocoupler circuit (for example 6N138 or 6N137) with the standard MIDI input current-loop wiring and a 3.3 V logic output. Verify the optocoupler circuit before connecting GP1.

## Build with PlatformIO

Install PlatformIO, open this folder, then run:

```bash
pio run
```

The firmware binary is produced under `.pio/build/rp2040zero/`.

## GitHub Actions

Push this folder to the `main` branch. The workflow compiles the firmware and uploads the UF2 artifact.

## Controls

- PREV: previous patch (wraps around)
- NEXT: next patch (wraps around)
- Encoder: Cutoff
- MIDI channel: 1
- Voice mode: monophonic, last note priority

## Roadmap

1. Verify I2S output and DIN MIDI hardware.
2. Improve envelope and filter response.
3. Port/adapt FMini-1 DSP code under its GPL-3.0 terms.
4. Add authentic nonlinear ladder filter, oscillator sync and modulation.
5. Tune and curate 32 patches.
