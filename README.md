# Wokwi Advanced Embedded Engineering

Independent virtual embedded-systems projects for learning, engineering documentation and repeatable simulation. Each numbered project has its own firmware, wiring diagram and native Wokwi evidence. A completed native simulator run is not a physical commissioning result, commercial specification or safety certification.

## Actual simulation screenshot gallery

**10 original Wokwi captures · 5 running · 5 stopped with retained native serial output**

Click any screenshot to open the original full-size JPEG. The gallery documents virtual simulation behavior only, not physical hardware testing or safety certification.

| Actual Wokwi screenshot | Actual Wokwi screenshot |
|:---:|:---:|
| **01 · Adaptive EV Battery Monitoring**<br>[![Original Wokwi virtual simulation screenshot of Adaptive EV Battery Monitoring — running](01_EV_Battery/evidence/Wokwi_01_BMS_Full_Actual_Run.jpg)](01_EV_Battery/evidence/Wokwi_01_BMS_Full_Actual_Run.jpg)<br><sub>RUNNING · 15/15 self-tests, green permit; STM32 template credit retained.</sub> | **02 · Closed-loop DC Motor Speed Controller**<br>[![Original Wokwi virtual simulation screenshot of Closed-loop DC Motor Speed Controller — running](02_Mega_MotorSpeed/evidence/Wokwi_02_Motor_Actual_Run.jpg)](02_Mega_MotorSpeed/evidence/Wokwi_02_Motor_Actual_Run.jpg)<br><sub>RUNNING · virtual 1201 RPM target, tach feedback and PWM.</sub> |
| **03 · Digital Frequency & PWM Measurement**<br>[![Original Wokwi virtual simulation screenshot of Digital Frequency & PWM Measurement — stopped, retained serial log](03_Pico_DigitalMeasurement/evidence/Wokwi_03_Logic_Native_Fitted_Actual.jpg)](03_Pico_DigitalMeasurement/evidence/Wokwi_03_Logic_Native_Fitted_Actual.jpg)<br><sub>STOPPED · retained native log, 1 kHz reference and 2 kHz / 75% PWM.</sub> | **04 · Industrial Modbus RTU Protocol Tester**<br>[![Original Wokwi virtual simulation screenshot of Industrial Modbus RTU Protocol Tester — running](04_Modbus_RTU/evidence/Wokwi_04_Modbus_Actual_Run.jpg)](04_Modbus_RTU/evidence/Wokwi_04_Modbus_Actual_Run.jpg)<br><sub>RUNNING · virtual UART exception/timeout and fixture complete.</sub> |
| **05 · Real-time Multitask Sensor Controller**<br>[![Original Wokwi virtual simulation screenshot of Real-time Multitask Sensor Controller — running](05_RTOS_Sensor_Controller/evidence/Wokwi_05_RTOS_Actual_Run.jpg)](05_RTOS_Sensor_Controller/evidence/Wokwi_05_RTOS_Actual_Run.jpg)<br><sub>RUNNING · ADC alarm triggered; no dropped samples in displayed rows.</sub> | **06 · Smart Environmental IoT Node**<br>[![Original Wokwi virtual simulation screenshot of Smart Environmental IoT Node — stopped, retained serial log](06_Environmental_IoT_Node/evidence/Wokwi_06_Environmental_Node_Actual.jpg)](06_Environmental_IoT_Node/evidence/Wokwi_06_Environmental_Node_Actual.jpg)<br><sub>STOPPED · retained 26°C, 65% RH and virtual Wi-Fi sample.</sub> |
| **07 · Intelligent Event Data Logger**<br>[![Original Wokwi virtual simulation screenshot of Intelligent Event Data Logger — stopped, retained serial log](07_Intelligent_Event_Logger/evidence/Wokwi_07_Event_Logger_Actual.jpg)](07_Intelligent_Event_Logger/evidence/Wokwi_07_Event_Logger_Actual.jpg)<br><sub>STOPPED · retained VERIFY PASS, 12 records, boot generation 2.</sub> | **08 · Two-axis Stepper Position Controller**<br>[![Original Wokwi virtual simulation screenshot of Two-axis Stepper Position Controller — stopped, retained serial log](08_Pico_TwoAxisPosition/evidence/Wokwi_08_XY_Native_Actual.jpg)](08_Pico_TwoAxisPosition/evidence/Wokwi_08_XY_Native_Actual.jpg)<br><sub>STOPPED · retained homing-timeout fault and invalid position.</sub> |
| **09 · Embedded Power & Energy Meter**<br>[![Original Wokwi virtual simulation screenshot of Embedded Power & Energy Meter — stopped, retained serial log](09_Embedded_Power_Energy_Meter/evidence/Wokwi_09_Power_Meter_Actual.jpg)](09_Embedded_Power_Energy_Meter/evidence/Wokwi_09_Power_Meter_Actual.jpg)<br><sub>STOPPED · retained synthetic zero-current reverse-mode sample; LCD blank after stop.</sub> | **10 · Fault-tolerant Industrial Controller**<br>[![Original Wokwi virtual simulation screenshot of Fault-tolerant Industrial Controller — running](10_Industrial_Controller/evidence/Wokwi_10_Industrial_Controller_Actual_Run.jpg)](10_Industrial_Controller/evidence/Wokwi_10_Industrial_Controller_Actual_Run.jpg)<br><sub>RUNNING · 27/27 self-tests and idle ready; STM32 template credit retained.</sub> |

