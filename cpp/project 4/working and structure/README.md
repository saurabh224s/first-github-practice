# Working and structure

## Components
- `include/tabular/csv.hpp`: public table, parse-result, and transformation interfaces.
- `src/csv.cpp`: character-by-character CSV state machine, serializer, header lookup, and exact-value filtering.
- `src/main.cpp`: argument validation, file I/O, command dispatch, and diagnostics.
- `tests/csv_test.cpp`: deterministic parser, malformed-input, filtering, and serialization checks.

## Data flow
1. The CLI opens input in binary mode to preserve newline bytes.
2. `parse_csv` tracks whether it is inside a quoted field and whether a quote has just closed.
3. Completed records are checked against the header width.
4. `inspect` reports dimensions; `filter` locates a header and selects matching rows.
5. `write_csv` quotes fields containing commas, quotes, or line breaks and doubles embedded quote characters.

## Complexity
Parsing is O(B) time for B input bytes and O(D) memory for D stored data bytes. Filtering is O(R) for R rows. Output is linear in emitted bytes.

## Error handling
Parsing returns a structured error with a one-based record number. The CLI distinguishes usage errors (exit 2) from input, parse, and output errors (exit 1). No partially parsed table is exposed on parse failure.
