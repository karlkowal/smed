add_library(cli STATIC 
    cli.cpp
)
target_include_directories(cli PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/src"
)
target_compile_features(cli PRIVATE cxx_std_23)