**Runtime videos:** authentic continuous screen recordings are still pending; no slideshow, fabricated simulation or dummy video is linked. The STM32 screenshots for projects 01 and 10 retain the original editor header, “STM32 Blue Pill analogRead() by urish”; the custom firmware and circuitry are independent fixtures. No ownership is claimed for the template or Wokwi UI. See the [full screenshot evidence index](SCREENSHOT_EVIDENCE.md) for capture-state details.

*Publication update: the source-only evidence-boundaries statement further below describes the original source release. The ten actual screenshots above were added in a separate, verified evidence release.*

## Projects and actual validation

| # | Project | Target | Observed simulator behavior | Independent checks and limits |
|---|---|---|---|---|
| 01 | [Adaptive EV Battery Monitoring](01_EV_Battery/README.md) | STM32 Blue Pill | Embedded self-test 15/15; GUI rail fault, UV/OV sweep, latch/reset and permit response verified. | 3,088 independent host assertions; thermal trip and calibration not separately exercised in the GUI. |
| 02 | [Closed-loop DC Motor Speed Controller](02_Mega_MotorSpeed/README.md) | Arduino Mega | 10/10 native acceptance cases; tach-loopback 1195–1203 RPM at 1200 target, virtual load disturbance, saturation, STOP and tach-loss reset/restart verified. Original VCD verified. | 11/11 host-only groups; virtual plant and generated tach, not physical motor/encoder performance. |
| 03 | [Digital Frequency and PWM Measurement](03_Pico_DigitalMeasurement/README.md) | Raspberry Pi Pico | 9/9 cumulative native acceptance; reference 1 kHz/50%, PWM 500 Hz/25% and 2 kHz/75%, static LOW/HIGH, invalid commands; supplemental actual knob ADC512→256→768 measured duty 50→25→75% at 1 kHz. | 9/9 host-only groups; not calibrated instrumentation. Earlier original VCD retained; new retest VCD observations retained, waveform bytes unavailable. |
| 04 | [Industrial Modbus RTU Protocol Tester](04_Modbus_RTU/README.md) | Arduino Mega | Embedded self-test 11/11; wired virtual UART six-scenario fixture, 2 normal replies, 3 intended timeouts, 1 exception, zero unexpected; live register 512→800 verified. | 352 independent host assertions + six mocked UART cases; TTL, single MCU, no physical RS-485 or conformance testing. |
| 05 | [Real-time Multi-task Sensor Controller](05_RTOS_Sensor_Controller/README.md) | ESP32 | 8/8 observed native checks; 411 samples and 2 marker events through 41,528 simulated ms. | 12,336 host control checks; native queue overload/stale injection not exercised. |
| 06 | [Smart Environmental IoT Node](06_Environmental_IoT_Node/README.md) | ESP32 | 10/10 observed native checks; 23 sample records, virtual Wi-Fi, alarm hysteresis and sensor fault recovery. | 48,989 host checks; external telemetry delivery, calibration and native reconnect fault not verified. |
| 07 | [Intelligent Event Data Logger](07_Intelligent_Event_Logger/README.md) | ESP32 | 12 actual CRC/chronology-verified records across 2 boot generations; controlled reboot preserved virtual SD records. Occupied burst retained 7 and dropped 5; empty FIFO case host-only. | 584 host core assertions. Full SD/power-loss durability, empty-FIFO native scenario and standalone S command not verified. |
| 08 | [Two-axis Stepper Position Controller](08_Pico_TwoAxisPosition/README.md) | Raspberry Pi Pico | 11/11 cumulative native acceptance; home, forward/reverse310/220 steps, actual XMAX mid-motion stopped at305/305, held E-stop RESET rejected and released reset accepted. | 19/19 host-only groups; earlier original VCD retained; new retest VCD observations retained, waveform bytes unavailable. Not physical positioning/safety validation. |
| 09 | [Embedded Power and Energy Meter](09_Embedded_Power_Energy_Meter/README.md) | Arduino Mega | Embedded self-test 35/35; 8 numerical serial rows verified, four modes, zero-load and Wh reset. | 35/35 host baseline and 20,480 independent full ADC-range/mode checks; synthetic waveform only, not calibrated metrology. |
| 10 | [Fault-tolerant Industrial Automation Controller](10_Industrial_Controller/README.md) | STM32 Blue Pill | Embedded self-test 27/27; actual START, E-stop interlock and reset, complete FILL→MIX→DRAIN→IDLE verified. | 3,082 independent host assertions; no real machinery, independent safety certification or physical redundancy. |

