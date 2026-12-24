cmake_minimum_required(VERSION 3.20)
project(ByteQuartiles LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_quartiles src/byte_quartiles.cpp)
target_include_directories(byte_quartiles PUBLIC include)
target_compile_options(byte_quartiles PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_quartiles_demo src/main.cpp)
target_link_libraries(byte_quartiles_demo PRIVATE byte_quartiles)
target_compile_options(byte_quartiles_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_executable(test_byte_quartiles tests/test_byte_quartiles.cpp)
target_link_libraries(test_byte_quartiles PRIVATE byte_quartiles)
target_compile_options(test_byte_quartiles PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME byte_quartiles_regression COMMAND test_byte_quartiles)
