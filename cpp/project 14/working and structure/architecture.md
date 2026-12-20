# DirAtlas — Working and Structure
## Components
- `include/diratlas/diratlas.hpp`: public `Report` structure and `inspect` API.
- `src/diratlas.cpp`: directory traversal, file-size aggregation, extension grouping.
- `src/main.cpp`: argument validation, API invocation, output and exit codes.
- `tests/test_diratlas.cpp`: temporary-fixture tests for shallow and recursive behavior and invalid roots.
- `CMakeLists.txt`: C++20 build, strict warnings and CTest registration.
## Data flow
1. The CLI validates the directory argument and optional `--recursive` flag.
2. `inspect` verifies that the root is a directory.
3. A standard-library directory iterator visits immediate children or descendants.
4. Regular files contribute their size and extension bucket; directories contribute to the directory count.
5. The report is returned and printed in deterministic extension-key order (`std::map`).
## Complexity
For N visited entries, traversal is O(N) expected time. The report uses O(E) additional memory for E distinct extension strings; traversal itself is iterator-based. File content is never read.
## Error policy
A nonexistent or non-directory root throws `std::filesystem::filesystem_error`. Permission-denied entries are skipped by the iterator option. Metadata errors for individual entries are skipped rather than aborting the whole inventory. The CLI maps argument errors to exit 2 and filesystem/runtime errors to exit 1.
