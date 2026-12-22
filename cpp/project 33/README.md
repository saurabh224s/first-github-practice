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

## Verification record

GitHub Actions DurationKit run #3 (run ID `50943542475`, head commit `15b8653f32c198a6444e92eb4d93cdd515ad1b31`) completed successfully on 2026-12-22. The `build-test` job reported `success`: Release CMake configuration, strict-warning compilation, CTest regression tests, and the CLI smoke test all passed. This is hosted CI evidence; no new local execution is claimed in this verification update.
