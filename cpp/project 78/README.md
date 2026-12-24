# C++ Project 78 — ByteSubset

## Summary
ByteSubset answers whether one sorted byte sequence is a **multiset subset** of another. Every occurrence in the candidate must be matched by a distinct occurrence in the available sequence. Thus `{04, 04}` is a subset of `{01, 04, 04, 09}`, but `{04, 04, 04}` is not. The operation uses raw bytes (0–255), not text characters.

## Architecture and working structure
- `include/codec/byte_subset.hpp`: small reusable API contract.
- `src/byte_subset.cpp`: sorted-input validation and two-pointer subset scan.
- `src/main.cpp`: deterministic example program.
- `tests/test_byte_subset.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone C++20 build and CTest registration.
- `.github/workflows/byte-subset.yml`: hosted Release build and test workflow.

The candidate pointer advances only after a matching occurrence is found. The available pointer advances when its value is smaller. If the available value has already passed the candidate value, the candidate cannot be matched and the function returns false immediately.

## Beginner-to-advanced explanation
Think of the available sequence as a bag of numbered tokens and the candidate as the tokens you want to take. Each requested token needs its own matching token. Reusing the same token twice would be incorrect, which is why duplicates matter.

Both inputs must be sorted in nondecreasing order. Sorting lets two indexes move only forward: a smaller available value can never match the current candidate, so it is safe to skip it. When values match, both indexes advance, consuming exactly one occurrence from each side. If the candidate is exhausted, every requested byte was found. If the available sequence ends first, the candidate is not a subset.

The function validates both sequences and throws `std::invalid_argument` if either is unsorted. It does not mutate either input. The scan is linear and does not allocate additional storage.

## Complexity
For candidate length `n` and available length `m`, validation and scanning take O(n + m) time. Auxiliary space is O(1).

## Build and run — click-by-click

### Linux / macOS
1. Install GCC 10+ or Clang 12+ and CMake 3.20+.
2. Open a terminal in `cpp/project 78`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/byte_subset_demo`.

### Windows
1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 78`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\\Release\\byte_subset_demo.exe`.

Expected output: `subset=true`.

## Regression coverage
Seventeen always-active checks cover empty sequences, exact matches, gaps, missing values, duplicates with equal/insufficient/excess multiplicity, byte boundaries 0 and 255, both unsorted-input rejection paths, and input immutability.

## Scope
This is multiset-subset testing, not ordinary set membership: duplicate counts are significant. Inputs are required to be sorted; the function deliberately does not sort or copy them. No third-party dependencies are required.

Project 78 is active. Completion will be recorded only after local and hosted verification.


## Verification record — 2026-12-25

The committed source and corrected committed regression test were verified with GNU C++ 14.2.0 in a Release CMake build using `-Wall -Wextra -Wpedantic -Werror`. CMake configuration and compilation succeeded, CTest passed 1/1, all 17 always-active checks passed, and the demonstration printed `subset=true`.

GitHub Actions ByteSubset run #2 (run ID `51669565028`, source commit `2a56e1a082cc9209d51379478948be9b6fb64b7f`) completed successfully on 2026-12-25. The Release configuration, strict-warning build, regression tests, demonstration, and job completion all succeeded. Project 78 is complete; Project 79 has not started.
