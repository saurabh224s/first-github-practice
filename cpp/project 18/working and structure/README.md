# Architecture and working structure

- `project/include/csvpeek/csvpeek.hpp`: public row/result types and stream API.
- `project/src/csvpeek.cpp`: state-machine parser.
- `project/src/main.cpp`: file/stdin selection, diagnostics, and tabular display.
- `project/tests/test_csvpeek.cpp`: dependency-free test executable.
- `project/sample/people.csv`: sample data.
- `project/CMakeLists.txt`: C++20 build and CTest registration.

The parser tracks whether it is inside a quoted field and whether a quote has just closed. Commas delimit fields only outside quotes. Two consecutive quotes inside a quoted field decode to one literal quote. Time complexity is O(n) in input bytes; memory is O(n) because this first API returns all rows. A future streaming callback API could reduce memory for large datasets.
