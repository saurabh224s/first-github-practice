# Architecture and working structure

- include/durationkit/duration.hpp: public parsing and formatting API.
- src/duration.cpp: token scanning, unit selection, order validation, overflow-safe accumulation, and canonical formatting.
- app/main.cpp: argument validation and user-facing diagnostics.
- tests/test_duration.cpp: 11 always-active regression checks.
- sample/input.txt: representative compound duration.

Data flow: text → integer component → unit suffix → rank/order validation → checked millisecond accumulation → chrono duration. Parsing is O(n) in input length and uses O(1) auxiliary storage apart from diagnostics. Formatting is O(1) over the fixed five supported units.
