cmake_minimum_required(VERSION 3.20)
project(ByteUnion VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_union src/byte_union.cpp)
target_include_directories(byte_union PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(byte_union PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_union_demo src/main.cpp)
target_link_libraries(byte_union_demo PRIVATE byte_union)
target_compile_options(byte_union_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(test_byte_union tests/test_byte_union.cpp)
target_link_libraries(test_byte_union PRIVATE byte_union)
target_compile_options(test_byte_union PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_test(NAME byte_union_regression COMMAND test_byte_union)
