cmake_minimum_required(VERSION 3.20)
project(ByteWindowJarqueBera LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_jarque_bera
    src/byte_window_jarque_bera.cpp
    "../project 99/src/byte_window_skewness.cpp"
    "../project 100/src/byte_window_kurtosis.cpp"
    "../project 94/src/byte_window_frequency.cpp"
    "../project 89/src/byte_position_select.cpp")
target_include_directories(byte_window_jarque_bera PUBLIC include
    "../project 99/include" "../project 100/include"
    "../project 94/include" "../project 89/include")

add_executable(byte_window_jarque_bera_demo src/main.cpp)
target_link_libraries(byte_window_jarque_bera_demo PRIVATE byte_window_jarque_bera)
add_executable(test_byte_window_jarque_bera tests/test_byte_window_jarque_bera.cpp)
target_link_libraries(test_byte_window_jarque_bera PRIVATE byte_window_jarque_bera)

if(MSVC)
    foreach(target byte_window_jarque_bera byte_window_jarque_bera_demo test_byte_window_jarque_bera)
        target_compile_options(${target} PRIVATE /W4 /WX)
    endforeach()
else()
    foreach(target byte_window_jarque_bera byte_window_jarque_bera_demo test_byte_window_jarque_bera)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_window_jarque_bera_regression COMMAND test_byte_window_jarque_bera)
