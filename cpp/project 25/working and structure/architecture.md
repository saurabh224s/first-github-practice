# StreamStats — Architecture and Working Structure

## Components

- include/streamstats.hpp declares the Statistics class and its read-only queries.
- src/streamstats.cpp implements the online update and variance calculations.
- src/main.cpp handles file/stdin selection, line parsing, diagnostics, and formatted output.
- tests/test_streamstats.cpp checks the library's mathematical and validation behavior.
- CMake builds the reusable library, CLI, and test executable independently.

## Data flow

1. Read one input line.
2. Trim ASCII whitespace around the line.
3. Parse the entire remaining token as a finite floating-point value.
4. Pass the observation to Statistics::add.
5. Update count, mean, second central-moment accumulator, minimum, and maximum.
6. Print the final report after input ends.

## Online variance

For an incoming value x and previous count n, Welford's update is:

- delta = x - mean
- new_mean = mean + delta / (n + 1)
- M2 = M2 + delta * (x - new_mean)

Population variance is M2 / n; sample variance is M2 / (n - 1) for n >= 2. The implementation checks non-finite input and detects non-finite intermediate results.

## Complexity

Each observation takes O(1) time and O(1) additional memory. Processing N observations therefore takes O(N) time and O(1) auxiliary memory.

## Error handling

Malformed tokens and non-finite values are rejected with a 1-based line number. File-open failures and stream read failures return exit code 2. An empty input is valid and reports a count of zero with unavailable statistics shown as n/a.
