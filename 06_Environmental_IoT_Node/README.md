# Smart Environmental IoT Node

Educational virtual ESP32 environment node: DHT22 (GPIO21), LDR analog (GPIO34) and an active-low simulated sensor-fault input (GPIO27). Local serial JSON reports validated temperature, humidity, light, alarms, state and sample sequence. Wokwi-GUEST Wi-Fi association is native; there is deliberately no external HTTP/MQTT destination or credential.

**Install** the Wokwi Library Manager entry `DHT sensor library for ESPx` matching the included `libraries.txt` before Start.

Native observed checks: 10/10. The run showed 23 telemetry samples through 59,371 simulated ms. Host control checks: 48,989. No physical calibration, external telemetry delivery or native reconnect fault test claimed.

## Native exercise
Adjust DHT22 from 24°C/40% RH to 35°C/80%, then 29°C/72% (hold), then 26°C/65% (clear). Change light from 500 lux to 10 lux, then hold the fault button across a sample period and release. Verify null invalid DHT fields, retained invalid counter, then recovered valid values. Observe actual connected Wi-Fi status and delivery: serial_only.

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

- https://docs.wokwi.com/parts/wokwi-dht22
- https://docs.wokwi.com/parts/wokwi-photoresistor-sensor
- https://docs.wokwi.com/guides/esp32-wifi
- https://docs.wokwi.com/guides/libraries
