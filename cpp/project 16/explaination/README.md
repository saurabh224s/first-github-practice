# RadixKit: beginner-to-advanced explanation

## Beginner: positional number systems
A number's digits depend on its base. Decimal uses ten symbols; binary uses two; hexadecimal uses sixteen. RadixKit converts a decimal integer into any base from 2 to 36.

## Intermediate: repeated division
To convert 255 to base 16, divide by 16: quotient 15, remainder 15. The remainder maps to `f`; repeating with quotient 15 yields another `f`. Read the remainders in reverse order: `ff`.

## Signed integers and edge cases
The absolute value of the minimum signed 64-bit integer cannot be represented as a signed 64-bit value. The implementation avoids negating that value directly: it computes `-(value + 1)` first, converts to unsigned, then adds one. This safely represents the magnitude 2^63.

## Advanced: parsing and complexity
The CLI uses `std::from_chars` to reject trailing characters and detect integer overflow without locale-dependent parsing. Conversion takes O(log_base(|value|)) divisions and uses a fixed 65-byte buffer, enough for a sign plus 64 binary digits.

Possible extensions include parsing from arbitrary source bases, uppercase output, prefixes such as `0x`, and arbitrary-precision integers.
