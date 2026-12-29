# Three-zone finite-set predictive thermal control
ESP32 | virtual thermal process and bounded finite-horizon optimization

Each zone has C=100 J/K, heat loss 1.6 W/K, interzone coupling 0.4 W/K, and 80 W per normalized heater unit. Discrete virtual dt=1 s:
T_i(next)=T_i+[80*u_i - 1.6*(T_i-Tamb) + Σ0.4*(T_j-T_i)]/100.
At each tick, enumerate {0,0.5,1}^3 and require Σu≤1.5 (120 W maximum). Predict 15 steps under constant candidate u, penalizing squared error against [39,42,40] °C, predicted over-temperature, power command and input switching. Select minimum. Each simulator 200 ms is one synthetic second; not calibrated wall-time thermal dynamics. On invalid sensor or overtemp, latch fault and inhibit heating; this simplified model freezes its state while invalid rather than simulating passive cool-down. Reset requires valid sensors and T≤50 °C.

GPIO D18/D19/D21 Zone LEDs (0/50/100% indicator), D23 Fault, D25 sensor fault button, D26 reset, D34 ambient knob. Use D-prefix on DevKit v1 diagram pins.

Native actual Wokwi verified 120 W virtual command → 0 W on sensor fault → 120 W after reset, then T1/T2/T3=39.28/42.77/40.24°C at ambient25.01°C and 80 W. Host 11/11 checks include 500 virtual seconds, all heater budget bounds and target error. Not a physical process controller or temperature-rated device.
