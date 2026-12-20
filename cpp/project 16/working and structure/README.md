# Architecture and working structure

- `include/radixkit/radixkit.hpp`: public `format(int64_t, unsigned)` API.
- `src/radixkit.cpp`: magnitude extraction, repeated division, digit mapping, and sign handling.
- `src/main.cpp`: strict decimal/base parsing and CLI errors.
- `tests/test_radixkit.cpp`: boundary and conversion tests.
- `CMakeLists.txt`: library, CLI, and CTest targets.

## Algorithm
1. Validate base 2–36.
2. Convert the signed value to an unsigned magnitude. For negative values use `-(value + 1) + 1` in unsigned form so INT64_MIN is safe.
3. Repeatedly divide by the base; each remainder selects one digit.
4. Store digits backward in a fixed 65-character buffer.
5. Prefix a minus sign when required and return the used suffix.

Time complexity is O(log_base(|value|)) and auxiliary storage is O(1), bounded by the fixed buffer.
