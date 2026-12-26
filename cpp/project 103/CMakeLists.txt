cmake_minimum_required(VERSION 3.20)
project(ByteWindowLinearRegression LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_linear_regression src/byte_window_linear_regression.cpp)
target_include_directories(byte_window_linear_regression PUBLIC include)

add_executable(byte_window_linear_regression_demo src/main.cpp)
target_link_libraries(byte_window_linear_regression_demo PRIVATE byte_window_linear_regression)

add_executable(test_byte_window_linear_regression tests/test_byte_window_linear_regression.cpp)
target_link_libraries(test_byte_window_linear_regression PRIVATE byte_window_linear_regression)

if(MSVC)
    foreach(target byte_window_linear_regression byte_window_linear_regression_demo test_byte_window_linear_regression)
        target_compile_options(${target} PRIVATE /W4 /WX)
    endforeach()
else()
    foreach(target byte_window_linear_regression byte_window_linear_regression_demo test_byte_window_linear_regression)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_window_linear_regression_regression COMMAND test_byte_window_linear_regression)
