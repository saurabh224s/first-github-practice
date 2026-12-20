# Architecture and Working Structure

## Components
- `include/globscout/glob.hpp`: public, minimal matching API.
- `src/glob.cpp`: validates/normalizes pattern escapes and evaluates the match.
- `src/main.cpp`: parses CLI arguments and prints one result per candidate.
- `tests/test_glob.cpp`: dependency-free test executable.
- `CMakeLists.txt`: builds the library, CLI, and test target.

## Matching algorithm
The implementation uses dynamic programming. Let dp[i][j] mean the first i pattern tokens match the first j candidate bytes. A literal or `?` consumes one candidate byte; `*` either consumes no byte or extends a previous star match. Only the previous and current rows are retained.

Time complexity is O(P × N), where P is the normalized pattern-token count and N is candidate byte length. Auxiliary memory is O(N). Escaped wildcard literals are represented as a marker plus the literal byte.

## Data flow
CLI arguments → library API → pattern validation/tokenization → rolling-row DP → boolean result → CLI output.
