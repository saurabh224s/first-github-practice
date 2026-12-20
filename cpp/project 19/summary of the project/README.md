# C++ Project 19 — CidrCalc

CidrCalc is a dependency-free C++20 IPv4 CIDR calculator. Given an address and prefix such as `192.168.1.130/24`, it calculates the canonical network address, broadcast address, total addresses, and usable-host count. An optional second address can be checked for membership.

## Features
- Strict dotted-decimal IPv4 and prefix parsing.
- Prefix range validation from /0 through /32.
- Network and broadcast calculations using a 32-bit mask.
- Address membership checks.
- Correct host-count conventions for /31 point-to-point links and /32 host routes.
- Command-line interface and reusable library.
- Clear invalid-input errors and exit status 2.

## Scope and limitations
IPv4 only; this is not an IPv6 tool. It calculates address ranges but does not inspect interfaces, routes, DNS, or the network. The /31 convention follows point-to-point use (two usable addresses); /32 represents one host address. No third-party runtime dependencies are required.
