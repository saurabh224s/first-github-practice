#pragma once
#include <cstddef>
#include <iosfwd>
namespace textflow {
// Reflow whitespace-separated text to lines no wider than width.
// Empty input lines create paragraph breaks. A single word longer than
// width is split into width-sized chunks.
void wrap(std::istream& input, std::ostream& output, std::size_t width);
}
