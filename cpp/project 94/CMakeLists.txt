cmake_minimum_required(VERSION 3.20)
project(ByteWindowFrequency LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_frequency
    src/byte_window_frequency.cpp
    "../project 89/src/byte_position_select.cpp")
target_include_directories(byte_window_frequency PUBLIC include "../project 89/include")

if(MSVC)
    target_compile_options(byte_window_frequency PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_frequency PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(byte_window_frequency_demo src/main.cpp)
target_link_libraries(byte_window_frequency_demo PRIVATE byte_window_frequency)

add_executable(test_byte_window_frequency tests/test_byte_window_frequency.cpp)
target_link_libraries(test_byte_window_frequency PRIVATE byte_window_frequency)

if(MSVC)
    target_compile_options(byte_window_frequency_demo PRIVATE /W4 /WX)
    target_compile_options(test_byte_window_frequency PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_frequency_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_byte_window_frequency PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME byte_window_frequency_regression COMMAND test_byte_window_frequency)
