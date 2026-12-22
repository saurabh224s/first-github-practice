cmake_minimum_required(VERSION 3.20)
project(TempForge LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()
add_executable(tempforge tempforge.cpp)
enable_testing()
add_test(NAME tempforge_cli_regressions
  COMMAND ${CMAKE_COMMAND}
    -DPROGRAM=$<TARGET_FILE:tempforge>
    -P ${CMAKE_CURRENT_SOURCE_DIR}/check_cli.cmake)
