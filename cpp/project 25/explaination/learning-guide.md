# StreamStats — Beginner-to-Advanced Explanation

## 1. Beginner: what are descriptive statistics?

A data set can be summarized with a few useful numbers. Count tells how many observations exist. Mean is the arithmetic average. Minimum and maximum describe the observed range. Variance measures how spread out values are around the mean.

For the sample 2, 4, 4, 4, 5, 5, 7, 9, the mean is 5 and the population variance is 4.

## 2. Why process values as a stream?

A simple approach stores every number in a vector, then loops over the vector to calculate the statistics. That uses O(N) memory. StreamStats instead updates a small fixed set of values whenever a new observation arrives. It can therefore process a very large file without retaining all its rows.

## 3. Welford's online algorithm

The class stores the number of observations, the current mean, and M2 (the sum of squared deviations from the current mean). For each new value, it computes the difference from the old mean, updates the mean, and adjusts M2 using the difference from the new mean. Dividing M2 by N gives population variance; dividing by N-1 gives sample variance.

This avoids the less stable formula E[x*x] - E[x]*E[x], which can lose precision when values are large but tightly clustered.

## 4. Sample versus population variance

Population variance describes the complete population supplied to the program and divides by N. Sample variance estimates a larger population from a sample and divides by N-1. Sample variance is undefined for fewer than two observations, so the API returns std::optional<double>.

## 5. Parsing and validation

std::from_chars parses the entire token without locale-dependent stream formatting. The CLI requires the parser to consume every character and rejects NaN and infinity. Blank lines are ignored; each other line must contain one number.

## 6. Advanced considerations

Welford's method is a one-pass online algorithm with constant memory. Floating-point arithmetic is still approximate, so tiny rounding differences are expected. The implementation rejects non-finite inputs and checks the updated mean and M2 for overflow. It does not promise exact decimal arithmetic, and the six-digit CLI output is a presentation choice rather than the internal precision.

## 7. Exercises

1. Add a sum query and compare it with mean * count.
2. Add a configurable output precision.
3. Extend the parser to accept comma-separated values while retaining strict token validation.
4. Add a merge operation for combining two independent Statistics accumulators.
5. Add a median implementation and explain why exact streaming median requires more memory than mean and variance.
