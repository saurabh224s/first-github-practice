# C++ Project 79 — ByteDisjoint

## Summary
ByteDisjoint determines whether two sorted byte sequences have no value in common. Any shared byte makes the result false; duplicate counts do not change this rule.

```text
Left:   01 02 04 08
Right:  03 05 07 09
Result: disjoint=true
```

## Architecture and working structure
- `include/codec/byte_disjoint.hpp`: reusable API.
- `src/byte_disjoint.cpp`: sortedness validation and two-pointer algorithm.
- `src/main.cpp`: demonstration.
- `tests/test_byte_disjoint.cpp`: 15 always-active regression checks.
- `CMakeLists.txt`: library, demo, and CTest targets.
- `.github/workflows/byte-disjoint.yml`: hosted build/test workflow.

## Beginner-to-advanced explanation
Start at the first element of each sorted sequence. If values match, return false. If the left value is smaller, advance left; otherwise advance right. When either sequence ends, no common value exists and the result is true. Sorting makes advancing the smaller value safe because it cannot match any later value on the other side.

Both inputs are checked with `std::is_sorted`; unsorted input throws `std::invalid_argument`. Inputs are never modified. The algorithm is O(n + m) time, including validation, and O(1) auxiliary space. Empty inputs are disjoint. This is value-based disjointness, not multiset subtraction: one shared occurrence is enough to report overlap.

## API
```cpp
bool byte_disjoint::are_disjoint_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);
```

## Click-by-click run guide
1. Install a C++20 compiler and CMake 3.20+.
2. Clone the repository and checkout `development/project-series`.
3. Open a terminal/PowerShell at the repository root.
4. Configure: `cmake -S "cpp/project 79" -B "cpp/project 79/build" -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build "cpp/project 79/build" --parallel`.
6. Test: `ctest --test-dir "cpp/project 79/build" --output-on-failure`.
7. Run Linux/macOS: `"cpp/project 79/build/byte_disjoint_demo"`.
8. Run Windows: `cpp/project 79/build/Release/byte_disjoint_demo.exe`.

On Windows, use Visual Studio Community with **Desktop development with C++**. On macOS, install Xcode Command Line Tools. Linux users can install GCC/Clang, CMake, and Git through their distribution package manager.

## Regression coverage
15 checks cover empty inputs, one-empty cases, disjoint and overlapping sequences, overlap positions, singleton and duplicate overlap, byte boundaries 0/255, unsorted input rejection, and input immutability.

## Verification status

Verified locally on 2026-12-25 using the exact source, header, demo, test, and CMake file contents fetched from this branch. Environment: GNU C++ 14.2.0, CMake Release, with `-Wall -Wextra -Wpedantic -Werror`. CMake configure and compilation succeeded; CTest passed 1/1; the regression executable reported `15 checks passed`; the demo printed `disjoint=true`. This local verification does not assert a hosted GitHub Actions result. Hosted CI status was not independently confirmed in this run.


## Sequential audit — 2026-12-25

The branch audit confirms that the local Release build and 15 regression checks are documented above, but hosted verification had not yet been recorded. A documentation-only commit is being used to retrigger the existing path-filtered GitHub Actions workflow against the current branch snapshot. Completion remains pending until that run is inspected and succeeds.

## Final hosted verification — 2026-12-25

GitHub Actions ByteDisjoint run #1 (ID `51723752836`) completed successfully on 2026-12-25 against commit `edcf80b59f7528bcce4f2430fcccb1fe78511956`. The Release configuration, strict-warning build, regression test step, demonstration, and job completion all succeeded. This closes the previously pending hosted-verification item; Project 79 is complete. The branch's local verification record above remains unchanged.
