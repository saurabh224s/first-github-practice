# LogLens explained: beginner to advanced

## 1. What is a log?
A log is a chronological record of events produced by an application. A severity label communicates urgency: DEBUG is detailed diagnostics, INFO is normal activity, WARNING is unusual but recoverable, and ERROR indicates a failed operation.

## 2. How to read one record
Example: `2026-12-20T10:02:00Z ERROR database unavailable`. LogLens treats the first token as a timestamp, the second as severity, and the remaining text as the message.

## 3. C++ concepts used
- `std::filesystem::path` represents a platform-independent path.
- `std::ifstream` streams a file line by line.
- `enum class` makes severity values explicit and type-safe.
- `std::vector` stores matching records.
- `std::transform` and an unsigned-char-safe lambda implement case folding.
- Exceptions communicate file-open failures to the CLI boundary.

## 4. Filtering logic
Severity levels have an ordered rank. A record is included when its rank is at least the requested minimum. If a search phrase is supplied, its lowercase form must occur in the lowercase message. Both predicates must pass.

## 5. Testing
The test creates a temporary log with valid, malformed, and blank lines. It checks counts, filtering, original line numbers, the WARN alias, and missing-file behavior. Checks use an explicit require function rather than `assert`, so they remain active in Release builds.

## 6. Advanced extensions
Possible next improvements include configurable timestamp parsing, regex filters, JSON output, top-N severity summaries, bounded result streaming, multi-file input, and property-based fuzz tests. A production version should also document locale/Unicode behavior and define a strict grammar for timestamps and messages.

## 7. Limitations
The current parser expects a one-token timestamp and a known severity token. It does not parse multiline stack traces, JSON logs, syslog variants, or localized severity names.
