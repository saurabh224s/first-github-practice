cmake_minimum_required(VERSION 3.20)
project(ByteWindowErrorRunMagnitudeProfile LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_error_run_magnitude_profile
    src/byte_window_error_run_magnitude_profile.cpp)
target_include_directories(byte_window_error_run_magnitude_profile PUBLIC include)

add_executable(byte_window_error_run_magnitude_profile_demo src/main.cpp)
target_link_libraries(byte_window_error_run_magnitude_profile_demo
    PRIVATE byte_window_error_run_magnitude_profile)

add_executable(byte_window_error_run_magnitude_profile_tests
    tests/test_byte_window_error_run_magnitude_profile.cpp)
target_link_libraries(byte_window_error_run_magnitude_profile_tests
    PRIVATE byte_window_error_run_magnitude_profile)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_window_error_run_magnitude_profile
                   byte_window_error_run_magnitude_profile_demo
                   byte_window_error_run_magnitude_profile_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
elseif(MSVC)
    foreach(target byte_window_error_run_magnitude_profile
                   byte_window_error_run_magnitude_profile_demo
                   byte_window_error_run_magnitude_profile_tests)
        target_compile_options(${target} PRIVATE /W4 /WX /permissive-)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_window_error_run_magnitude_profile_regression
    COMMAND byte_window_error_run_magnitude_profile_tests)
