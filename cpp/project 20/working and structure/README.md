# GlobScout — architecture and working structure

## Repository layout
```text
project/
├── CMakeLists.txt
├── include/globscout/glob.hpp
├── src/
│   ├── glob.cpp
│   └── main.cpp
├── tests/test_glob.cpp
└── sample/patterns.txt
```

## Components
1. **Public API** — `glob.hpp` exposes `globscout::matches(pattern, candidate)` using `std::string_view`.
2. **Pattern compiler** — `glob.cpp` converts pattern bytes into typed tokens: literal byte, one-byte wildcard, or many-byte wildcard. Backslash consumes the following byte as a literal. Adjacent many-byte tokens are collapsed.
3. **Matcher** — rolling-row dynamic programming determines whether each token prefix matches each candidate prefix.
4. **CLI** — `main.cpp` validates arguments, calls the library for each candidate, prints a stable result line, and converts malformed patterns into a diagnostic and exit status 2.
5. **Tests** — a dependency-free executable checks empty inputs, wildcard cardinality, repeated stars, escaped wildcard literals, control-byte literals, and invalid trailing escapes.

## Dynamic-programming model
Let `dp[i][j]` mean that the first `i` pattern tokens match the first `j` candidate bytes.
- Literal `c`: `dp[i][j] = dp[i-1][j-1] && candidate[j-1] == c`.
- `?`: `dp[i][j] = dp[i-1][j-1]` for `j > 0`.
- `*`: `dp[i][j] = dp[i-1][j] || dp[i][j-1]`. The first term lets star match zero bytes; the second consumes one more candidate byte.

Only the previous and current rows are needed, reducing storage from O(P×N) to O(N). Matching takes O(P×N) time and O(N) auxiliary memory after tokenization, where P is token count and N is candidate length. Token storage adds O(P).

## Build graph
CMake builds the `globscout` library from `src/glob.cpp`; the CLI and test executable both link to it. CTest registers the test executable. Compiler warnings `-Wall -Wextra -Wpedantic -Werror` are applied to each target.

## Boundaries
Pattern parsing happens before matching. An unpaired trailing backslash throws `std::invalid_argument`; the CLI catches it and exits with status 2. Matching is byte-oriented and does not inspect the filesystem. Slash has no special meaning.
