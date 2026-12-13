#Cpp files for the input lib.
add_library(csv_input STATIC 
    csv_input.cpp
    csv_input_validator.cpp
)
target_include_directories(csv_input PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/src"
)
target_compile_features(csv_input PUBLIC cxx_std_23)