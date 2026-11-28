cmake_minimum_required(VERSION 3.16)

project(matrix_calculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_library(matrix_lib STATIC src/matrix.cpp)
target_include_directories(matrix_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(matrix_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(matrix_calculator src/main.cpp)
target_link_libraries(matrix_calculator PRIVATE matrix_lib)
target_compile_options(matrix_calculator PRIVATE -Wall -Wextra -Wpedantic)

option(BUILD_TESTS "Build unit tests with Google Test" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
