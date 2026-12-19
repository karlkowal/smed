cmake_minimum_required(VERSION 3.28)

#If compiled version is not specifed use g++14
if(NOT DEFINED CMAKE_CXX_COMPILER)
    set(CMAKE_CXX_COMPILER g++-14)
endif()

#Base projekt settings.
project(smed LANGUAGES CXX)
add_executable(smed src/main.cpp)

#CSV handling
add_subdirectory(src/input/csv)
target_link_libraries(smed PRIVATE csv_input)

#Replay
add_subdirectory(src/replay)
target_link_libraries(smed PRIVATE replay)

#CLI parser
add_subdirectory(src/cli)
target_link_libraries(smed PRIVATE cli)

#Compiler settings and options
target_compile_features(smed PRIVATE cxx_std_23)
target_compile_options(smed PRIVATE -Wall -Wextra -Wpedantic)

#Testing framework/tooling
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()