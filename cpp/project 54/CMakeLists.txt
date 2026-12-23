cmake_minimum_required(VERSION 3.20)
project(BitStreamKit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bitstream src/bit_stream.cpp)
target_include_directories(bitstream PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(bitstream PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(bitstream_demo src/main.cpp)
target_link_libraries(bitstream_demo PRIVATE bitstream)
target_compile_options(bitstream_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_executable(bitstream_tests tests/test_bit_stream.cpp)
target_link_libraries(bitstream_tests PRIVATE bitstream)
target_compile_options(bitstream_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME bitstream_regression COMMAND bitstream_tests)
