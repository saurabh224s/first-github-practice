# Working and Structure

## Components
1. `src/main.cpp` validates arguments, opens a file when requested, selects standard input otherwise, and maps results to process exit codes.
2. `include/linescout/search.hpp` exposes `SearchOptions` and `SearchResult`.
3. `src/search.cpp` reads line-by-line, performs literal substring matching, and emits numbered matches.
4. `tests/search_tests.cpp` exercises the reusable search API.

## Data flow
CLI arguments → input stream selection → `linescout::search` → line counter → substring matcher → numbered output → exit status.

## Complexity
For n total input bytes and q query bytes, the straightforward matcher is O(nq) in the worst case. Auxiliary storage is O(L), where L is the longest line, plus O(q) query storage. It does not buffer the complete file.

## Design decisions
The library accepts streams rather than file paths, which keeps file handling in the CLI and makes tests deterministic with string streams. The initial case-insensitive mode deliberately uses ASCII character folding.
