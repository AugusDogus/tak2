# Level reach with native overrides ON (tools/port/level_reach.py)

Per level state: an input tape recorded with overrides OFF (deterministic clock, fuzzed stick and buttons from the state on), replayed with the
experimental list ON and OFF; compared per frame (tools/port/ov_compare.py: position, level, picture, audio). PASS = identical.

| level | from frame | frames | overrides on | result | first divergence | culprit(s) / void results read |
|---|---|---|---|---|---|---|
| L_DRMFORT | 3300 | 1800 | 3433 | PASS |  |  |
| L_DRMTWR | 3300 | 1800 | 3433 | PASS |  |  |
| L_FINAL | 3300 | 1800 | 3435 | PASS |  |  |
| L_PLNTRM1A | 3300 | 1800 | 3435 | PASS |  |  |
| L_PLNTRM1B | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST1D1 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST1D2 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST1D3 | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST1N2 | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST1N3 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST1N4 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST1RR1 | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST1RR2 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST2MJINT | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST2RAA | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST2RAB | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST2RR3 | 3300 | 1800 | 3433 | PASS |  |  |
| L_ST2RWA | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST2RWB | 3300 | 1800 | 3435 | PASS |  |  |
| L_ST2RWC | 3300 | 1800 | 3435 | PASS |  |  |
