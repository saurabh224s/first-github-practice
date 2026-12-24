cmake_minimum_required(VERSION 3.20)
project(ByteSubset LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_subset src/byte_subset.cpp)
target_include_directories(byte_subset PUBLIC include)
target_compile_options(byte_subset PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_subset_demo src/main.cpp)
target_link_libraries(byte_subset_demo PRIVATE byte_subset)
target_compile_options(byte_subset_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_executable(test_byte_subset tests/test_byte_subset.cpp)
target_link_libraries(test_byte_subset PRIVATE byte_subset)
target_compile_options(test_byte_subset PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME byte_subset_regression COMMAND test_byte_subset)
