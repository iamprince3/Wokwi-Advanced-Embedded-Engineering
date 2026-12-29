# ESP32 dual-channel predictive vibration anomaly monitor

## Scope
64-bin radix-2 FFT; two synthetic channels; RMS threshold and disagreement persistence. Rule-based condition indicator, no predictive lifetime model or real accelerometers.

## Reproduce
Host: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic host.cpp -o host && ./host`.
Wokwi web: create a NEW matching board project, copy 13_vibration.ino to sketch.ino and add core.h/fixture.h as tabs, replace diagram.json, start simulation and inspect serial monitor at 115200. The diagram contains two analog virtual input knobs and two discrete LED indicators. No physical sensing or actuator output. Use separate sketch.ino/core.h/fixture.h tabs as tested, not the unverified combined sketch.
Arduino CLI candidate FQBN: `esp32:esp32:esp32`; matching core must be installed.
Native Wokwi web simulator compile/runtime passed; real-device target and physical verification remain pending.

Official references: https://docs.wokwi.com/getting-started/supported-hardware ; https://docs.wokwi.com/diagram-format ; https://docs.wokwi.com/guides/serial-monitor .

## Evidence
The shared fixture.h exercises same core used by sketch. Host logs record actual C++ execution; sanitizer rerun not independent additional coverage.

## Interactive simulation (v2)
Set both knobs near 20%; increase either above 60% for three ticks to latch red. Reset simulation to clear fault.

Pin map: Sensor A amplitude 32; Sensor B amplitude 33; green status 25; red warning 26; GND.1 shared, supply 3V3. Each LED has 330 ohm series resistor. Analog scaling 0–4095 to 0–100. Arduino loop samples once per delay(1000) after host-identical fixture self-tests; not hard real time.

## Native acceptance
Actual Wokwi embedded self-test: TOTAL PASS 8 FAIL 0. Native RMS A/B=0.00/0.00 → 3.54/3.54 when both pots increased to End, red alarm latched. No real sensor measurements or electrical control.
