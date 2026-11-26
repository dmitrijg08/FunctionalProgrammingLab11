cmake_minimum_required(VERSION 3.20)
project(FunctionalProgrammingLab11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(fp_lab11_core STATIC
    src/part1_lambdas_stl.cpp
    src/part2_functors.cpp
    src/part3_pure_immutability.cpp
    src/part4_pipelines.cpp
    src/part5_error_analysis.cpp
    src/part6_advanced_ranges.cpp
)

target_include_directories(fp_lab11_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(fp_lab11_core PUBLIC /W4 /utf-8)
else()
    target_compile_options(fp_lab11_core PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(fp_lab11_app src/main.cpp)
target_link_libraries(fp_lab11_app PRIVATE fp_lab11_core)

enable_testing()
add_executable(fp_lab11_tests tests/test_main.cpp)
target_link_libraries(fp_lab11_tests PRIVATE fp_lab11_core)
add_test(NAME FunctionalProgrammingLab11Tests COMMAND fp_lab11_tests)
