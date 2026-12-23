#include "bitstream/bit_stream.hpp"

#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
}

int main() {
    try {
        bitstream::BitWriter writer;
        writer.write_bits(5, 3);       // 101
        writer.write_bits(3, 2);       // 11 -> 10111
        writer.write_bits(0xA5, 8);    // crosses byte boundary
        check(writer.bit_size() == 13, "bit size");
        check(writer.bytes().size() == 2, "byte count");
        check(writer.bytes()[0] == 0xBD && writer.bytes()[1] == 0x28, "MSB-first packing");

        bitstream::BitReader reader(writer.bytes(), writer.bit_size());
        std::uint64_t value = 999;
        check(reader.read_bits(3, value) && value == 5, "read first field");
        check(reader.read_bits(2, value) && value == 3, "read second field");
        check(reader.read_bits(8, value) && value == 0xA5, "read cross-byte field");
        check(reader.remaining() == 0, "reader exhausted");
        value = 77;
        check(!reader.read_bits(1, value) && value == 77, "failed read preserves output");
        check(reader.position() == 13, "failed read preserves cursor");

        bitstream::BitWriter empty;
        empty.write_bits(0, 0);
        check(empty.bit_size() == 0 && empty.bytes().empty(), "zero-width write");
        bitstream::BitWriter full;
        full.write_bits(UINT64_MAX, 64);
        check(full.bytes().size() == 8, "64-bit write");

        bool rejected = false;
        try { writer.write_bits(8, 3); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected, "reject value overflow");
        rejected = false;
        try { writer.write_bits(0, 65); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected, "reject width over 64");

        rejected = false;
        try { bitstream::BitReader invalid(writer.bytes(), writer.bytes().size() * 8U + 1U); }
        catch (const std::invalid_argument&) { rejected = true; }
        check(rejected, "reject bit size beyond storage");

        std::cout << checks << " checks passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
