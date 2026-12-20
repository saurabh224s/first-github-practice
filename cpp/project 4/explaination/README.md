# TabularForge explained: beginner to advanced

## 1. What is CSV?
CSV stores rows of values separated by commas. The first row in this project names the columns. A simple line such as `Ada,London` has two fields.

## 2. Why quotes matter
A value can contain a comma or line break. CSV represents such a value in double quotes, for example `"London, UK"`. A literal quote inside a quoted field is doubled: `"She said ""hello"""`.

## 3. The parser state machine
The parser uses two important states: `quoted` means commas and line breaks are data; `after_quote` means a closing quote has been read and only a delimiter or record ending is valid. This avoids corrupting valid fields through naive comma splitting.

## 4. C++ concepts
- `std::istream` lets the parser work with files and in-memory test streams.
- `std::vector` stores variable-length records.
- `std::optional` represents a missing column or parse failure without sentinel values.
- `std::string_view` avoids copying filter values and column names.
- `[[nodiscard]]` warns callers not to ignore important results.

## 5. Testing strategy
Tests use `std::istringstream` fixtures so they are fast and deterministic. They cover CRLF, quoted commas, escaped quotes, multiline fields, malformed widths, unterminated quotes, filtering, and serialization. Explicit runtime checks remain enabled in Release builds.

## 6. Advanced extensions
Potential next steps include streaming row callbacks for very large files, configurable delimiters, case-insensitive or numeric predicates, column projection, schema validation, and property-based fuzz testing.
