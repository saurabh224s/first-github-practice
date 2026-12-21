# RangeForge — Working and Structure
- `project/include/rangeforge/rangeforge.hpp`: public Range type and parse/normalize/format API.
- `project/src/rangeforge.cpp`: strict decimal parsing, trimming, sorting, and interval merging.
- `project/src/main.cpp`: argument/stdin adapter and diagnostics.
- `project/tests/test_rangeforge.cpp`: dependency-free regression test executable.
- `project/sample/ranges.txt`: sample input.
- `project/CMakeLists.txt`: C++20 library, CLI, and CTest wiring.

Data flow: input text → comma-separated items → validated inclusive ranges → sort by start/end → merge overlaps and adjacency → canonical output. Sorting dominates at O(n log n); the merge pass is O(n). Storage is O(n). Adjacency checks guard UINT64_MAX to avoid overflow.
