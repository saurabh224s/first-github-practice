# Working and structure

## Components
- `project/include/hexaview/hexaview.hpp`: public API and `FileInfo` value type.
- `project/src/hexaview.cpp`: filesystem validation, bounded binary reads, hex/ASCII formatting, byte-pattern parsing and search.
- `project/src/main.cpp`: argument validation, command dispatch, output and exit codes.
- `project/tests/hexaview_test.cpp`: deterministic tests for parser, search, rendering and filesystem behavior.
- `project/sample/example.bin`: small readable fixture containing a recognizable ASCII signature.

## Data flow
1. The CLI validates command shape and inspects a regular file.
2. `info` prints metadata without loading contents.
3. `dump` and `find` read in binary mode, subject to a 64 MiB cap.
4. `dump` selects a range and renders offset, hex bytes and printable ASCII.
5. `find` parses a hex pattern and uses `std::search` to find its first match.

## Complexity
For `n` bytes, loading and formatting are O(n). The straightforward pattern search is O(n*m) worst-case for pattern length `m`. Memory is O(n), bounded by the configured 64 MiB read limit.

## Errors
Library functions throw standard exceptions for missing/non-regular files, read failures, over-limit files, invalid widths and malformed patterns. The CLI prints one diagnostic and exits 2. A valid search with no match exits 1; a match exits 0.
