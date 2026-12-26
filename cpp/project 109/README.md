# C++ Project 109 — ByteWindowErrorTransitions

## Summary

Measure how the *direction* of prediction error changes from one observation to the next. For each pair, residual = predicted - actual. Each residual is classified as negative, zero, or positive. The library builds a 3×3 transition-count matrix, row totals, and conditional transition probabilities.

For actual values `10 20 30 40 50 60` and predictions `8 20 33 39 55 65`, residuals are `-2 0 +3 -1 +5 +5`, giving signs `negative, zero, positive, negative, positive, positive`. The five transitions are N→Z, Z→P, P→N, N→P, and P→P.

## Architecture and working structure

```text
paired byte spans
  -> validate non-empty equal lengths
  -> calculate signed residuals (int)
  -> classify each residual sign
  -> count each adjacent sign pair in a 3x3 matrix
  -> calculate row totals
  -> query conditional probabilities
```

- `include/codec/byte_window_error_transitions.hpp`: public enum, result structure, and API.
- `src/byte_window_error_transitions.cpp`: residual calculation, sign classification, transition counting, probability query.
- `src/main.cpp`: deterministic example and readable matrix output.
- `tests/test_byte_window_error_transitions.cpp`: always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, and CTest target.

## Beginner explanation

A residual tells whether a prediction was too small or too large. Negative means under-prediction (predicted < actual); positive means over-prediction; zero means exact. Looking at residuals one at a time hides whether errors tend to keep the same direction or switch direction. This project counts those consecutive changes.

A 3×3 matrix has one row for the previous sign and one column for the next sign. For example, the positive→positive cell counts how often an over-prediction is followed by another over-prediction.

## Intermediate explanation

For observations i=0…n−1, compute eᵢ = int(predictedᵢ) − int(actualᵢ). Define s(e) ∈ {N,Z,P}. For every i from 1 to n−1, increment C[s(eᵢ₋₁), s(eᵢ)]. The total transition count is n−1. The row total R[a] = Σ_b C[a,b]. When R[a] > 0, the conditional estimate P(b|a) = C[a,b]/R[a]. If a row has no outgoing observations, probability() returns nullopt rather than dividing by zero.

## Advanced notes

- Signed subtraction is performed after promoting each byte to int; the residual range is [-255,255].
- The count matrix uses `std::size_t`; at most n−1 increments occur.
- Time complexity is O(n); auxiliary result storage is O(n) for retained residuals and O(1) for the matrix.
- A one-observation input is valid and yields zero transitions. Empty or unequal-length spans return nullopt.
- Probabilities are empirical conditional frequencies, not proof of a causal or stationary Markov process. Sequence order matters; this statistic should be interpreted with domain context.
- The enum values are validated before indexing the matrix, so invalid cast enum values return nullopt from probability().

## API

```cpp
enum class codec::ErrorSign { negative, zero, positive };

std::optional<codec::ByteWindowErrorTransitions>
codec::byte_window_error_transitions(
    std::span<const std::uint8_t> actual,
    std::span<const std::uint8_t> predicted);

std::optional<double> result.probability(ErrorSign from, ErrorSign to) const;
```

## Click-by-click run guide

Prerequisites: CMake 3.20+ and a C++20 compiler. GCC, Clang, and Visual Studio Community are free options.

1. Clone the repository from GitHub, then check out branch `development/project-series`.
2. Open a terminal in the repository root.
3. Configure: `cmake -S "cpp/project 109" -B build/byte-window-error-transitions -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-window-error-transitions --parallel`.
5. Test: `ctest --test-dir build/byte-window-error-transitions --output-on-failure`.
6. Run: `./build/byte-window-error-transitions/byte_window_error_transitions_demo`.

On Windows, build with `cmake --build build/byte-window-error-transitions --config Release`, test with `ctest --test-dir build/byte-window-error-transitions -C Release --output-on-failure`, then run `build\byte-window-error-transitions\Release\byte_window_error_transitions_demo.exe`.

## Expected output

```text
observations=6
transitions=5
negative: negative=0 zero=1 positive=1
zero: negative=0 zero=0 positive=1
positive: negative=1 zero=0 positive=1
p(negative->positive)=0.500000
```
