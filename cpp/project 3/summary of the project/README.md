# LogLens — C++ Project 3

LogLens is a dependency-free C++20 command-line log analyzer. It reads timestamp/severity/message records, filters by minimum severity and case-insensitive message text, and reports malformed records without crashing.

## Features
- DEBUG, INFO, WARNING (and WARN alias), and ERROR levels.
- Minimum-severity and substring filters; both may be combined.
- Original source line numbers in results.
- Counts valid and malformed non-empty lines.
- Clear error handling for missing/unreadable files.
- CMake build and CTest automated test target.

## Input format
Each non-empty line is `timestamp LEVEL message`, separated by spaces. Timestamps are treated as opaque text; ISO-8601 UTC timestamps are recommended. This first version is a simple line-oriented analyzer, not a full parser for every vendor log format.

## Privacy and scope
All processing is local. The program does not upload or transmit logs. It does not modify the input file. Large-file streaming avoids loading the complete log into memory, although matching output is retained in memory.
