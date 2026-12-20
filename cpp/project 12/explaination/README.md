# WordWeaver — Beginner to Advanced

## Beginner: tokens and counts
A token is a word-like sequence. Each time a token ends, its counter increases. `std::map` stores the token as a key and its frequency as the value.

## Intermediate: normalization and streams
Casting `char` to `unsigned char` before calling `<cctype>` avoids undefined behavior for negative signed-char values. `std::tolower` normalizes ASCII bytes. Reading from `std::istream` lets the same algorithm work for files and pipes.

## Advanced: invariants and complexity
While scanning, `token` contains only the current candidate word. A trailing apostrophe is removed before insertion, so punctuation at token boundaries cannot create a distinct key. Each input byte is processed once; ordered-map operations cost O(log U), where U is the number of unique words. Byte-wise ASCII tokenization is not Unicode linguistic segmentation.

## Exercises
1. Add an option to display the most frequent K words.
2. Add a configurable minimum word length.
3. Replace `std::map` with `std::unordered_map` and sort only at output time; compare trade-offs.
