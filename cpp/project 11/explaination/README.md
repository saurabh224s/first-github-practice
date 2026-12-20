# ByteCount: beginner-to-advanced explanation

## Beginner
A byte is a stored unit of data. A newline is the line-feed byte '\\n'. A word here means a run of bytes that does not contain ASCII whitespace. ByteCount reads input and keeps three totals.

## Intermediate
The loop calls `istream::get` once per byte. `in_word` remembers whether the previous byte was part of a word. Whitespace clears the state; a non-whitespace byte increments the word count only when the state was false. This counts a word once, not once per character.

## Advanced
Input is opened with `std::ios::binary` to prevent text-mode newline translation from changing byte totals. Counters use `std::uint64_t`. The API accepts `std::istream&`, which makes it reusable with files, standard input, and string streams in tests. The algorithm is single-pass O(n) with O(1) auxiliary space.

## Important semantics
- Lines count LF bytes. Text without a final LF still contributes bytes and words, but no additional line.
- Six ASCII whitespace bytes delimit words.
- UTF-8 is not decoded: a multibyte character contributes its encoded byte length.
- A stream's badbit is treated as an I/O error.
