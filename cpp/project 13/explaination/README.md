# LineScout: Beginner-to-Advanced Explanation

## Beginner: what is a line search?
A text file is a sequence of characters. LineScout uses `std::getline` to obtain one line at a time, checks whether that line contains the requested text, and prints matching lines.

## Intermediate: separate the interface from the algorithm
The command-line program is an adapter. It parses arguments and chooses an input stream. The reusable `search` function knows nothing about filenames; it receives `std::istream` and `std::ostream`. This makes the core easy to test without temporary files.

## Advanced: string views and bounded memory
The query is a `std::string_view`, avoiding an unnecessary copy. Each line is stored in a reusable `std::string`. The algorithm scans candidate starting positions and compares query characters. The worst-case time is O(nq), while memory is O(L + q).

## Correctness details
Line numbers start at one. Empty queries match every line. A final line without a newline is still processed by `std::getline`. The current ignore-case behavior is ASCII-only and does not implement locale-aware or Unicode case folding.
