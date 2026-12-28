# Digital Frequency and Duty-cycle Measurement | Raspberry Pi Pico RP2040

## Engineering objective
Measure actual digital signal timing rather than reading a requested configuration value. Compare independent virtual clock and looped-back hardware PWM, and identify static input vs a measurable periodic signal.

## Architecture and equations
Wokwi 1 kHz clock -> SPDT isolation switch -> GP2 CHANGE ISR. RP2040 PWM GP4 -> electrical loopback wire -> GP3 CHANGE ISR. Pot GP26/Serial -> PWM generator settings. Micros timestamps -> atomic complete-cycle sums -> Serial Monitor; GP5 sample marker/external Wokwi logic analyzer.

For each completed rise–fall–rise cycle, T_i=next rise−previous rise, H_i=fall−previous rise (unsigned wrap-safe µs differences). Frequency = N×10⁶/ΣT_i Hz, duty = 100×ΣH_i/ΣT_i %. Guard sum overflow and discard nonphysical intervals. NO_COMPLETE_CYCLE_LEVEL is an observed logic level, not a fabricated periodic measurement. First reporting gate after command may mix old/new intervals; use next stable gate.

## Pin map
| Pico pin / part | Function |
|---|---|
| GP2 | routed reference clock input, CHANGE ISR |
| GP3 | measured PWM input, CHANGE ISR |
| GP4 → GP3 | generated hardware PWM physical diagram loopback |
| GP5 | 1s report-gate marker |
| GP26/A0 | PWM duty pot 0–100%, 3V3/GND |
| Wokwi clock CLK | independent 1kHz virtual source |
| SPDT 1/2/3 | clock/GP2/ground |
| Analyzer D0…D4 | raw clock, routed clock, PWM out/in, sample marker |
| LED/220Ω | GP4 PWM monitor |

All shared digital grounds connected. Switch left routes clock; right grounds measured input while raw clock continues. No calibrated measurement accuracy claim.

## Run in Wokwi
New Raspberry Pi Pico Arduino project, not MicroPython. Paste sketch.ino and diagram.json. Uses built-in Arduino-Pico PWM; no external libraries. Start, Serial 115200 newline-terminated. F 500 requests 500 Hz (100–2000); D 25 requests 25% duty (0–100, override pot); POT resumes knob; STATUS reports requested settings only. Switch reference right; compare no-cycle report with analyzer D0 still active. D 0/D 100: after settling report static LOW/HIGH, not frequency. Stop to export actual VCD if available.

## Host source checks
9/9 deterministic host-only groups: actual ISR function tested using injected 1000Hz/50% and 250Hz/25% edge intervals (reference 100 cycles, ΣT=100000µs, ΣH=50000µs; PWM 50 cycles, ΣT=200000µs, ΣH=50000µs), rollover-safe capture, command bounds. Host results do not establish Wokwi execution, actual RP2040 timer accuracy or native VCD. Separate native acceptance results now record actual observed execution.

## Learning exercises
1. Derive period and duty from actual virtual VCD, not requested command.
2. Measure F100/500/2000 and D25/50/75 across complete gates.
3. Isolate reference, interpret static LOW with no complete cycles.
4. Demonstrate 0%/100% PWM static-level behavior.
5. Explain timestamp quantization/interrupt latency and lack of calibrated instrument validation.

Sources: [Pi Pico](https://docs.wokwi.com/parts/wokwi-pi-pico), [clock generator](https://docs.wokwi.com/parts/wokwi-clock-generator), [Arduino-Pico PWM](https://arduino-pico.readthedocs.io/en/latest/analog.html), [logic analyzer](https://docs.wokwi.com/guides/logic-analyzer), [diagram format](https://docs.wokwi.com/diagram-format).

## Official diagram lint
Wokwi CLI v0.29.1 offline lint with warnings-as-errors returned exit 0. Removed optional switch value and custom analyzer names flagged by bundled schema; default left position and D0–D7 map documented above. Bundled offline schema reports information-only clock-generator type; current official part docs document this component. Native Wokwi runtime subsequently verified as documented in the separate native results.


## Native simulator verification (28 December 2026)

The unchanged source and diagram were read back exactly and compiled in the actual Wokwi simulator. See the original VCD, observed serial excerpts, and per-case statuses in [Native_Runtime_Evidence](Native_Runtime_Evidence/). The original NOT_RUN acceptance *plan* remains preserved as a baseline; the separate results are authoritative for the observed run.

## Cumulative native retest supplement (28 December 2026)

Cumulative acceptance 9/9. Actual virtual ADC knob 512→256→768 changed measured duty 50→25→75% at 1kHz in complete gates. Prior partial POT rotation case closed.

[Retest results and observed evidence](Native_Retest_Supplement_v4/) supplement the unchanged earlier full case CSV and original VCD. The separate newly downloaded VCD was decoded and SHA256-hashed during the actual retest, but its original bytes were lost before durable backup. Only genuine observed excerpts and metrics from that run are included, not a replacement VCD. Earlier original VCD remains preserved exactly. No physical calibration, motion accuracy, safety or equipment claims.

## Evidence scope

The earlier host shim note is preserved separately in [evidence/HOST_SHIM_SCOPE.md](evidence/HOST_SHIM_SCOPE.md). Host-only and native simulator checks must not be confused. Diagram author metadata only was anonymized for review.
