cmake_minimum_required(VERSION 3.20)
project(BitParity VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bitparity src/bit_parity.cpp)
target_include_directories(bitparity PUBLIC include)
target_compile_options(bitparity PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

add_executable(bitparity_cli src/main.cpp)
set_target_properties(bitparity_cli PROPERTIES OUTPUT_NAME bitparity)
target_link_libraries(bitparity_cli PRIVATE bitparity)
target_compile_options(bitparity_cli PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

include(CTest)
if(BUILD_TESTING)
  add_executable(bitparity_tests tests/test_bit_parity.cpp)
  target_link_libraries(bitparity_tests PRIVATE bitparity)
  target_compile_options(bitparity_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
  )
  add_test(NAME bitparity_regression COMMAND bitparity_tests)
endif()
