# RP2040 three-phase synthetic power-quality analyzer

## Scope
64 samples per ideal fundamental period; coherent synthetic samples; RMS, real power, PF and fifth harmonic ratio. No ADC, mains, frequency estimate, or full IEC THD claim.

## Reproduce
Host: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic host.cpp -o host && ./host`.
Wokwi web: create a NEW matching board project, copy 12_threephase.ino to sketch.ino and add core.h/fixture.h as tabs, replace diagram.json, start simulation and inspect serial monitor at 115200. The diagram contains two analog virtual input knobs and two discrete LED indicators. No physical sensing or actuator output. Use separate sketch.ino/core.h/fixture.h tabs as tested, not the unverified combined sketch.
Arduino CLI candidate FQBN: `rp2040:rp2040:rpipico`; matching core must be installed.
Native Wokwi web simulator compile/runtime passed; real-device target and physical verification remain pending.

Official references: https://docs.wokwi.com/getting-started/supported-hardware ; https://docs.wokwi.com/diagram-format ; https://docs.wokwi.com/guides/serial-monitor .

## Evidence
The shared fixture.h exercises same core used by sketch. Host logs record actual C++ execution; sanitizer rerun not independent additional coverage.

## Interactive simulation (v2)
Second knob >10% fifth harmonic ratio lights red; current is fixed synthetic 14 A peak, first knob varies voltage amplitude 50–325 V (virtual only).

Pin map: Voltage amplitude GP26; Fifth harmonic ratio GP27; green status GP14; red warning GP15; GND.1 shared, supply 3V3. Each LED has 330 ohm series resistor. Analog scaling 0–4095 to 0–100. Arduino loop samples once per delay(1000) after host-identical fixture self-tests; not hard real time.

## Native acceptance
Actual Wokwi embedded self-test: TOTAL PASS 21 FAIL 0. Native THD5=0.00 → 1.00 with harmonic knob increasing; three-phase virtual power=1050.00 fixed; red warning LED. No real sensor measurements or electrical control.
