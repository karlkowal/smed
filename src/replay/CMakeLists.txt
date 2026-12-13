#Cpp files for the input lib.
add_library(replay STATIC 
    replay.cpp
)
target_include_directories(replay PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/src"
)
target_compile_features(replay PUBLIC cxx_std_23)