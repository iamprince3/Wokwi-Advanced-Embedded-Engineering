# Embedded Power and Energy Meter

## Purpose
Compare active and apparent power, voltage/current RMS, power factor and energy flow using a bounded synthetic sample window. The Mega firmware computes results from instantaneous mathematical voltage/current pairs. The virtual potentiometer controls the fixture current RMS; it does not measure mains voltage or current.

## Scope and setup
Independent Arduino Mega educational simulation. No mains or physical instrumentation. Use a new private Wokwi Arduino Mega project, copy sketch.ino, diagram.json and libraries.txt, then run. Native LiquidCrystal interface drives a 20×4 display. Use serial monitor at 115200 bps and the two buttons/potentiometer.

| Signal | Mega pin | Function |
|---|---:|---|
| Load amplitude | A0 | virtual 0–1023 read → 0–10 A RMS fixture |
| MODE | 2 | active-low, debounce 35 ms |
| RESET | 3 | energy-only zero |
| Import LED | 6 | positive active load |
| Export LED | 7 | negative active power |
| LCD RS,E | 22,23 | parallel control |
| LCD D4–D7 | 24–27 | four-bit display data |
| LCD VDD/A | 5V | virtual logic/backlight |
| LCD VSS/RW/K | GND | return and write mode |
| Pot VCC/GND | 5V/GND | nominal virtual supply |

A real instrument would require isolation, appropriately rated sensing, calibrated ADC sampling and electrical safety; no such hardware is supplied or certified here.

## Architecture
    Virtual load knob / fixed test fixture + phase mode
                         │
                         ▼
      Digital sine/cosine lookup (50 samples/cycle)
        and phase-shifted synthetic V/I sample pairs
                         │ 200 pairs / window
                         ▼
                Accumulators ΣV², ΣI², ΣVI
                         │
          RMS, real W, apparent VA, signed PF
                         │
       Import/export Wh and net Wh, fixed synthetic dt
                         │
              LCD, LEDs and serial diagnostics

## Mathematical model and reproducible calculation
Nominal fixture: V=230 V RMS, f=50 Hz. Current range is 0–10 A RMS. Set N=200 samples, Δt=400 μs (synthetic 2.5 kHz), four integral cycles, window 80 ms.

    v[k] = √2 Vrms sin(2πfkΔt)
    i[k] = √2 Irms sin(2πfkΔt − φ)
    Vrms = √(Σ(v[k]²)/N)
    Irms = √(Σ(i[k]²)/N)
    P = Σ(v[k]i[k])/N             [W]
    S = Vrms Irms                 [VA]
    PF = P/S (undefined if S≈0)
    ΔE = P × NΔt / 3600          [Wh]

For fixture current 5 A, S = 230×5 = 1150 VA.
- φ=0°: P=1150 W, PF=1
- φ=60° lag/lead: P=575 W, PF=0.5
- φ=180° reverse: P=−1150 W, PF=−1
- No load: P=0, S=0, PF=NA rather than dividing by zero.

Import and export Wh are accumulated separately using compensated float addition; signed net energy is import minus export. The scheduler calculates one complete synthetic window nominally every 80 ms, skips catch-up after lateness, and counts late windows. Energy represents executed **synthetic window time**, not wall-clock billing. The fixture has no harmonics, physical sensor noise, real ADC voltage/current sampling, calibration, frequency tracking or phase alignment hardware.

## Interactive controls
Buttons: MODE cycles unity → lag → lead → reverse; ZERO Wh resets accumulators.
Serial commands (case insensitive):
- U unity, L lag 60°, C lead 60°, R reverse.
- F fixed 5A, N no-load 0A, A return to pot.
- H hold/resume energy accumulation while retaining instantaneous calculations.
- Z reset Wh, T same-board arithmetic self-test.

## Validation plan
| ID | Command/interaction | Expected | Native evidence |
|---|---|---|---|
| P01 | Start | READY, LCD and pot-controlled value | PASS — native ready, LCD, ADC 512→5.005 A |
| P02 | F, U | 230V, 5A, 1150W, 1150VA, PF1 | PASS — 1150 W, PF1 |
| P03 | L | 575W, PF0.5 | PASS — 575 W, PF0.5 |
| P04 | C | 575W, PF0.5 | PASS — 575 W, PF0.5 |
| P05 | R | −1150W, PF−1, export LED + increasing export Wh | PASS numerical — −1150 W, PF−1, export Wh up; LED not separately inspected |
| P06 | N | zero current/power, PF NA | PASS — 0A, PF NA |
| P07 | Z/H | energy reset; hold freezes counters | PASS — HOLD/RESET zero windows and Wh |
| P08 | A and move knob | load current follows 0–10A setting | PARTIAL — default pot read, no knob movement |
| P09 | MODE and ZERO buttons | mode cycle/reset with debounce | Not run — physical virtual controls were off-panel |
| P10 | T | 35/35 native arithmetic self-test expected | PASS — actual native SELFTEST 35/35 |
| P11 | one-hour synthetic import | 1150 Wh at 1150 W; independent software check | Host only |
| P12 | all 1024 pot codes × 4 modes | finite, correct RMS/P, PF validity | Host only |

Portable host run: `g++ -std=c++11 -Wall -Wextra -Werror -DHOST_TEST -x c++ sketch.ino -o meter_test && ./meter_test`. Actual recorded host arithmetic output is included, not proof of native AVR build.

## Learning exercise
1. Derive the numerical RMS sums and why integer cycles avoid spectral leakage.
2. Compare lagging vs leading PF; explain why the signed active PF alone cannot distinguish reactive-power sign.
3. Add a third harmonic fixture and examine distortion power factor.
4. Quantify late-window counts and why simulated time differs from host wall time.
5. Design a safe, isolated sensor interface as a separate coursework exercise; do not connect mains to a Mega.

## Official references
- [Wokwi Mega](https://docs.wokwi.com/parts/wokwi-arduino-mega)
- [Potentiometer](https://docs.wokwi.com/parts/wokwi-potentiometer)
- [LCD2004](https://docs.wokwi.com/parts/wokwi-lcd2004)
- [LCD parallel interface](https://docs.wokwi.com/parts/wokwi-lcd1602)
- [Serial Monitor](https://docs.wokwi.com/guides/serial-monitor)
- [Diagram schema](https://docs.wokwi.com/diagram-format)

## Verified native run
Actual Wokwi Arduino Mega compile and run completed using LiquidCrystal. Five fixture cases and held reset measured in serial, native LCD screenshot observed. Full numerical selftest 35/35, 90,000 synthetic integrations; after selftest late window counter increased to 1 as designed. The pot default value was read, but physical knob movement and MODE/ZERO button actuation were not verified. No mains or metrology claim.
