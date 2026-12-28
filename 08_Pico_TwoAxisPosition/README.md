# Precision Two-axis Position Controller | Raspberry Pi Pico RP2040

## Engineering objective
Coordinate two virtual stepper axes toward bounded target coordinates with homing, hard/soft limits, directional interlocks and a fault state. Position is an open-loop commanded pulse estimate, not encoder-measured physical position.

## Architecture and mathematics
HOME/MOVE/RESET/STOP + manual simulated limit switches -> bounded state machine/limit checks -> digital differential analyzer DDA -> separate X and Y STEP/DIR -> A4988 -> virtual motors. Common active-low ENABLE, moving and fault indicators; serial commanded positions.

Assumed 200 full steps/revolution, 8 mm/rev virtual pitch -> 25 steps/mm (0.04 mm command quantization). Target limits 0–40mm each axis (0–1000 steps). DDA schedules max(abs(Δx),abs(Δy)) ticks, accumulating each axis's absolute pulse demand, simultaneous ticks where needed. Position increments only when STEP rising pulses are emitted. No physical mechanics, load/torque, backlash, stall detection, motion safety or measured positioning accuracy. Stepper display is shaft count/angle; homing software zeros its commanded coordinate, so compare relative display change rather than absolute zero.

## Wiring
| Pico pin | Function |
|---|---|
| GP2/GP3 | X STEP/DIR |
| GP4/GP5 | Y STEP/DIR |
| GP6 | both A4988 ENABLE active low |
| GP8/GP9 | X MIN/MAX virtual switched limits active low |
| GP10/GP11 | Y MIN/MAX virtual switched limits active low |
| GP12 | E-STOP button |
| GP13/GP14 | HOME/RESET buttons |
| GP15/GP16 | moving/fault LEDs, 220Ω |
| 3V3/GND | both A4988 VDD, RESET/SLEEP high; MS1/2/3 low |
| A4988 1B/1A/2A/2B | B-/B+/A+/A- motor coils |
| Analyzer D0…D7 | X STEP/DIR, Y STEP/DIR, ENABLE, E-STOP, Xmin, Ymin |

VMOT intentionally not connected since Wokwi digital driver ignores motor supply. Not physical motor wiring instructions; no real industrial operation.

## Run in Wokwi
New Raspberry Pi Pico Arduino project; paste sketch.ino and diagram.json; no external libraries. Serial 115200, newline-terminated. Limits default left=released, right=active.
1. HOME: SEEK_X. Move X MIN right within ~6 virtual sec.
2. After 20-step backoff, REL_X. Move X MIN left, await LATCH_X, then right to relatch.
3. SEEK_Y: release X MIN left; repeat Y MIN right, wait REL_Y, left, LATCH_Y, right. HOME_DONE X0 Y0; release both switches.
4. MOVE 12.4 8.8 -> 310 X and 220 Y commanded steps. Compare relative stepper display; wait HOMED.
5. MOVE 0 0 returns reference; MOVE 41 0 rejected.
6. Move and assert axis MAX while approaching: FAULT, ENABLE inactive, position invalid. Release switch, RESET, fresh HOME.
7. E-STOP / STOP disables drivers and invalidates position; RESET cannot bypass active E-STOP or contradictory switch states.
8. Seek with no home switch within limit to observe bounded timeout. Stop the simulation to export real VCD if available.

## Host source checks
19/19 deterministic host-only groups. DDA emitted 310 X and 220 Y host-observed rising calls for MOVE12.4 8.8; reverse to zero, invalid/NaN commands, directional fault, reset/rehome and home watchdog checked. Host shim is not Wokwi native runtime/encoder/field measurement. Separate native acceptance results now record actual observed execution.

## Learning exercises
1. Calculate 25 steps/mm and 0.04mm quantization, not actual precision.
2. Compare X/Y rising-edge counts from actual VCD to commanded move; verify shared EN and direction.
3. Explain homing backoff and re-latch vs continuous encoder feedback.
4. Test direction-sensitive MAX and soft bounds separately.
5. Demonstrate rehome after simulated E-STOP and limitations for real slip/safety.

Sources: [Pi Pico](https://docs.wokwi.com/parts/wokwi-pi-pico), [A4988](https://docs.wokwi.com/parts/wokwi-a4988), [stepper](https://docs.wokwi.com/parts/wokwi-stepper-motor), [slide switch](https://docs.wokwi.com/parts/wokwi-slide-switch), [logic analyzer](https://docs.wokwi.com/guides/logic-analyzer), [diagram](https://docs.wokwi.com/diagram-format).

## Official diagram lint
Wokwi CLI v0.29.1 offline lint with warnings-as-errors returned exit 0. Removed optional switch value and custom analyzer names flagged by bundled schema; default left position and D0–D7 map documented above.


## Native simulator verification (28 December 2026)

The unchanged source and diagram were read back exactly and compiled in the actual Wokwi simulator. See the original VCD, observed serial excerpts, and per-case statuses in [Native_Runtime_Evidence](Native_Runtime_Evidence/). The original NOT_RUN acceptance *plan* remains preserved as a baseline; the separate results are authoritative for the observed run.

## Cumulative native retest supplement (28 December 2026)

Cumulative acceptance 11/11. XMAX switched during actual motion (MOVE40 40; same directional criterion): moving at steps278/278 then stopped at305/305, fault and position invalid. Held virtual E-stop rejected RESET; release and RESET restored UNHOMED. Prior two partial cases closed.

[Retest results and observed evidence](Native_Retest_Supplement_v4/) supplement the unchanged earlier full case CSV and original VCD. The separate newly downloaded VCD was decoded and SHA256-hashed during the actual retest, but its original bytes were lost before durable backup. Only genuine observed excerpts and metrics from that run are included, not a replacement VCD. Earlier original VCD remains preserved exactly. No physical calibration, motion accuracy, safety or equipment claims.

## Evidence scope

The earlier host shim note is preserved separately in [evidence/HOST_SHIM_SCOPE.md](evidence/HOST_SHIM_SCOPE.md). Host-only and native simulator checks must not be confused. Diagram author metadata only was anonymized for review.
