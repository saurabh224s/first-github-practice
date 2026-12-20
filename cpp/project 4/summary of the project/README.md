# TabularForge — C++ Project 4

TabularForge is a dependency-free C++20 command-line utility for inspecting and filtering small-to-medium CSV datasets locally.

## Features
- Inspect a CSV file's header and record count.
- Filter rows by an exact value in a named column.
- Write filtered results to standard output or a new CSV file.
- Parse quoted commas, doubled quotes, CRLF input, and newlines inside quoted fields.
- Reject malformed records with a record number and useful diagnostic.
- Escape output fields according to common RFC 4180 CSV conventions.

## Privacy and limitations
Files are read locally; no network access or telemetry is used. The current implementation loads the parsed table into memory, uses exact case-sensitive matching, and expects a header row. It is not intended as a database replacement or for datasets larger than available memory.
