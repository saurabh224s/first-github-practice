cmake_minimum_required(VERSION 3.20)
project(ByteWindowCorrelation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_correlation src/byte_window_correlation.cpp)
target_include_directories(byte_window_correlation PUBLIC include)

add_executable(byte_window_correlation_demo src/main.cpp)
target_link_libraries(byte_window_correlation_demo PRIVATE byte_window_correlation)

add_executable(test_byte_window_correlation tests/test_byte_window_correlation.cpp)
target_link_libraries(test_byte_window_correlation PRIVATE byte_window_correlation)

if(MSVC)
    foreach(target byte_window_correlation byte_window_correlation_demo test_byte_window_correlation)
        target_compile_options(${target} PRIVATE /W4 /WX)
    endforeach()
else()
    foreach(target byte_window_correlation byte_window_correlation_demo test_byte_window_correlation)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_window_correlation_regression COMMAND test_byte_window_correlation)
