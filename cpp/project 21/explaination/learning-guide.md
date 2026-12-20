# ByteSketch: beginner-to-advanced explanation

## Beginner: bytes are not characters
A file is a sequence of byte values from 0 through 255. Text is one possible interpretation. Binary-mode input avoids platform newline translation and preserves zero bytes.

## Intermediate: stream and count
The analyzer consumes one byte at a time. It converts char to unsigned char before using it as an array index; plain char may be signed, so conversion prevents negative indexing for values above 127.

The 256-element histogram records every possible byte. Printable ASCII (32–126), ASCII whitespace, and zero-byte counts are reported. Categories can overlap: a space is printable and whitespace.

## Advanced: Shannon entropy
Entropy measures distribution uncertainty. A stream containing one repeated byte has entropy 0 bits per byte. A uniform distribution across all 256 byte values has entropy 8 bits per byte. High entropy alone does not prove encryption; sample size and content matter.

## Build and run
```sh
cmake -S "cpp/project 21/project" -B build/bytesketch -DCMAKE_BUILD_TYPE=Release
cmake --build build/bytesketch --parallel
ctest --test-dir build/bytesketch --output-on-failure
./build/bytesketch/bytesketch-cli "cpp/project 21/project/sample/example.txt"
printf 'aaaa' | ./build/bytesketch/bytesketch-cli -
```
