# CsvPeek — C++ Project 18

CsvPeek is a small C++20 CSV reader that parses a CSV stream into rows and fields. It supports quoted fields, commas inside quotes, doubled quotes, empty fields, CRLF line endings, and final records without a newline. It reports malformed quoting with a line number.

The CLI reads a file or standard input and prints each row's field count followed by tab-separated field values. This is a learning parser, not a complete implementation of every CSV dialect; it does not support configurable delimiters or encoding conversion.
