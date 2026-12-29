# ESP32 virtual microgrid demand arbitration

## Scope
Synthetic integer kW budget; priority loads 30/25/20/15 kW; 20 kW battery allowance above 30% SOC. SOC is input only, not integrated. No electrical I/O, inverter or protection.

## Reproduce
Host: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic host.cpp -o host && ./host`.
Wokwi web: create a NEW matching board project, copy 11_microgrid.ino to sketch.ino and add core.h/fixture.h as tabs, replace diagram.json, start simulation and inspect serial monitor at 115200. The diagram contains two analog virtual input knobs and two discrete LED indicators. No physical sensing or actuator output. Use separate sketch.ino/core.h/fixture.h tabs as tested, not the unverified combined sketch.
Arduino CLI candidate FQBN: `esp32:esp32:esp32`; matching core must be installed.
Native Wokwi web simulator compile/runtime passed; real-device target and physical verification remain pending.

Official references: https://docs.wokwi.com/getting-started/supported-hardware ; https://docs.wokwi.com/diagram-format ; https://docs.wokwi.com/guides/serial-monitor .

## Evidence
The shared fixture.h exercises same core used by sketch. Host logs record actual C++ execution; sanitizer rerun not independent additional coverage.

## Interactive simulation (v2)
Turn both knobs high to restore all loads after two ticks; lower them to shed loads. Red indicates at least one unmet load. SOC fixed 50%.

Pin map: PV capacity kW 32; Grid capacity kW 33; green status 25; red warning 26; GND.1 shared, supply 3V3. Each LED has 330 ohm series resistor. Analog scaling 0–4095 to 0–100. Arduino loop samples once per delay(1000) after host-identical fixture self-tests; not hard real time.

## Native acceptance
Actual Wokwi embedded self-test: TOTAL PASS 131 FAIL 0. Native mask=0 → 15 when both virtual pots increased to End, green status LED. No real sensor measurements or electrical control.
