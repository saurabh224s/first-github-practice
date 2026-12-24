cmake_minimum_required(VERSION 3.20)
project(ByteRuns VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_runs src/byte_runs.cpp)
target_include_directories(byte_runs PUBLIC include)

add_executable(byte_runs_demo src/main.cpp)
target_link_libraries(byte_runs_demo PRIVATE byte_runs)

add_executable(byte_runs_tests tests/test_byte_runs.cpp)
target_link_libraries(byte_runs_tests PRIVATE byte_runs)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_runs byte_runs_demo byte_runs_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_runs_regression COMMAND byte_runs_tests)
