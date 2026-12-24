cmake_minimum_required(VERSION 3.20)
project(ByteKth LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_kth src/byte_kth.cpp)
target_include_directories(byte_kth PUBLIC include)

add_executable(byte_kth_demo src/main.cpp)
target_link_libraries(byte_kth_demo PRIVATE byte_kth)

enable_testing()
add_executable(byte_kth_tests tests/test_byte_kth.cpp)
target_link_libraries(byte_kth_tests PRIVATE byte_kth)
add_test(NAME byte_kth_regression COMMAND byte_kth_tests)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_kth byte_kth_demo byte_kth_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()
