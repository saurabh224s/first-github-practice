# Project summary — DelimCheck

DelimCheck checks balanced parentheses, square brackets, and braces in a text stream. It supports quoted strings, backslash escapes within strings, and // comments. A reusable library returns structured diagnostics; a small CLI reads a file or standard input. It is intentionally a delimiter checker, not a full parser for any programming language. Offsets are zero-based byte positions.
