cmake_minimum_required(VERSION 3.20)
project(PathWeave VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pathweave_lib src/path.cpp)
target_include_directories(pathweave_lib PUBLIC include)

add_executable(pathweave src/main.cpp)
target_link_libraries(pathweave PRIVATE pathweave_lib)

include(CTest)
if(BUILD_TESTING)
    add_executable(pathweave_tests tests/test_path.cpp)
    target_link_libraries(pathweave_tests PRIVATE pathweave_lib)
    add_test(NAME pathweave_tests COMMAND pathweave_tests)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target pathweave_lib pathweave pathweave_tests)
        if(TARGET ${target})
            target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
        endif()
    endforeach()
endif()
