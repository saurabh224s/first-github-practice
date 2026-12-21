# Architecture and working structure

- `app/main.cpp`: argument parsing and file/stdin I/O.
- `include/validator.hpp`: public result and diagnostic types.
- `src/validator.cpp`: left-to-right scanner and delimiter stack.
- `tests/test_validator.cpp`: deterministic regression tests.

The scanner tracks quote state, escape state, and a stack of opening delimiters with their byte offsets. Outside strings, opening symbols are pushed and closing symbols must match the stack top. Inside strings, delimiter characters are data. A // marker outside strings ends scanning. Time complexity is O(n); auxiliary memory is O(d), where d is maximum nesting depth.
