#pragma once
#include <cstdint>
#include <iosfwd>
#include <string>
namespace filestamp {
struct Digest { std::uint64_t hash{}; std::uint64_t bytes{}; };
// Computes a 64-bit FNV-1a non-cryptographic fingerprint incrementally.
Digest fingerprint(std::istream& input);
std::string to_hex(std::uint64_t value);
} // namespace filestamp
