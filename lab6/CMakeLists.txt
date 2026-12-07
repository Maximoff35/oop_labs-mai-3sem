cmake_minimum_required(VERSION 3.20)

project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(library_core STATIC
    src/book_copy.cpp
    src/printed_book.cpp
    src/electronic_book.cpp
    src/branch.cpp
    src/loan.cpp
    src/by_author.cpp
    src/by_branch.cpp
    src/library_storage.cpp
    src/library_commands.cpp
    src/library_queries.cpp
    src/input_utils.cpp
    src/menu.cpp
)

target_include_directories(library_core PUBLIC include)
target_compile_options(library_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lab6 src/main.cpp)

target_link_libraries(lab6 PRIVATE library_core)
target_compile_options(lab6 PRIVATE -Wall -Wextra -Wpedantic)

# Google Test

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab6_tests
    tests/test_book.cpp
    tests/test_branch.cpp
    tests/test_commands.cpp
    tests/test_criteria.cpp
    tests/test_queries.cpp
    tests/test_registry.cpp
)

target_link_libraries(lab6_tests PRIVATE
    library_core
    GTest::gtest_main
)

target_compile_options(lab6_tests PRIVATE -Wall -Wextra -Wpedantic)

include(GoogleTest)
gtest_discover_tests(lab6_tests)