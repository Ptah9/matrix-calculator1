find_package(GTest REQUIRED)

add_executable(matrix_tests test_matrix.cpp)
target_link_libraries(matrix_tests PRIVATE matrix_lib GTest::gtest GTest::gtest_main)
target_compile_options(matrix_tests PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME matrix_tests COMMAND matrix_tests)
