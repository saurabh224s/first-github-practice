# ByteCount — C++ Project 11
ByteCount is a small, streaming C++20 command-line utility that reports byte, newline, and whitespace-delimited word counts for one file or standard input.

## Features
- Counts bytes without loading the whole input into memory.
- Counts newline characters (a final unterminated line is not counted as a newline).
- Counts words separated by the six ASCII whitespace characters: space, tab, LF, CR, form feed, and vertical tab.
- Reads files in binary mode so byte counts are stable across platforms.
- Accepts `-` to read standard input.
- Uses 64-bit counters and reports open/read errors.

## Scope and limitations
Words are byte sequences separated by ASCII whitespace; this is not locale-aware tokenization. UTF-8 multibyte characters count as multiple bytes but remain within one word unless separated by ASCII whitespace. Line count means newline-byte count, not logical records. No external runtime dependencies.
