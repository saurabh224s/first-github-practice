# C++ Project 105 — ByteWindowErrorHistogram

## Summary
ByteWindowErrorHistogram counts how often each signed prediction residual occurs for paired unsigned-byte observations. A residual is `predicted - actual`, so its complete domain is [-255, 255]. The result is a fixed 511-bin histogram, with no heap allocation inside the algorithm and O(n + 511) time / O(511) result storage.

For actual values `10 20 30 40 50` and predictions `12 18 33 39 53`, residuals are `+2 -2 +3 -1 +3`: the +3 bin has frequency 2; -2, -1, and +2 each have frequency 1.

## Architecture / working structure
```text
actual and predicted spans
  -> reject empty or unequal lengths
  -> initialize 511 zeroed counters
  -> for each pair, promote bytes to int
  -> residual = predicted - actual
  -> map residual r to index r + 255
  -> increment that bin
  -> return count and histogram
```
- `include/codec/byte_window_error_histogram.hpp`: public result and API.
- `src/byte_window_error_histogram.cpp`: validated single-pass implementation.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_histogram.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, strict warnings, CTest.

## Beginner explanation
A prediction error tells us how far a prediction is from the real value. This tool does more than calculate an average: it counts every exact error value. Positive errors mean over-prediction; negative errors mean under-prediction; zero means an exact prediction. Seeing the distribution helps distinguish many small errors from a few repeated large errors.

## Intermediate explanation
For each paired observation i, let eᵢ = int(predictedᵢ) - int(actualᵢ). Since both inputs are bytes, eᵢ is in [-255,255]. The histogram index is eᵢ + 255, mapping -255 to slot 0, zero to slot 255, and +255 to slot 510. Every valid observation increments exactly one bin; therefore the sum of all bins equals N.

## Advanced explanation and edge cases
The cast to int occurs before subtraction, avoiding unsigned-byte wraparound (for example, 0 - 255 must be -255, not 1). The API uses non-owning `std::span<const std::uint8_t>` inputs and returns an owning `std::array<std::size_t,511>`. Empty and unequal-sized inputs return `std::nullopt`; valid singleton inputs are supported. Out-of-domain frequency queries safely return zero. The fixed result occupies 511 counters; processing is O(N), with no dynamic allocation in the function.

## API
```cpp
std::optional<ByteWindowErrorHistogram>
byte_window_error_histogram(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted);
std::size_t ByteWindowErrorHistogram::frequency(int error) const noexcept;
```

## Click-by-click run guide
Prerequisites: CMake 3.20+ and a C++20 compiler. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux
1. Install GCC/Clang and CMake using your distribution package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 105" -B build/byte-window-error-histogram -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-error-histogram --parallel`.
6. Test: `ctest --test-dir build/byte-window-error-histogram --output-on-failure`.
7. Run: `./build/byte-window-error-histogram/byte_window_error_histogram_demo`.

### macOS
1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake using a free package manager or official installer.
3. Open Terminal at the repository root.
4. Run the configure, build, and CTest commands above.
5. Run `./build/byte-window-error-histogram/byte_window_error_histogram_demo`.

### Windows / Visual Studio
1. Install Visual Studio Community and select **Desktop development with C++**.
2. Install CMake (or use the Visual Studio CMake integration).
3. Open **Developer PowerShell for VS** at the repository root.
4. Configure: `cmake -S "cpp/project 105" -B build/byte-window-error-histogram`.
5. Build: `cmake --build build/byte-window-error-histogram --config Release`.
6. Test: `ctest --test-dir build/byte-window-error-histogram -C Release --output-on-failure`.
7. Run: `build\byte-window-error-histogram\Release\byte_window_error_histogram_demo.exe`.

## Expected demonstration
```text
count=5
error=-2 frequency=1
error=-1 frequency=1
error=+2 frequency=1
error=+3 frequency=2
```

## Verification status
Local verification on 2026-12-26: GNU C++ 14.2.0 and CMake 3.31.6, Release configuration, strict warnings (-Wall -Wextra -Wpedantic -Werror), build, CTest 1/1, all 22 always-active assertions, and demonstration passed. The locally executed source and test snapshot matches the committed implementation. Hosted GitHub Actions run #2 (ID 51895756758) was queued at the time of this update; hosted verification remains pending.
