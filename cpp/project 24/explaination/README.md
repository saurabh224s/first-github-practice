# RangeForge — Beginner-to-Advanced Explanation
## Beginner
A range such as 4-7 includes 4, 5, 6, and 7. A list may contain duplicates, overlaps, or appear out of order. RangeForge converts it to a shorter equivalent list.
## Intermediate
The parser splits on commas, trims surrounding whitespace, and uses `std::from_chars` to require a complete unsigned decimal integer. A single value becomes a range whose endpoints are equal. A hyphen introduces an inclusive pair.
## Advanced
Normalization sorts intervals lexicographically by start and then end. It scans once, extending the previous interval when the next start overlaps it or is exactly one greater. The adjacency test first checks that the previous endpoint is not UINT64_MAX, avoiding overflow. Sorting is O(n log n), merging O(n), and auxiliary storage O(n).
## Design boundaries
The API throws `std::invalid_argument` for malformed input. The CLI translates exceptions into a concise diagnostic and exit status 2. This version deliberately handles non-negative 64-bit integer domains only; it does not expand ranges into individual values.
