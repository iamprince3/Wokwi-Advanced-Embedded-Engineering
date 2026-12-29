# Encoder-tracked conveyor reject classification
RP2040 | virtual optical classifier, queued position targets and jam detection

A simulated one-way belt produces synthetic quadrature phase changes at intervals mapped to Speed. Every 1.8 s the virtual optical piece is sampled, with a fixed size parameter. Accepted parts are tagged, stored in a bounded FIFO and scheduled 40 encoder edges later. The classifier marks optical values outside 450–850 (10-bit ADC units) or size outside 400–700 as defective. The reject indicator pulses for 250 ms. Illegal quadrature transitions/reversal latch a fault. If parts are queued and no edge arrives for 1.2 s a jam fault latches. Reset aborts tracked items to prevent stale sorting. Invariant: accepted = good + reject + queued + aborted. Drop counts are rejected admissions, not accepted objects.

| GPIO | Signal |
|---|---|
| GP10/11/12 | Run/reject/jam LED |
| GP15/16 | Jam/reset button |
| GP26/27 | Optical/speed knobs |

Run: default knob → good count; hold Jam ≥ 2.5 s when a part is queued; fault must latch and position stop. Release, press Reset; then set Optical Home to 0 and observe reject count. Actual Wokwi saw good=5, reject=2, aborted=1 after this sequence. Host passed 12/12 including encoder position rollover at UINT32_MAX and buffer bounds.

No actual belt or encoder peripheral is connected; edge sequence is synthetic software. Overlapping reject actuations and real detector/transport timing are not physically modeled.
