# TextFlow: beginner-to-advanced explanation

## Beginner: the problem
A paragraph can contain very long lines that are awkward to read in a terminal. TextFlow repacks words so each output line fits a chosen width. For example, width 10 turns `one two three` into `one two` and `three`.

## Intermediate: tokenization and packing
The program uses `std::getline` to read physical lines and `std::istringstream` to split each line on whitespace. It keeps a current output line. Before adding a word, it checks whether the separating space and word would exceed the requested width. If so, it emits the current line first.

## Long tokens
A token longer than the width cannot fit intact. TextFlow slices it into chunks no wider than the requested width. This guarantees the configured byte width, but may split URLs, identifiers, or unbroken strings.

## Advanced: API and error handling
The reusable API accepts input and output streams, so callers can use files, string streams, or standard input without coupling the library to the filesystem. A zero width is rejected with `std::invalid_argument`. The CLI validates the numeric argument and reports file-open/read failures with exit code 2.

## Complexity and extensions
The algorithm is O(N) in input bytes. The current implementation stores one source line at a time. Future improvements could stream tokens across physical lines, account for Unicode display width, support hyphenation, and add Markdown-aware paragraphs.
