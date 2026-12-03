cmake_minimum_required(VERSION 3.20)
project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,undefined)

add_library(weather_tree STATIC
    src/observation.cpp
    src/criterion.cpp
    src/selection.cpp
    src/tree.cpp
)
target_include_directories(weather_tree PUBLIC include)

add_executable(lab5_app src/main.cpp)
target_link_libraries(lab5_app PRIVATE weather_tree)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests tests/test_tree.cpp)
target_link_libraries(run_tests PRIVATE weather_tree gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(run_tests)
