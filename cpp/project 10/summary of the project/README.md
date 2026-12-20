# DiffCraft — C++ Project 10
A local C++20 command-line tool that compares two text files line by line. Unchanged lines use a leading space, removed lines use `-`, and added lines use `+`.

Features: LCS-based insert/delete/replace detection; LF and CRLF input; reusable C++ API; deterministic tests; configurable 4,000,000-cell allocation guard; no third-party runtime dependencies.

Limitations: whole-file line comparison only; no intra-line edits, rename detection, or patch application. Time and memory are O(N*M) in line counts. Lines are compared as byte strings.
