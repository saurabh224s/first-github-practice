# RadixKit — C++ Project 16

RadixKit converts signed 64-bit decimal integers to bases 2 through 36. It provides a reusable C++20 formatting function and a small command-line interface. Digits above nine use lowercase letters a–z.

## Features
- Bases 2–36.
- Positive, negative, zero, and full signed 64-bit range.
- Correct handling of INT64_MIN without signed overflow.
- Strict CLI parsing with `std::from_chars`.
- No third-party dependencies.

The CLI accepts a decimal integer and target base, then prints the converted value. Invalid numbers, overflow, malformed bases, and bases outside 2–36 return exit code 2.
