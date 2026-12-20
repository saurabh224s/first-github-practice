# Architecture and working structure

## Data flow
1. CLI validates exactly one source argument.
2. A named file is opened in binary mode; a hyphen selects standard input.
3. The library reads one byte at a time from an input stream.
4. Each byte updates total count, histogram, and ASCII category counters.
5. At EOF, Shannon entropy is calculated from non-zero histogram buckets.
6. CLI prints a key/value report.

## Components
- include/bytesketch/bytesketch.hpp: public statistics type and stream API.
- src/bytesketch.cpp: binary-safe analysis and entropy calculation.
- src/main.cpp: argument handling, file lifecycle, and output formatting.
- tests/test_bytesketch.cpp: deterministic unit tests.

## Complexity
For B input bytes and a fixed 256-value alphabet, scanning is O(B), entropy calculation is O(256), and memory is O(256), independent of file size.

## Entropy
For each byte value i with frequency f_i, p_i = f_i / B. Shannon entropy is H = -sum(p_i * log2(p_i)). Empty input is defined as H = 0. A constant stream has zero entropy; a uniform distribution over all 256 byte values has 8 bits per byte.
