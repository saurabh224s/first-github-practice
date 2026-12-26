cmake_minimum_required(VERSION 3.20)
project(ByteWindowErrorRunDistribution LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_error_run_distribution
    src/byte_window_error_run_distribution.cpp)
target_include_directories(byte_window_error_run_distribution PUBLIC include)
target_compile_options(byte_window_error_run_distribution
    PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_window_error_run_distribution_demo src/main.cpp)
target_link_libraries(byte_window_error_run_distribution_demo
    PRIVATE byte_window_error_run_distribution)
target_compile_options(byte_window_error_run_distribution_demo
    PRIVATE -Wall -Wextra -Wpedantic -Werror)

include(CTest)
if(BUILD_TESTING)
    add_executable(byte_window_error_run_distribution_tests
        tests/test_byte_window_error_run_distribution.cpp)
    target_link_libraries(byte_window_error_run_distribution_tests
        PRIVATE byte_window_error_run_distribution)
    target_compile_options(byte_window_error_run_distribution_tests
        PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME byte_window_error_run_distribution_tests
        COMMAND byte_window_error_run_distribution_tests)
endif()
