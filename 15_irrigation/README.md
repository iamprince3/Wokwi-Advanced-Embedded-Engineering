# ESP32 irrigation leak and water balance monitor

## Scope
Synthetic 100 L effective root-zone bucket; moisture input mapped directly to storage liters (1% = 1 L). One-minute fixture, persistence on >2 L unexplained loss. No flow meters or irrigation valve control.

## Reproduce
Host: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic host.cpp -o host && ./host`.
Wokwi web: create a NEW matching board project, copy 15_irrigation.ino to sketch.ino and add core.h/fixture.h as tabs, replace diagram.json, start simulation and inspect serial monitor at 115200. The diagram contains two analog virtual input knobs and two discrete LED indicators. No physical sensing or actuator output. Use separate sketch.ino/core.h/fixture.h tabs as tested, not the unverified combined sketch.
Arduino CLI candidate FQBN: `esp32:esp32:esp32`; matching core must be installed.
Native Wokwi web simulator compile/runtime passed; real-device target and physical verification remain pending.

Official references: https://docs.wokwi.com/getting-started/supported-hardware ; https://docs.wokwi.com/diagram-format ; https://docs.wokwi.com/guides/serial-monitor .

## Evidence
The shared fixture.h exercises same core used by sketch. Host logs record actual C++ execution; sanitizer rerun not independent additional coverage.

## Interactive simulation (v2)
First knob flow 0–10 L/min, second observed storage 0–100 L. Adjust storage according to inflow minus 1 to avoid residual. Green = virtual irrigation command; red = persistent unexplained loss. Reset simulation to clear latch.

Pin map: Virtual inlet flow 32; Observed storage liters 33; green status 25; red warning 26; GND.1 shared, supply 3V3. Each LED has 330 ohm series resistor. Analog scaling 0–4095 to 0–100. Arduino loop samples once per delay(1000) after host-identical fixture self-tests; not hard real time.

## Native acceptance
Actual Wokwi embedded self-test: TOTAL PASS 11 FAIL 0. Native cumulative residual=29 → 38 → 47 → ... → 119 L after flow knob End while observed moisture remained 0; red alarm. No real sensor measurements or electrical control.
