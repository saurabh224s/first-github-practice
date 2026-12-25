cmake_minimum_required(VERSION 3.20)
project(ByteWindowEntropy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_entropy
    src/byte_window_entropy.cpp
    "../project 94/src/byte_window_frequency.cpp"
    "../project 89/src/byte_position_select.cpp")
target_include_directories(byte_window_entropy PUBLIC
    include
    "../project 94/include"
    "../project 89/include")

if(MSVC)
    target_compile_options(byte_window_entropy PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_entropy PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(byte_window_entropy_demo src/main.cpp)
target_link_libraries(byte_window_entropy_demo PRIVATE byte_window_entropy)

add_executable(test_byte_window_entropy tests/test_byte_window_entropy.cpp)
target_link_libraries(test_byte_window_entropy PRIVATE byte_window_entropy)

if(MSVC)
    target_compile_options(byte_window_entropy_demo PRIVATE /W4 /WX)
    target_compile_options(test_byte_window_entropy PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_entropy_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_byte_window_entropy PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME byte_window_entropy_regression COMMAND test_byte_window_entropy)
