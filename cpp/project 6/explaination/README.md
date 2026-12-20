# JsonScope Explanation: Beginner to Advanced

## Beginner: what JSON is
JSON represents data using objects (`{}`), arrays (`[]`), strings, numbers, `true`, `false`, and `null`. A valid document contains one root value, optionally surrounded by whitespace.

## Intermediate: recursive descent
A recursive-descent parser mirrors the grammar with functions. `value()` chooses a production based on the next character. `object()` expects string keys, colons, values and comma-separated members. `array()` expects comma-separated values. Recursion naturally handles nested structures.

## Strings and numbers
Strings must begin and end with quotes. Backslashes introduce only standard JSON escapes; `\\u` must be followed by four hexadecimal digits. Raw control bytes are forbidden. Numbers allow an optional minus, integer part, optional fraction and optional exponent. A zero integer part cannot be followed by another digit.

## Advanced: correctness and resource bounds
A parser must reject trailing data, malformed delimiters and incomplete tokens. JsonScope caps nesting at 256 to avoid unbounded recursive descent. Parsing is linear in input size; the depth cap bounds stack usage. The result reports a byte offset rather than a character column.

## Extension exercises
Add line/column diagnostics, UTF-8 validation, schema checks, a streaming input interface, or a formatter. Keep syntax validation separate from schema semantics.
