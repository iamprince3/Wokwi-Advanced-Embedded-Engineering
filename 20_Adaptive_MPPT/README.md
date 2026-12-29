# Adaptive maximum-power-point tracking on a synthetic PV curve
RP2040 | virtual PV estimation, perturb-and-observe optimization, energy bookkeeping

For normalized irradiance G and temperature T (°C), Voc=22-0.075(T-25)+0.5ln(max(0.1,G)); I(V)=5G[1-(V/Voc)^7] inside 0≤V≤Voc. P=VI. Analytic optimum Vmp=Voc*(1/8)^(1/7); compare measured synthetic operating point vs reference. The algorithm probes ±adaptive step, accepts improving power, reverses direction and narrows step when not improving, reinitializes step when irradiance/temp shifts. Bounded V in [1,min(20,0.98Voc)], synthetic G and T ranges. Simulated energy increments P/3600 Wh per virtual second; 200 ms Wokwi interval is acceleration. Fault latches on invalid inputs or Disable and stops power/energy accounting.

GP10 tracking LED when simulated P/Pmax >0.98, GP11 fault, GP15 Disable, GP16 Reset, GP26 Irradiance knob, GP27 temperature. Actual Wokwi tracked 48.92/48.92 W, changed irradiance Home then 17.32/17.32 W; Disable produced 0 W and energy held at 0.6912 Wh; Reset resumed. Host 9/9, four synthetic changing conditions settled >98% analytic optimum.

The PV curve is an educational single-peak model; these ratios are model-tracking results, not converter efficiency, physical PV performance or partial-shading capability.
