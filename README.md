# C++ & Python Advanced Project Lab

A structured, practical collection of 2,000 software projects: 1,000 in C++ and 1,000 in Python. Every project is intended to include working source code, tests, architecture notes, a beginner-to-advanced explanation, and a step-by-step run guide.

## Progress

- [x] C++ Project 1 — PulseSearch: local-first C++20 document search engine (source, documentation, expanded regression tests, and local Release build verified)
- [x] C++ Project 2 — TaskForge: local SQLite-backed task manager (source, documentation, Release build, CTest, persistence test, and CLI smoke test verified)
- [x] C++ Project 3 — LogLens: local C++20 log analyzer with severity and text filters (source, documentation, Release build with warnings-as-errors, CTest, and CLI smoke test verified)
- [x] C++ Project 4 — TabularForge: local C++20 CSV inspection and exact-value filtering utility (source, docs, malformed-input tests, Release build, CTest, and CLI smoke checks verified)
- [x] C++ Project 5 — CacheCraft: local C++20 in-memory key/value cache with LRU eviction, TTL expiry, mutex-protected operations, CLI, deterministic fake-clock tests, and complete documentation (Release build, CTest, and CLI smoke test verified)
- [x] C++ Project 6 — JsonScope: dependency-free C++20 JSON syntax validator (source, documentation, Release build with warnings-as-errors, CTest, and valid/invalid CLI smoke checks verified)
- [x] C++ Project 7 — HexaView: local-first C++20 binary inspector with metadata, hex/ASCII dump, byte-signature search, bounded reads, tests, and complete documentation (GNU C++ 14.2.0 Release build, CTest, and CLI match/no-match/error smoke checks verified)
- [x] C++ Project 8 — IniCraft: dependency-free C++20 INI parser and validator with line-numbered diagnostics, duplicate-key detection, CLI lookup, CMake tests, sample config, and all requested documentation (GNU C++ 14.2.0 Release build with warnings-as-errors, CTest, and CLI validation/lookup verified locally)
- [x] C++ Project 9 — HashTrail: dependency-free C++20 SHA-256 file hashing and checksum verification CLI, reusable API, known-answer and file tests, complete documentation (GNU C++ Release build with warnings-as-errors, CTest, hash and verify CLI checks run locally)
- [x] C++ Project 10 — DiffCraft: local C++20 line-oriented text diff tool using longest common subsequence, reusable API, cell-limit guard, CMake tests, sample files, and complete documentation (GNU C++ 14.2.0 Release build with warnings-as-errors, CTest, and CLI sample verified locally)\n- [ ] C++ Projects 11–1000 — next in sequence
- [ ] Python Projects 1–1000

DiffCraft (Project 10) was built locally with GNU C++ 14.2.0 in Release mode and strict warnings-as-errors. CTest passed 1/1; tests cover empty and identical inputs, insertion, deletion, replacement, all-added/all-removed cases, and the LCS cell limit. The CLI sample showed the expected unchanged, removed, and added lines. Hosted CI has not been verified for this project.\n\nSee [C++ Project 10](cpp/project%2010/), [C++ Project 9](cpp/project%209/), [C++ Project 8](cpp/project%208/), [C++ Project 7](cpp/project%207/), [C++ Project 6](cpp/project%206/), [C++ Project 1](cpp/project%201/), [C++ Project 2](cpp/project%202/), [C++ Project 3](cpp/project%203/), [C++ Project 4](cpp/project%204/), and [C++ Project 5](cpp/project%205/). Work is developed on the `development/project-series` branch. PulseSearch was rebuilt locally with GNU C++ 14.2.0; CTest passed 1/1 after the expanded preview and re-indexing checks, and a sample CLI search returned the expected note. A GitHub Actions Ubuntu/macOS/Windows workflow has been added; its hosted runs have not yet been observed.

## Quality policy

A project is only marked complete after its source, documentation, and available automated tests have been checked. Planned projects are not represented as completed work. Projects prefer free/open-source dependencies and local execution.

## Project layout

Each numbered project uses the requested folders:

- `project/` — source code and build files
- `summary of the project/` — purpose, features, scope and limitations
- `working and structure/` — architecture, components and data flow
- `explaination/` — learning material from fundamentals to advanced concepts
- `guide how to run it/` — setup and run instructions

LogLens was built locally in Release mode with GNU C++ 14.2.0 and warnings treated as errors. CTest passed 1/1; a combined minimum-severity and case-insensitive substring CLI smoke test returned the expected database error record. The test checks use explicit runtime requirements so they remain active in Release builds.

TabularForge was built locally in Release mode with GNU C++ 14.2.0 and warnings treated as errors. CTest passed 1/1 after coverage was expanded for CRLF input, quoted commas, escaped quotes, embedded newlines, malformed field counts, unterminated quotes, invalid post-quote text, quotes in unquoted fields, empty input, filtering, and serialization. CLI smoke checks reported the sample CSV's three columns and three rows, and selected the two Pune records. Hosted CI for this project has not yet been run or verified.

CacheCraft was built locally in Release mode with GNU C++ 14.2.0 and warnings treated as errors. CTest passed 1/1, covering LRU eviction, updates, deletion, TTL expiration at its exact deadline using an injected clock, and invalid inputs. A CLI smoke test stored and retrieved a multi-word value and exercised capacity behavior. Hosted CI was not verified in this run.


JsonScope was built locally in Release mode with GNU C++ 14.2.0 and strict warnings-as-errors applied to the library, CLI, and tests. CTest passed 1/1 with cases for nested values, whitespace, escaped strings and Unicode escape syntax, malformed separators, invalid number forms, trailing content, raw control characters, truncated input, and excessive nesting. CLI smoke checks accepted the sample document and rejected malformed JSON with exit code 1. Hosted CI has not been verified.


HexaView (Project 7) was built locally with GNU C++ 14.2.0 in Release mode and strict warnings-as-errors. CTest passed 1/1. CLI checks verified file metadata, a hex/ASCII dump, a matching byte pattern (offset 20), a valid no-match exit code (1), and an out-of-range offset error (exit code 2). Content-reading commands are capped at 64 MiB. The new Ubuntu/macOS/Windows GitHub Actions workflow is committed; hosted results have not yet been observed.


IniCraft (Project 8) was built locally with GNU C++ 14.2.0 in Release mode and warnings treated as errors. CTest passed 1/1. Tests cover default and named sections, CRLF/LF input, missing keys, duplicate keys with source line, malformed headers, invalid assignments, empty values, whitespace trimming, and values containing additional equals signs. CLI smoke checks validated the sample (3 sections, 5 keys) and retrieved `server.port` as `8080`. Hosted GitHub Actions results for this project have not been verified.
