# Working and structure

## Architecture

- `include/loglens/log_analyzer.hpp`: public severity, entry, filter, report, and analyzer declarations.
- `src/log_analyzer.cpp`: line streaming, parsing, severity ranking, case folding, and filtering.
- `src/main.cpp`: command-line argument validation, presentation, and process exit codes.
- `tests/log_analyzer_test.cpp`: executable regression checks using a temporary fixture.
- `CMakeLists.txt`: portable C++20 build and CTest registration.

## Data flow

1. CLI parses the file path and optional filters.
2. Analyzer opens the file with an input stream.
3. Each line is read once; blank lines are ignored.
4. A valid record is split into timestamp, severity, and message.
5. Severity and optional case-insensitive text predicates are evaluated.
6. Matching entries and aggregate counts are returned to the CLI.
7. CLI prints matches and a concise summary.

## Complexity

For N input characters and M matching entries, scanning is O(N) time. The analyzer streams input, while result storage is O(M). Substring matching is performed on each valid message when requested.

## Error policy

Unreadable files throw a descriptive exception. The CLI maps that to exit code 1. Invalid CLI arguments return 2. Malformed records are counted and skipped; they do not abort the scan.
