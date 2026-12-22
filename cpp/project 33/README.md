# DurationKit

DurationKit parses compact, human-readable non-negative durations into std::chrono::milliseconds and formats values back into a canonical compact representation.

Supported units are d, h, m, s, and ms. Components must appear once in descending order, for example 2d4h3m10s25ms. The parser rejects signs, unknown units, repeated or out-of-order units, and values that exceed the signed 64-bit millisecond range.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

```sh
./build/durationkit_cli 1h30m15s250ms
# 5415250 ms (1h30m15s250ms)
```

The project is dependency-free C++20. It does not parse calendar dates, fractional units, negative durations, or locale-specific text.
