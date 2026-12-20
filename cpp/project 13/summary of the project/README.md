# LineScout — Project Summary

LineScout searches plain-text input for a literal substring and prints each matching line with its 1-based line number.

## Goals
- Practice stream processing, string views, library design, and command-line validation.
- Keep memory usage proportional to the longest input line rather than total file size.
- Work offline with the C++20 standard library.

## Features in the current increment
- File and standard-input modes.
- Exact substring matching.
- Optional ASCII case-insensitive matching.
- Match and line counters in the reusable API.
- Distinct exit codes for match, no-match, and error outcomes.

## Scope and limitations
Matching is literal rather than regular-expression based. Case folding is ASCII-only. The program reads one complete line at a time, so an unusually large single line still requires memory proportional to that line. Binary files are not a target.
