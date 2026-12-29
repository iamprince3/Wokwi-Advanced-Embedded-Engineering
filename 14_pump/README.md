# Mega fault-tolerant virtual pump station

## Scope
Virtual level%, start 70, stop 35; availability-driven failover and least runtime lead selection. No physical pumps, switching outputs, or motor protection.

## Reproduce
Host: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic host.cpp -o host && ./host`.
Wokwi web: create a NEW matching board project, copy 14_pump.ino to sketch.ino and add core.h/fixture.h as tabs, replace diagram.json, start simulation and inspect serial monitor at 115200. The diagram contains two analog virtual input knobs and two discrete LED indicators. No physical sensing or actuator output. Use separate sketch.ino/core.h/fixture.h tabs as tested, not the unverified combined sketch.
Arduino CLI candidate FQBN: `arduino:avr:mega`; matching core must be installed.
Native Wokwi web simulator compile/runtime passed; real-device target and physical verification remain pending.

Official references: https://docs.wokwi.com/getting-started/supported-hardware ; https://docs.wokwi.com/diagram-format ; https://docs.wokwi.com/guides/serial-monitor .

## Evidence
The shared fixture.h exercises same core used by sketch. Host logs record actual C++ execution; sanitizer rerun not independent additional coverage.

## Interactive simulation (v2)
First knob >70 starts a pump and <35 stops it. Availability knob 0–24 means both, 25–49 A only, 50–74 B only, >=75 neither. Red reserved for fault, and pump index is serial.

Pin map: Virtual tank level A0; Availability selector A1; green status 8; red warning 9; GND.1 shared, supply 5V. Each LED has 330 ohm series resistor. Analog scaling 0–1023 to 0–100. Arduino loop samples once per delay(1000) after host-identical fixture self-tests; not hard real time.

## Native acceptance
Actual Wokwi embedded self-test: TOTAL PASS 10 FAIL 0. Native pump=0 → 1 with level knob at End, then pump=0 with availability knob End and red alarm. No real sensor measurements or electrical control.
