# Actual Wokwi simulation screenshots

Ten original, unedited browser JPEG captures from the ten virtual projects. Five were captured while running, and five after stopping with their actual serial output retained. These are educational simulation screenshots, not physical hardware tests, field measurements, safety certifications or continuous recordings. Wokwi interface and board graphics are shown for attribution and documentation; no claim is made to ownership of the simulator or example templates. Refer to each project's source, README and evidence files for the measured scenario details.

## 01 — EV Battery

[Open original screenshot](01_EV_Battery/evidence/Wokwi_01_BMS_Full_Actual_Run.jpg)

Running image: native Blue Pill simulation; SELFTEST 15/15 displayed, 3671 mV each, green permit LED. The header is the original public Wokwi STM32 Blue Pill analogRead() example by urish; the firmware and circuitry shown are the independently authored battery-monitor fixture, not a claim of ownership of that template.

## 02 — Mega MotorSpeed

[Open original screenshot](02_Mega_MotorSpeed/evidence/Wokwi_02_Motor_Actual_Run.jpg)

Running image: simulated motor-speed controller, 1201 RPM setpoint, tach feedback and virtual PWM; no physical motor.

## 03 — Pico DigitalMeasurement

[Open original screenshot](03_Pico_DigitalMeasurement/evidence/Wokwi_03_Logic_Native_Fitted_Actual.jpg)

Stopped view retaining actual native serial output: 1 kHz reference and 2 kHz PWM settling to 75% duty. This is not evidence of later input-specific retests.

## 04 — Modbus RTU

[Open original screenshot](04_Modbus_RTU/evidence/Wokwi_04_Modbus_Actual_Run.jpg)

Running image: one simulated Mega with two UARTs; expected dropped/truncated frame and timeout evidence, fixture complete. Not a physical isolated RS-485 interface.

## 05 — RTOS Sensor Controller

[Open original screenshot](05_RTOS_Sensor_Controller/evidence/Wokwi_05_RTOS_Actual_Run.jpg)

Running image: ESP32 virtual RTOS fixture, ADC at 4095 and red alarm; no sequence gaps or missed deadlines in displayed lines.

## 06 — Environmental IoT Node

[Open original screenshot](06_Environmental_IoT_Node/evidence/Wokwi_06_Environmental_Node_Actual.jpg)

Stopped view retaining actual DHT/serial output: 26 °C and 65% RH at displayed sample, Wi-Fi connected at recorded sample, serial-only output; not external telemetry.

## 07 — Intelligent Event Logger

[Open original screenshot](07_Intelligent_Event_Logger/evidence/Wokwi_07_Event_Logger_Actual.jpg)

Stopped view retaining actual serial: VERIFY PASS records=12, last sequence=12, boot=2. Virtual SD restart only, not physical storage durability.

## 08 — Pico TwoAxisPosition

[Open original screenshot](08_Pico_TwoAxisPosition/evidence/Wokwi_08_XY_Native_Actual.jpg)

Stopped view retaining actual serial: X_HOME_TIMEOUT and FAULT state, valid=0. This image does not demonstrate later mid-motion or held E-stop cases.

## 09 — Embedded Power Energy Meter

[Open original screenshot](09_Embedded_Power_Energy_Meter/evidence/Wokwi_09_Power_Meter_Actual.jpg)

Stopped view retaining actual serial: synthetic zero-current reverse-mode sample; LCD blank after stop. No mains measurement or meter calibration.

## 10 — Industrial Controller

[Open original screenshot](10_Industrial_Controller/evidence/Wokwi_10_Industrial_Controller_Actual_Run.jpg)

Running image: native Blue Pill simulation, SELFTEST 27/27 and idle state, green READY indicator. The header is the original public Wokwi STM32 Blue Pill analogRead() example by urish; independently authored controller logic and circuit are shown. This single image does not prove every interlock test.
