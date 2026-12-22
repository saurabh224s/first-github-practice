cmake_minimum_required(VERSION 3.20)
project(BitWindow VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bitwindow src/bit_window.cpp)
target_include_directories(bitwindow PUBLIC include)
target_compile_options(bitwindow PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

add_executable(bitwindow_cli src/main.cpp)
set_target_properties(bitwindow_cli PROPERTIES OUTPUT_NAME bitwindow)
target_link_libraries(bitwindow_cli PRIVATE bitwindow)
target_compile_options(bitwindow_cli PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

include(CTest)
if(BUILD_TESTING)
  add_executable(bitwindow_tests tests/test_bit_window.cpp)
  target_link_libraries(bitwindow_tests PRIVATE bitwindow)
  target_compile_options(bitwindow_tests PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)
  add_test(NAME bitwindow_regression COMMAND bitwindow_tests)
endif()
