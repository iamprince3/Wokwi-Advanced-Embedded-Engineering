# Precision weighing and dribble batching

**Educational virtual embedded project**. Arduino Mega 2560, 16 MHz, 5 V nominal, 10-bit ADC.

Virtual hopper; ADC target 100–1000 g, ADC valve-flow setting 10–100 g/s. Fixed 100 ms ticks, fast then dribble, predictive cutoff at 1 g tolerance; leak/overflow input inhibits output; reset empties simulated hopper.

## Pin map
- A0: Target grams (0–1023, potentiometer)
- A1: Flow rate (0–1023, potentiometer)
- D15: Fault pushbutton to ground (internal pull-up)
- D16: New batch pushbutton to ground (internal pull-up)
- D10/D11/D12: green/amber/red status LEDs each through 330 ohm resistor.

## Run
Create Arduino Mega Wokwi project; upload sketch.ino, logic.hpp and diagram.json. No third-party libraries. Start simulation; monitor at 115200 baud. Rotate A0/A1 knobs, hold fault button and release; use reset. Firmware updates every 100 ms, serial telemetry every 500 ms.

## Reproduction
Host: g++ -std=c++17 -Wall -Wextra -pedantic test.cpp -o test && ./test; g++ -std=c++17 trace.cpp -o trace && ./trace > trace.csv.

## Scope and limitation
Host model checks are not board compilation, native Wokwi execution, physical validation, or certification. Inputs and actuators are virtual. Do not connect to industrial process, high-energy loads, or real safety equipment. No safety integrity guarantees.

## Executed evidence
- Strict g++ C++17 + UBSan: PASS 32800 assertions.
- Same sketch executed with host-only Arduino shim: 500 loop iterations and 1505 GPIO/setup assertions, 100 serial telemetry rows. See firmware_mock_serial.log.
- Diagram static component graph: 11 parts, 19 edges; no simulator validation.
- trace.csv: actual compiled core trace, 500 rows; educational synthetic stimulus.

## Native Wokwi smoke verification
Actual native Arduino Mega virtual run observed in unsaved preview. Runtime serial: `M1:35.792,M2:564.208,Run:1,Warn:0,Alarm:0`. No fault button scenario or native raw screen recording claimed. No public Wokwi project saved.
