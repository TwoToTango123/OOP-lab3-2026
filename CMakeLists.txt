cmake_minimum_required(VERSION 3.20)
project(lab03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic)

add_library(temperature_set src/temperature.cpp src/temperature_set.cpp)
target_include_directories(temperature_set PUBLIC include)

add_executable(lab03 src/main.cpp)
target_link_libraries(lab03 PRIVATE temperature_set)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab_03_tests tests/test_temperature_set.cpp)
target_link_libraries(lab_03_tests PRIVATE temperature_set GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lab_03_tests)
