cmake_minimum_required(VERSION 3.20)
project(ByteRunLength VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_run_length src/byte_run_length.cpp)
target_include_directories(byte_run_length PUBLIC include)

add_executable(byte_run_length_demo src/main.cpp)
target_link_libraries(byte_run_length_demo PRIVATE byte_run_length)

add_executable(byte_run_length_tests tests/test_byte_run_length.cpp)
target_link_libraries(byte_run_length_tests PRIVATE byte_run_length)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_run_length byte_run_length_demo byte_run_length_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_run_length_regression COMMAND byte_run_length_tests)
