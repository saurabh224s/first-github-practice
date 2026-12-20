# Working and structure

## Components
- `include/inicraft/ini.hpp`: public `Document`, `Diagnostic`, and `parse` API.
- `src/ini.cpp`: line scanner, whitespace normalization, section/key validation, duplicate detection, and lookup.
- `src/main.cpp`: argument validation, file loading, diagnostics, validation summary, and key lookup.
- `tests/ini_test.cpp`: deterministic parser/API regression checks.
- `examples/app.ini`: sample input.

## Data flow
1. CLI validates argument count and opens the requested file.
2. File contents are passed to `parse`.
3. The parser scans one line at a time, tracks the current section, and stores key/value pairs in ordered maps.
4. Invalid lines create diagnostics containing 1-based line numbers.
5. CLI prints diagnostics and returns nonzero on invalid input, or prints a summary / requested value.

## Complexity
For N input bytes and L lines, scanning is O(N) excluding ordered-map insertion. Each insertion/lookup is O(log K) for K keys in a section. Storage is O(N) in the worst case because the parsed document retains all values.

## Error model
Parsing is non-throwing for ordinary syntax errors: callers inspect `Document::diagnostics`. File I/O and command-line errors use exit code 2; invalid INI or missing requested key returns 1; success returns 0.
