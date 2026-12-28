# BMS-4 | Adaptive EV battery monitoring

## Problem and design
A monitoring controller needs to identify unsafe cell readings and temperature before permitting operation. This educational model watches four independent synthetic cell channels and one synthetic temperature channel, latches abnormal conditions, and adjusts a virtual cooling indicator. It is not an actual battery management system and has no high-voltage wiring, balancing circuit, isolation, or certified protection.

**Data flow:** Five synthetic knobs → blocking ADC1 samples → calibrated engineering units → threshold and hysteresis controller → permit/alarm LEDs and fan PWM → UART telemetry.

### Model
- ADC reading `a` ranges 0–1023. Cell mV = 2500 + floor(2000a/1023) + offset. Offset is adjustable ±100 mV on each cell.
- Temperature °C = −10 + floor(100a/1023). The endpoints of both mappings are artificial. Values within two counts of either ADC rail are flagged as sensor-invalid.
- Cell spread is maximum minus minimum in mV. Displayed SOC is a linear educational voltage proxy, not an electrochemical SOC estimator.
- Latched faults: below 3000 mV, above 4250 mV, temperature ≥55°C, ADC rail invalid. Reset eligibility requires three healthy 100 ms samples with every cell 3100–4150 mV, temperature ≤49°C, all sensors valid.
- Fan PWM is clipped to 0–255: 9(T−30)+35 when spread >150 mV, otherwise 9(T−30). Hot or invalid-sensor fault requests maximum fan. The blue LED represents duty; no physical fan/lithium cells.

## Wokwi implementation
New **STM32 Blue Pill** / Arduino project: https://wokwi.com/projects/374772127111874561 (official example; replace firmware and diagram in an unsaved editor) . Copy the complete `sketch.ino` and `diagram.json` into their corresponding tabs. No external library. Start Simulation and open Serial Monitor at 115200 baud. No Windows install needed.

| Component | MCU | Meaning |
|---|---|---|
| p0..p3 knob SIG | PA0..PA3 | Synthetic individual cell readings |
| p4 knob SIG | PA4 | Synthetic temperature |
| Knob VCC/GND | 3V3.1 / GND.1 | Logical supply; simulator analog approximation |
| Green permit LED | PB0 through 330 Ω | Controller permits |
| Red alarm LED | PB1 through 330 Ω | Latched abnormality |
| Blue PWM LED | PA6 through 330 Ω | AnalogWrite, TIM3 duty indication |
| Reset button | PB12 to GND.2, pull-up | Hold then release |
| UART monitor | PA9 TX / PA10 RX | Serial 115200 |

## Reproducible virtual tests
1. Boot: four knobs ~600/1023 (3673 mV), temperature ~359/1023 (25°C). Expect permit true, no fault.
2. Move Cell 1 to minimum (Home). Expected SENSOR rail flag and permit false. To test distinct UV without rail, set near 15% (~2800 mV). Return to around 60%; wait ≥300 ms; press reset >100 ms; release. Expect permit restored.
3. Set Cell 2 near 92% (~4340 mV, not endpoint), expect OV fault. Recover as above.
4. Move TEMP to ~70% (~60°C): expect HOT, permit false, FAN PWM 255. Bring temperature below ~49°C for at least 300 ms, then reset.
5. At normal values enter `c 1 50` in serial monitor, observe Cell 1 +50 mV. Reject `c 1 999`. Use `t` to rerun self-test.
6. Normal temp 43°C and spread >150 mV: expect ~152 PWM, not an exact real-world fan speed.

## QA status
Exact-source C++17 host build and embedded selfTest: **15/15**, independent host checks **3088**, all passed. Native Wokwi Blue Pill build and virtual GPIO/ADC/PWM interaction verified; no physical hardware tests. Host shim does not prove MCU IO, analog electrical behavior, timing or hardware safety. Never connect actual lithium battery packs.

## Learning progression
Study ADC scaling → write a monotonic integer conversion → demonstrate sensor rail trip → derive trip/recovery hysteresis → test fault latching/reset → examine PWM adaptation → compare virtual trace with requirements.

## Official technical references
- https://docs.wokwi.com/parts/board-stm32-bluepill (basic ADC1, GPIO/timers; DMA unavailable)
- https://docs.wokwi.com/parts/wokwi-potentiometer (virtual knob behavior)
- https://docs.wokwi.com/guides/serial-monitor
- https://docs.wokwi.com/parts/wokwi-led

Diagram pin labels follow Wokwi registry notation: A0 means firmware PA0, B0 means PB0, etc.

**Official circuit registry validation:** Wokwi CLI 0.29.1 reported no issues for this exact diagram. This validates part/pin names, not actual simulation/runtime.

## Native Wokwi evidence (v3)

Native browser test, 28 Dec 2026; official Wokwi Blue Pill example copied into an unsaved editor, firmware and diagram clipboard readback matched text (trailing whitespace normalized). Initial build failed due to CMSIS RESET symbol collision. v3 renames RESET to RESET_PIN; no change to circuit or algorithm. Native compiler then succeeded.
Observed embedded serial SELFTEST 15/15.
Nominal: CELL mV 3671 3671 3671 3671 | T C 24 | spread mV 0 | SOC estimate % 55 | FAN PWM 0 | permit 1 | fault OK
Manual Home on cell1: CELL mV 2500 3671 3671 3671 | T C 24 | spread mV 1171 | SOC estimate % 31 | FAN PWM 255 | permit 0 | fault SENSOR
During manual sweep UV and OV observed; 2896 mV UV, 3899 mV output still latched OV after earlier excursion to rail. Normalizing cell1 slider to value 600 restored CELL mV 3671 3671 3671 3671 | T C 24 | spread mV 0 | SOC estimate % 55 | FAN PWM 0 | permit 0 | fault UV.
Holding actual RESET pushbutton 1000 ms restored CELL mV 3671 3671 3671 3671 | T C 24 | spread mV 0 | SOC estimate % 55 | FAN PWM 0 | permit 1 | fault OK.
LED outputs matched visible states. This tests virtual rail, UV/OV sweep, latch persistence and reset, not a separately controlled thermal trip, calibration interaction or physical protection. Simulation stopped and unsaved tab retained (1101355086). 

The native browser session is unsaved; reproduce by pasting exact v3 files in official Wokwi editor. Source package is independent; screenshot attachment and any recording are separate. No public save was performed.
