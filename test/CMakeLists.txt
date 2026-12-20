#including and importing googletest
include(FetchContent)
FetchContent_Declare(
    googleTest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

#Test files and naming for CSV
add_executable(csv_input_test 
    csv/csv_input_test.cpp
)
target_link_libraries(csv_input_test PRIVATE csv_input GTest::gtest_main)

#Test files and naming for replay
add_executable(replay_test
    replay/replay_test.cpp
)
target_link_libraries(replay_test PRIVATE replay GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(csv_input_test
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
gtest_discover_tests(replay_test)