# Real-time Multi-task Sensor Controller

Educational virtual ESP32 FreeRTOS system. Separate ADC acquisition (100 ms), button processing (20 ms/40 ms debounce) and priority coordinator tasks exchange messages through an eight-entry queue. Alarm enters at ADC ≥3000 and clears at ≤2400; timestamps, sequence and latency diagnostics accompany events.

Native observed checks: 8/8. The native run ended after 41,528 simulated ms with 411 samples and 2 marker events. Host control checks: 12,336. Native queue overload and stale fault injection were not exercised.

## Native exercise
Move the potentiometer through approximately ADC 2050, 3603, 2722, 1601. Verify red alarm toggles ON, holds in the hysteresis band, then clears. Toggle marker with two separate button presses; blue marker LED follows. Inspect sample counts and drop/age diagnostics.

## Open and run
1. Open https://wokwi.com/projects/new/esp32 in a browser.
2. Replace `sketch.ino` and `diagram.json` with these exact files. Use project tab names exactly.
3. Start Simulation, wait for compilation, then inspect Serial Monitor at 115200 baud.
4. Stop Simulation after completing the tests. No saved public project or account changes were used.
5. Any future screen recording must be genuine continuous simulator capture; no recording is included.

## Evidence
`evidence/Native_Wokwi_Serial_Excerpts.txt` preserves selected observed simulator lines, not a full automatically exported log. `evidence/Native_Wokwi_QA.json` records native observed checks separately from host assertions, exact browser copy-back fingerprints and limitations. The native screenshots were observed in the browser but file export was not supported. This archive contains no generated substitute screenshots.

The independent sketch-control host test results are recorded in `evidence/host_test_results.txt`. These do not certify real hardware timing/calibration. Native simulator compilation and runtime were separately confirmed. `pin_map.csv` documents actual wiring. The Wokwi CLI lint emitted one informational note for the default editor ESP32 board type, but no errors or warnings.

## Technical reference
- https://docs.wokwi.com/guides/esp32
- https://docs.wokwi.com/diagram-format
- https://docs.wokwi.com/parts/wokwi-pushbutton
- https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html

- https://docs.wokwi.com/parts/wokwi-potentiometer
