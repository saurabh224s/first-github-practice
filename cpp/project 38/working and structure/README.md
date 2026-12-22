# Working Structure — BitCountKit

```text
project 38/
├── CMakeLists.txt
├── README.md
├── include/bitcountkit/bit_count.hpp
├── src/bit_count.cpp
├── src/main.cpp
├── tests/test_bit_count.cpp
└── sample.txt
```

The CLI validates text input and calls the library. The library exposes independent fixed-width operations. Tests call the API directly, keeping algorithm checks separate from terminal formatting.

**Data flow:** decimal text → strict unsigned parse → uint64_t → C++20 bit operation → formatted report.

**Complexity:** each operation works on one fixed-width 64-bit value and uses O(1) additional storage.
