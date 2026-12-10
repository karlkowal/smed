cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_CXX_COMPILER)
    set(CMAKE_CXX_COMPILER g++-14)
endif()

project(smed LANGUAGES CXX)

add_executable(smed src/main.cpp)

add_subdirectory(src/input/csv)

target_compile_features(smed PRIVATE cxx_std_23)
target_compile_options(smed PRIVATE -Wall -Wextra -Wpedantic)