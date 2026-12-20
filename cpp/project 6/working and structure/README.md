# Working and Structure

## Architecture
`main.cpp` handles command-line arguments, file I/O and exit codes. `json.hpp` exposes `validate(string_view)` and `Result`. `json.cpp` contains a private recursive-descent parser. `json_test.cpp` exercises accepted and rejected grammar cases.

## Parsing flow
1. The CLI opens the requested file in binary mode and reads its bytes.
2. `Parser::run` parses exactly one JSON value.
3. `value` dispatches to string, number, literal, object or array parsing.
4. Object and array routines recursively parse members and enforce separators.
5. After the root value, permitted JSON whitespace is consumed; remaining bytes make the document invalid.
6. The result carries validity, byte offset and diagnostic text to the CLI.

## Complexity
Parsing is O(n) time for n input bytes, with O(d) call-stack space where d is nesting depth, capped at 256. The CLI stores the full input, so total memory is O(n).

## Safety decisions
The parser rejects unescaped bytes below 0x20 inside strings, validates escape letters and exactly four hexadecimal digits after `\\u`, and caps nesting. It does not attempt schema checks or silently accept trailing tokens.
