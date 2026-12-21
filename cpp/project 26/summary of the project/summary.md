# C++ Project 26 — PathWeave

PathWeave is a dependency-free C++20 library and command-line tool that normalizes portable relative paths without touching the filesystem.

## Features
- Treats both slash and backslash as separators.
- Collapses repeated separators and removes `.` components.
- Resolves `name/..` pairs lexically.
- Rejects absolute paths, drive-prefixed paths, embedded NUL bytes, and attempts to move above the logical root.
- Returns `.` when normalization produces the current directory.
- Exposes a reusable result-based API and a small CLI.

## Scope and safety
PathWeave is a lexical normalizer, not a filesystem sandbox. It does not resolve symlinks, check whether a path exists, or protect against filesystem races. Applications must still enforce security at the filesystem boundary.

## Complexity
For an input of B bytes and K path components, scanning is O(B); joining the surviving components is O(B). Auxiliary storage is O(B) in the worst case.
