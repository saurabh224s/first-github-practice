# CsvPeek: beginner-to-advanced explanation

## Beginner
CSV means comma-separated values. A comma normally separates fields, but a comma inside double quotes belongs to the field: `"New York, NY"`. A row ends at a newline outside quotes.

## Intermediate
The parser is a finite-state machine. In a quoted field, ordinary characters are data. A quote either closes the field or, when followed by another quote, represents an escaped quote. Outside quotes, commas finish fields and newlines finish records.

## Advanced
The implementation consumes an input stream one character at a time, so it does not need a second copy of the input text. It records the current line for diagnostics and distinguishes malformed quote endings from normal field delimiters. The returned `Result` owns all parsed strings, avoiding dangling views.

## Scope and limitations
This is intentionally a compact educational CSV dialect. It supports common RFC-4180-style quoting but does not attempt Unicode normalization, configurable separators, comments, or recovery after malformed records.
