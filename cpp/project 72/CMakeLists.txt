cmake_minimum_required(VERSION 3.20)
project(ByteUnique LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_unique src/byte_unique.cpp)
target_include_directories(byte_unique PUBLIC include)
target_compile_options(byte_unique PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_unique_demo src/main.cpp)
target_link_libraries(byte_unique_demo PRIVATE byte_unique)
target_compile_options(byte_unique_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_unique_tests tests/test_byte_unique.cpp)
target_link_libraries(byte_unique_tests PRIVATE byte_unique)
target_compile_options(byte_unique_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_test(NAME byte_unique_regression COMMAND byte_unique_tests)
