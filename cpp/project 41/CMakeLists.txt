cmake_minimum_required(VERSION 3.20)
project(BitRotateKit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bitrotate src/bit_rotate.cpp)
target_include_directories(bitrotate PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(bitrotate PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

add_executable(bitrotatekit src/main.cpp)
target_link_libraries(bitrotatekit PRIVATE bitrotate)
target_compile_options(bitrotatekit PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

include(CTest)
if(BUILD_TESTING)
  add_executable(bitrotate_tests tests/test_bit_rotate.cpp)
  target_link_libraries(bitrotate_tests PRIVATE bitrotate)
  target_compile_options(bitrotate_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
  )
  add_test(NAME bitrotate_regression COMMAND bitrotate_tests)
endif()
