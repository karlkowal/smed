#Cpp files for the input lib.
add_library(csv_input STATIC 
    csv_input.cpp
)
target_include_directories(csv_input PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")