cmake_minimum_required(VERSION 3.20)
project(BitHamming VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bithamming src/hamming.cpp)
target_include_directories(bithamming PUBLIC include)
target_compile_options(bithamming PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

add_executable(bithamming_cli src/main.cpp)
set_target_properties(bithamming_cli PROPERTIES OUTPUT_NAME bithamming)
target_link_libraries(bithamming_cli PRIVATE bithamming)
target_compile_options(bithamming_cli PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

include(CTest)
if(BUILD_TESTING)
  add_executable(bithamming_tests tests/test_hamming.cpp)
  target_link_libraries(bithamming_tests PRIVATE bithamming)
  target_compile_options(bithamming_tests PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)
  add_test(NAME bithamming_regression COMMAND bithamming_tests)
endif()
