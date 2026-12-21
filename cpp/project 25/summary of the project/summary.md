# StreamStats — Project Summary

StreamStats is a dependency-free C++20 command-line tool and reusable library for calculating descriptive statistics from a stream of numeric observations. It reads one finite floating-point value per non-empty line from a file or standard input and reports count, arithmetic mean, minimum, maximum, population variance, and sample variance.

## Features

- Incremental statistics using Welford's online algorithm.
- Stable variance accumulation without storing the full data set.
- File input or standard input.
- Strict full-token numeric parsing; rejects trailing junk, NaN, and infinities.
- Line-numbered input diagnostics and non-zero exit status on invalid input.
- Explicit n/a for sample variance when fewer than two observations exist.
- C++20 standard-library-only implementation and CMake build.

## Scope and limitations

Input is line-oriented: each non-empty line must contain exactly one number. Blank lines are ignored. Output is rounded to six decimal places. This first version does not calculate median, quantiles, weighted statistics, or grouped statistics. The library's auxiliary storage is constant with respect to the number of observations.

## Example

For the sample values 2, 4, 4, 4, 5, 5, 7, 9, the program reports count 8, mean 5, minimum 2, maximum 9, population variance 4, and sample variance approximately 4.571429.
