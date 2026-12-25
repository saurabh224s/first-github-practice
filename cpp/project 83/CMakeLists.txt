cmake_minimum_required(VERSION 3.20)
project(ByteUpperBound VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    set(PROJECT_WARNINGS /W4 /WX)
else()
    set(PROJECT_WARNINGS -Wall -Wextra -Wpedantic -Werror)
endif()

add_library(byte_upper_bound src/byte_upper_bound.cpp)
target_include_directories(byte_upper_bound PUBLIC include)
target_compile_options(byte_upper_bound PRIVATE ${PROJECT_WARNINGS})

add_executable(byte_upper_bound_demo src/main.cpp)
target_link_libraries(byte_upper_bound_demo PRIVATE byte_upper_bound)
target_compile_options(byte_upper_bound_demo PRIVATE ${PROJECT_WARNINGS})

enable_testing()
add_executable(test_byte_upper_bound tests/test_byte_upper_bound.cpp)
target_link_libraries(test_byte_upper_bound PRIVATE byte_upper_bound)
target_compile_options(test_byte_upper_bound PRIVATE ${PROJECT_WARNINGS})
add_test(NAME byte_upper_bound_regression COMMAND test_byte_upper_bound)
