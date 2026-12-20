# WordWeaver — Project Summary

WordWeaver is a local C++20 command-line word-frequency counter. It reads a text file or standard input, normalizes ASCII letters to lowercase, treats ASCII alphanumeric sequences as words, and permits apostrophes inside words (for example, `can't`). Output is alphabetically ordered because counts use `std::map`.

## Features
- Streaming input: one character at a time; no whole-file buffering.
- Case-insensitive ASCII counting.
- Punctuation and whitespace delimit tokens.
- `-` selects standard input for shell pipelines.
- Deterministic tab-separated output.

## Scope and limitations
The tokenizer is intentionally ASCII-oriented. Bytes outside ASCII alphanumeric ranges act as separators; this is not Unicode word segmentation. Apostrophes are retained only inside a token. Memory use is proportional to the number and total length of distinct words, not file size.