## Reproduce
Open the corresponding numbered folder. Follow its README and paste the exact firmware and wiring diagram into a new unsaved Wokwi editor for the indicated board. Install only the named library dependencies if necessary. Start Simulation, inspect the actual Serial Monitor, exercise the listed virtual controls and stop. The project files are independent; do not combine them into one firmware.

## Evidence boundaries
All ten firmware projects compiled and ran on their native Wokwi target; acceptance scope varies. Projects 02/03/08 have **30/30 cumulative native acceptance cases** across separate observed runs (10+9+11): earlier 27 PASS and 3 PARTIAL, three partial cases closed in actual retests. [Cumulative case register](NATIVE_ACCEPTANCE_REGISTER_02_03_08.csv). The original case CSVs remain intact, and supplemental results/observations document retests. Project 07 separately discloses the occupied-FIFO result as partial and other unrun cases; this is not a claim all acceptance conditions for all projects passed. For projects 02/03/08, the original NOT_RUN plan and source-stage QA are historical baselines; the original native acceptance Results CSV is historical for its run; cumulative register and supplemental cases document additional runs. Three original earlier virtual logic-analyzer VCD files are included without any modification. Two separately downloaded retest VCD files were analyzed and hashed but original raw bytes were lost before durable backup; supplemental actual observed serial and analysis records are included, not recreated waveforms. Diagram connectivity and firmware are unchanged from tested inputs; author metadata was anonymized only, so published diagram file SHA differs from the originally tested diagram SHA.

Native observed serial excerpts or transcribed observations are distinct from host-only checks, diagram lint, and test plans. No screenshots, altered simulator result rows or physical deployment claims are provided. External services, credentials and personal information are not included. Simulated power or battery values are educational fixtures, not real high-voltage measurements.

## Dependencies and rights
Firmware includes standard Arduino/STM32/ESP32 core components and, where declared, external Wokwi-installable libraries. Their sources and platform assets are not redistributed; each dependency is governed by its own terms. Original project materials are retained without an imposed open-source license. Publication and licensing remain subject to owner approval.


## Additional educational Wokwi projects (11–20)

These ten additional independent virtual embedded examples compiled and executed in Wokwi on 28 Dec 2026. Projects 11–15 recorded 181/181 shared native fixture assertions and five live virtual input scenarios. Projects 16–20 recorded five live virtual input scenarios, and 51/51 separate host-side model checks (not native fixture tests). No hardware run, physical deployment, exported screenshots, or measured physical performance is claimed. No Wokwi project was saved or published. Consult each project README for source and board setup.

- [11_microgrid](11_microgrid/README.md)
- [12_threephase](12_threephase/README.md)
- [13_vibration](13_vibration/README.md)
- [14_pump](14_pump/README.md)
- [15_irrigation](15_irrigation/README.md)
- [16_Conveyor_Tracking](16_Conveyor_Tracking/README.md)
- [17_Thermal_MPC](17_Thermal_MPC/README.md)
- [18_Traffic_Priority](18_Traffic_Priority/README.md)
- [19_Redundant_Fusion](19_Redundant_Fusion/README.md)
- [20_Adaptive_MPPT](20_Adaptive_MPPT/README.md)
