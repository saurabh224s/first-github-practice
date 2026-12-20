# CidrCalc: beginner-to-advanced explanation

## Beginner: what is CIDR?
CIDR writes an IPv4 address followed by a slash and a prefix length. For example, `192.168.1.130/24` says that the first 24 bits identify the network. The remaining 8 bits identify addresses within that network.

## Intermediate: masks and bitwise operations
A /24 mask is `255.255.255.0`. Bitwise AND clears the host bits, producing `192.168.1.0`. Setting all host bits to one produces the broadcast address `192.168.1.255`. CidrCalc stores the four octets in one unsigned 32-bit integer.

## Advanced: boundaries and correctness
The /0 mask is zero and covers the entire IPv4 space; it must not be computed by shifting a 32-bit value left by 32. A 64-bit count stores 2^32 addresses. Traditional subnets reserve network and broadcast addresses, but /31 point-to-point networks use both addresses and /32 identifies one host route. The implementation treats these cases explicitly.

The parser uses `std::from_chars` and verifies that every character was consumed, preventing partial parses such as an octet with trailing letters. It rejects missing octets, extra separators, out-of-range octets, and prefixes outside 0–32.
