# Architecture and working structure
1. CLI reads each input file as lines and normalizes CRLF by removing the trailing carriage return.
2. The library builds a dynamic-programming longest-common-subsequence (LCS) table.
3. Backtracking emits unchanged (` `), removed (`-`), and added (`+`) lines in order.
4. The CLI prints file labels and the edit stream.

The matrix cell count is checked before allocation (default maximum 4,000,000). Complexity is O(N*M) time and memory. A future optimization could use Myers' algorithm for files with small edit distance.

Files: `include/diffcraft.hpp` public API; `src/diffcraft.cpp` algorithm; `src/main.cpp` CLI; `tests/test_diffcraft.cpp` tests; `CMakeLists.txt` build.
