# Closed-loop Motor Speed Control | Arduino Mega 2560

## Engineering objective
Maintain a commanded speed when a modeled load changes, using measured tach pulses and PWM rather than assuming the command equals speed.

**Scope:** virtual plant in firmware; no physical motor, torque/current, real power driver, calibrated transducer or certified protection. The simulator routes actual digital pulses from D7 to interrupt D2, and displays PWM on LED/analyzer. Host-shim checks are not Wokwi/AVR execution.

## Architecture and equations
Setpoint pot/serial -> PID + interlocks -> D9 PWM -> LED/analyzer. Separate first-order VIRTUAL plant reads PWM command -> D7 virtual tach pulse source -> actual loopback wire D2 interrupt -> measured RPM -> PID.

Assumed plant dω/dt = (3000×u/255×[1−0.35L/100]−ω)/0.45, with ω RPM, u PWM 0–255 and virtual load L=0–100%. Euler design step 20 ms. Two tach pulses/rev; measured RPM = 60,000,000/(2×measured period µs). PID control step 100 ms, KP=0.085, KI=0.24, KD=0.003 (PWM/RPM-scaled units); derivative on measured PV, saturation-boundary integral tracking. No physical current/torque or hard real-time claim.

## Pin map
| Mega pin | Function |
|---|---|
| A0 / A1 | virtual setpoint 0–2400 RPM / load 0–100% |
| D9 | PWM indicator, LED/220Ω and analyzer |
| D7 → D2 | generated tach output to actual interrupt input |
| D22 / D23 | START / STOP buttons, active low |
| D24 | slide right: tach loss injection, active low |
| D25 | RESET |
| D26 / D27 | RUN/FAULT LEDs, each 220Ω |
| Pots | SIG, 5V, GND |
| Logic analyzer | D0…D7: PWM, tach out/in, run, fault, stop, loss, reset |

## Run in Wokwi
Create Arduino Mega Arduino project; paste exact sketch.ino and diagram.json in their separate editor tabs. No external libraries. Start and open Serial Monitor at 115200, newline-terminated commands. START/STOP/RESET or buttons; SP 1200, LOAD 0 numeric overrides; POT resumes knob mode; STATUS reports command, tach measured RPM, modeled RPM, PWM and load. Move loss switch right while running above 250 RPM (left to restore); RESET stays stopped and requires fresh START. Release STOP; no automatic restart. Stop sim to export original analyzer VCD if supported.

## Host source checks
11/11 deterministic host-only shim groups after correcting initial saturation check. Host 1200 RPM command converged to measured 1200 with duty 102; 50% modeled load converged to 1200 with duty 124; infeasible 2400 RPM/full load saturated duty255 with model 1950RPM. These numbers are **host-shim observations**, not native simulator or physical tests. The separate native acceptance results now record the actual observed run; source-stage checks remain host-only.

## Learning exercises
1. Calculate RPM from tach period (1000RPM at 2 pulses/rev -> 30ms), compare actual virtual edge interval.
2. Record baseline and virtual load disturbance; distinguish SP, plant state and tach measurement.
3. Test infeasible target, explain anti-windup and saturation.
4. Inject missing tach, observe PWM zero and reset/restart logic.
5. Compare actual PWM duty via original VCD; no industrial safety claim.

Sources: [Mega](https://docs.wokwi.com/parts/wokwi-arduino-mega), [pot](https://docs.wokwi.com/parts/wokwi-potentiometer), [diagram](https://docs.wokwi.com/diagram-format), [logic analyzer](https://docs.wokwi.com/guides/logic-analyzer), [switch](https://docs.wokwi.com/parts/wokwi-slide-switch).

## Official diagram lint
Wokwi CLI v0.29.1 offline lint with warnings-as-errors returned exit 0. Removed optional switch value and custom analyzer names flagged by bundled schema; default left position and D0–D7 map documented above.


## Native simulator verification (28 December 2026)

The unchanged source and diagram were read back exactly and compiled in the actual Wokwi simulator. See the original VCD, observed serial excerpts, and per-case statuses in [Native_Runtime_Evidence](Native_Runtime_Evidence/). The original NOT_RUN acceptance *plan* remains preserved as a baseline; the separate results are authoritative for the observed run.

## Evidence scope

The earlier host shim note is preserved separately in [evidence/HOST_SHIM_SCOPE.md](evidence/HOST_SHIM_SCOPE.md). Host-only and native simulator checks must not be confused. Diagram author metadata only was anonymized for review.
