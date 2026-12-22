# Project summary — DurationKit

DurationKit is a small C++20 library and CLI for parsing compact duration strings into a signed 64-bit millisecond count and formatting non-negative millisecond values canonically. It supports days, hours, minutes, seconds, and milliseconds, validates descending non-repeated units, and checks arithmetic overflow before multiplication/addition. The repository includes a reusable API, CLI, CMake build, sample input, and 11 always-active regression checks. It has no third-party dependencies.
