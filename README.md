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
- [ ] 12–1000 — Not started; continue sequentially

### Python

- [ ] 1–1000 — Starts after C++ Project 1000

## Latest completed project: C++ Project 11 — ByteCount

ByteCount is a local-first C++20 command-line program that counts bytes, LF newline characters, and words delimited by ASCII whitespace. It streams input in O(n) time and O(1) auxiliary space, accepts a file path or `-` for standard input, and uses only the C++ standard library.

Project 11 includes:
- CMake build configuration with strict GNU/Clang warnings.
- Reusable stream-counting API and CLI.
- Regression tests for empty input, ordinary text, ASCII whitespace, final newline, and UTF-8 byte semantics.
- Sample input.
- Summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode. Build succeeded with `-Wall -Wextra -Wpedantic -Werror`. CTest passed 1/1. CLI checks returned 14 bytes, 2 newline characters, and 3 words for the sample file; stdin smoke check returned 4 bytes, 1 newline, and 2 words. These results apply to the locally built implementation. Hosted GitHub Actions status for Project 11 has not been verified.

## Project layout

Each numbered project uses:
- `project/` — source code, build configuration, tests, and sample data
- `summary of the project/` — purpose, features, scope, and limitations
- `working and structure/` — architecture, components, data flow, and complexity
- `explaination/` — learning material from fundamentals to advanced concepts
- `guide how to run it/` — setup and run instructions

## Quality policy

A project is marked complete only after its source, documentation, and available tests are present and checked. Test results are reported only when actually run. Planned projects are not represented as completed work. Prefer free/open-source tools and local execution; do not create empty placeholder directories for future projects.

Work is maintained on the `development/project-series` branch.

## Project links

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
