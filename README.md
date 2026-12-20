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
- [ ] 14–1000 — Not started; continue sequentially

### Python

- [ ] 1–1000 — Starts after C++ Project 1000

## Latest completed project: C++ Project 13 — LineScout

LineScout is a local-first C++20 line-oriented literal text search utility. It searches a named file or standard input, prints matching lines with 1-based line numbers, supports optional ASCII case-insensitive matching, and uses a stream-based reusable API. The implementation reads one line at a time and uses only the C++ standard library.

Project 13 includes CMake configuration with strict GNU/Clang warnings, library and CLI source, automated tests for exact matching, line numbering, case-insensitive matching, empty input, and empty queries, sample input, summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Built locally with GNU C++ 14.2.0 and CMake 3.31.6 in Release mode using -Wall -Wextra -Wpedantic -Werror. CTest passed 1/1. CLI smoke checks confirmed the expected matching line and exit code 0, no-match exit code 1, and missing-file error exit code 2. Hosted GitHub Actions status for Project 13 has not been verified.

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

## Active project: C++ Project 13 — LineScout

LineScout is a C++20 streaming literal text search utility. Its first increment adds a reusable stream-based search API, a file/stdin CLI, 1-based matching line numbers, optional ASCII case-insensitive matching, CMake configuration, initial automated tests, sample input, and all four requested documentation areas. It is intentionally not marked complete.

### Verification status

The files have been committed to the target branch, but this run did not execute a local compiler, CTest, or CLI smoke tests. No test result is claimed. Before marking Project 13 complete, configure and build with CMake, run CTest, exercise file and stdin modes, check match/no-match/error exit codes, inspect edge cases, and correct any failures. Hosted CI is also unverified.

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
