# C++ Project 55 — BitVectorKit

BitVectorKit is a dependency-free C++20 dynamic bit vector backed by 64-bit words. It provides checked bit mutation, population count, and efficient iteration over set-bit indices.

## Features
- Arbitrary logical bit count; storage rounds up to 64-bit words.
- Checked set, reset, flip, and test operations.
- Population count using C++20 `std::popcount`.
- Find-first and find-next using trailing-zero counting.
- Explicit bounds errors; unused padding bits are never exposed.
- Standard-library-only implementation.

## Architecture
```text
application -> BitVector API -> vector<uint64_t> words
                              -> word index + bit offset
                              -> popcount / countr_zero
```
Each logical index maps to word `index / 64` and offset `index % 64`. Mutations use a one-bit mask. Searches skip zero words and use `std::countr_zero` to locate the first set bit.

## Beginner example
A vector of 130 bits uses three 64-bit words. Setting indices 0, 64, and 129 sets the first bit of word 0, first bit of word 1, and second bit from the top of the logical final range. The demo prints the size, number of set bits, and set indices.

## Advanced notes
- Bit numbering is least-significant-bit first within each 64-bit word.
- `find_next(i)` searches strictly after i.
- `count()` is O(number of storage words); mutations and tests are O(1).
- Finding the next set bit is O(number of words skipped), with constant-time word-level bit scanning.
- The constructor's storage calculation assumes a representable allocation size; allocation failure is reported by the standard library.
- This is an in-memory primitive, not a serialized file format or thread-safe concurrent container.

## Build and run — click by click
### Linux / macOS
1. Install a C++20 compiler (GCC 11+ or Clang 14+) and CMake 3.20+.
2. Clone the repository: `git clone https://github.com/saurabh224s/first-github-practice.git`.
3. Open a terminal in `cpp/project 55`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/bitvector_demo`.

### Windows
1. Install Visual Studio 2022 with the C++ workload and CMake.
2. Open Developer PowerShell in `cpp\project 55`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\bitvector_demo.exe`.

## Working structure
- `include/bitvector/bit_vector.hpp`: public API.
- `src/bit_vector.cpp`: storage and bit algorithms.
- `src/main.cpp`: runnable demonstration.
- `tests/test_bit_vector.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, demo, and CTest targets.

## Scope
No resizing, serialization, atomic operations, rank/select index, or boolean vector algebra. Those are intentionally separate concerns.


## Verification record

GitHub Actions BitVectorKit run #1 (run ID `51331840649`, commit `15582cd934485fad960b239c854e379d10eacd82`) completed successfully on 2026-12-23. The `build-test` job reported `success`: Release CMake configuration, strict-warning compilation, CTest (1/1 test target passed; 17 regression checks reported by the test executable), and the demonstration all succeeded. The demo printed `size=130 count=3`, `set indices: 0 64 129`, and `after flip count=2`. This is hosted CI evidence; no separate local repository build is claimed. Project 55 is complete; Project 56 has not started.
