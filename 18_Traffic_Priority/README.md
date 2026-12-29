# Educational traffic-state coordination
Arduino Mega | toy LEDs only, not deployable traffic infrastructure

Finite state machine: NS green → NS yellow → all red → EW green, and the mirrored direction. An explicit pedestrian walk state is only reachable through an all-red state; both direction red outputs are asserted during walk. Queue requests are bounded and requests latch until served. Synthetic arrival patterns are used rather than real traffic surveillance; each step is one virtual time unit, not a recommendation for real signal timing. Alternating resume after pedestrian phase avoids starvation in tested fixtures.

GPIO22–24 NS R/Y/G, 25–27 EW R/Y/G, 28 pedestrian blue LED, 31 virtual pedestrian request button. On start watch alternating phases; click the pedestrian button and observe ped_served increment and phase6, both red LEDs plus pedestrian LED. Actual confirmed native Wokwi phase6 and ped_served=1. Host verified 6/6, including 10,000 simulated steps without conflicting greens and bounded wait in tested pattern only.

Not a design for operating roads; actual signal standards, detection, fail-safe hardware and traffic engineering require independent professional design.
