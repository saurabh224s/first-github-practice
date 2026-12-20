# C++ & Python Advanced Project Lab

A structured, practical collection of 2,000 software projects: 1,000 in C++ and 1,000 in Python. Every project is intended to include working source code, tests, architecture notes, a beginner-to-advanced explanation, and a step-by-step run guide.

## Progress

- [x] C++ Project 1 — PulseSearch: local-first C++20 document search engine (source, documentation, expanded regression tests, and local Release build verified)
- [x] C++ Project 2 — TaskForge: local SQLite-backed task manager (source, documentation, Release build, CTest, persistence test, and CLI smoke test verified)
- [ ] C++ Project 3 — next in sequence (not started)
- [ ] C++ Projects 4–1000
- [ ] Python Projects 1–1000

See [C++ Project 1](cpp/project%201/) for the first project. Work is developed on the `development/project-series` branch. PulseSearch was rebuilt locally with GNU C++ 14.2.0; CTest passed 1/1 after the expanded preview and re-indexing checks, and a sample CLI search returned the expected note. A GitHub Actions Ubuntu/macOS/Windows workflow has been added; its hosted runs have not yet been observed.

## Quality policy

A project is only marked complete after its source, documentation, and available automated tests have been checked. Planned projects are not represented as completed work. Projects prefer free/open-source dependencies and local execution.

## Project layout

Each numbered project uses the requested folders:

- `project/` — source code and build files
- `summary of the project/` — purpose, features, scope and limitations
- `working and structure/` — architecture, components and data flow
- `explaination/` — learning material from fundamentals to advanced concepts
- `guide how to run it/` — setup and run instructions
