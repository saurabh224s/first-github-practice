# C++ & Python Advanced Project Lab

A structured roadmap of 2,000 practical software projects: 1,000 in C++ followed by 1,000 in Python. Each project is developed sequentially and includes working source, tests, a summary, architecture notes, beginner-to-advanced explanation, and a step-by-step run guide.

## Progress

### C++

- [x] 1 — PulseSearch
- [x] 2 — TaskForge
- [x] 3 — LogLens
- [x] 4 — TabularForge
- [x] 5 — CacheCraft
- [x] 6 — JsonScope
- [x] 7 — HexaView
- [x] 8 — IniCraft
- [x] 9 — HashTrail
- [x] 10 — DiffCraft
- [x] 11 — ByteCount
- [x] 12 — WordWeaver
- [x] 13 — LineScout
- [x] 14 — DirAtlas
- [ ] 15 — TextFlow (active; source and documentation committed, verification pending)\n- [ ] 16–1000 — Not started; continue sequentially

### Python

- [ ] 1–1000 — Starts after C++ Project 1000

## Active project: C++ Project 15 — TextFlow\n\nTextFlow is a C++20 text reflow utility for wrapping file or standard-input text to a configurable byte width. It normalizes whitespace, preserves blank-line paragraph breaks, and splits overlong tokens. The initial source and tests contained incorrectly escaped newline literals; these were corrected in follow-up commits, and tests were expanded for leading/trailing blank lines and width boundaries. Summary, architecture, beginner-to-advanced explanation, and run guide have been added. A GitHub Actions workflow was added, but its first run is queued. Project 15 remains active until the build, CTest, and CLI checks have completed successfully. Local compilation has not been performed in this run because the execution environment could not resolve github.com to clone the branch.\n\n## Completed project: C++ Project 14 — DirAtlas

DirAtlas is a local-first C++20 directory inventory utility. It reports regular-file and directory counts, aggregate file bytes, and extension frequencies for an immediate directory or recursive traversal. It uses `std::filesystem` and has no third-party runtime dependencies. Local verification on GNU C++ 14.2.0: Release configure/build succeeded with `-Wall -Wextra -Wpedantic -Werror`; CTest passed 1/1; sample CLI inventory and recursive CLI smoke checks ran successfully. Hosted GitHub Actions has not yet been verified.

Project 14 includes source, a reusable API, CLI, CMake, automated tests for shallow and recursive traversal, extensionless files, byte totals, and invalid roots, plus summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

## Previous completed project: C++ Project 13 — LineScout

LineScout is a local-first C++20 line-oriented literal text search utility. It searches a named file or standard input, prints matching lines with 1-based line numbers, supports optional ASCII case-insensitive matching, and exposes a reusable stream-based API. It reads one line at a time and uses only the C++ standard library.

Project 13 includes CMake configuration with strict GNU/Clang warnings, library and CLI source, sample input, automated tests for exact matching, line numbering, case-insensitive matching, empty input, empty queries, unterminated final lines, long-query/no-match behavior, and result-counter reset. The project also includes its summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

The GitHub Actions workflow `.github/workflows/linescout.yml` completed successfully on 2026-12-20. Run #4 (commit `a3c480cb4d00fd6bca05dbd31a5c4eccbd572bc4`) reported conclusion `success`; its workflow configures a Release CMake build, compiles with strict warnings, runs CTest, and checks matching and no-match CLI exit codes. The earlier failed runs were caused by a sample query that did not match; the query was corrected to `warning`, and the subsequent run passed.

## Previous completed project: C++ Project 12 — WordWeaver

WordWeaver is a local-first C++20 word-frequency counter. It streams a file or standard input, normalizes ASCII alphanumeric tokens to lowercase, retains apostrophes inside tokens, and prints alphabetically ordered tab-separated counts. It uses only the C++ standard library.

Project 12 includes:
- CMake build configuration with strict GNU/Clang warnings.
- Reusable stream-counting API and command-line interface.
- Tests for case folding, repeated words, apostrophes, empty input, punctuation/whitespace separators, and a final token without a trailing delimiter.
- Sample input.
- Summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode using CMake. Compilation succeeded with -Wall -Wextra -Wpedantic -Werror; CTest passed 1/1. The sample file produced alphabetically ordered counts (including tools = 3 and practical = 2). A standard-input smoke test for Hello hello world produced hello 2 and world 1. The corrected CLI and test files were fetched back from the target branch and checked for proper newline/tab escaping. Hosted GitHub Actions status for Project 12 has not been verified.

## Project layout

Each numbered project uses:
- project/ — source code, build configuration, tests, and sample data
- summary of the project/ — purpose, features, scope, and limitations
- working and structure/ — architecture, components, data flow, and complexity
- explaination/ — learning material from fundamentals to advanced concepts
- guide how to run it/ — setup and run instructions

## Quality policy

A project is marked complete only after its source, documentation, and available tests are present and checked. Test results are reported only when actually run. Planned projects are not represented as completed work. Prefer free/open-source tools and local execution; do not create empty placeholder directories for future projects.

Work is maintained on the development/project-series branch.

## Project links

- [C++ Project 14 — DirAtlas](cpp/project%2014/)
- [C++ Project 13 — LineScout](cpp/project%2013/)
- [C++ Project 12 — WordWeaver](cpp/project%2012/)
- [C++ Project 11 — ByteCount](cpp/project%2011/)
- [C++ Project 10 — DiffCraft](cpp/project%2010/)
- [C++ Project 9 — HashTrail](cpp/project%209/)
- [C++ Project 8 — IniCraft](cpp/project%208/)
- [C++ Project 7 — HexaView](cpp/project%207/)
- [C++ Project 6 — JsonScope](cpp/project%206/)
- [C++ Project 5 — CacheCraft](cpp/project%205/)
- [C++ Project 4 — TabularForge](cpp/project%204/)
- [C++ Project 3 — LogLens](cpp/project%203/)
- [C++ Project 2 — TaskForge](cpp/project%202/)
- [C++ Project 1 — PulseSearch](cpp/project%201/)
