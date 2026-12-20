# CidrCalc architecture and working structure

## Components
- `include/cidrcalc/cidrcalc.hpp`: public `CidrBlock` data type and API.
- `src/cidrcalc.cpp`: strict IPv4/prefix parsing, mask construction, network/broadcast calculation, membership, and formatting.
- `src/main.cpp`: argument validation and human-readable output.
- `tests/test_cidrcalc.cpp`: deterministic tests, independent of the CLI.
- `CMakeLists.txt`: C++20 targets, CTest registration, and strict warnings.

## Data flow
1. The CLI passes the CIDR string to `parse`.
2. The parser validates exactly four decimal octets and one prefix in [0, 32].
3. A 32-bit mask is constructed. /0 is handled separately to avoid shifting by 32.
4. Network = address AND mask; broadcast = network OR inverse mask.
5. Membership compares the candidate masked address with the canonical network.

## Complexity
Parsing and calculations use a fixed four-octet address, so time and auxiliary space are O(1). The CLI performs no network I/O. A 64-bit integer is used for address counts so /0 can represent 2^32 addresses safely.
