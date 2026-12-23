cmake_minimum_required(VERSION 3.20)
project(ByteMinHeap LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_min_heap src/byte_min_heap.cpp)
target_include_directories(byte_min_heap PUBLIC include)

add_executable(byteminheap_demo src/main.cpp)
target_link_libraries(byteminheap_demo PRIVATE byte_min_heap)

add_executable(byte_min_heap_tests tests/test_byte_min_heap.cpp)
target_link_libraries(byte_min_heap_tests PRIVATE byte_min_heap)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_min_heap byteminheap_demo byte_min_heap_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_min_heap_regressions COMMAND byte_min_heap_tests)
