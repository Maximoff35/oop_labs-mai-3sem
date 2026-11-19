cmake_minimum_required(VERSION 3.20)

project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab5
    src/product.cpp
    src/product_tree.cpp
    src/product_selection.cpp
    src/product_criteria.cpp
)

target_include_directories(lab5 PUBLIC 
    include
)

add_executable(lab5_demo
    src/main.cpp
)

target_link_libraries(lab5_demo PRIVATE
    lab5
)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab5_tests 
    tests/test_product.cpp
    tests/test_tree.cpp
    tests/test_selection.cpp
    tests/test_criteria.cpp
)

target_link_libraries(lab5_tests PRIVATE 
    lab5
    GTest::gtest_main
)

if(MSVC)
    target_compile_options(lab5 PRIVATE /W4)
    target_compile_options(lab5_tests PRIVATE /W4)
    target_compile_options(lab5_demo PRIVATE /W4)
else()
    target_compile_options(lab5 PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab5_tests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab5_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(lab5_tests)