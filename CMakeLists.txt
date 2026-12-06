cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(library_core STATIC
    src/Publication.cpp
    src/Book.cpp
    src/Magazine.cpp
    src/Reader.cpp
    src/PublicationFactory.cpp
    src/PublicationDecorator.cpp
    src/SearchStrategy.cpp
    src/Library.cpp
)
target_include_directories(library_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(library src/main.cpp)
target_link_libraries(library PRIVATE library_core)

enable_testing()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest/CMakeLists.txt")
    add_subdirectory(third_party/googletest)
    add_executable(library_tests tests/tests.cpp)
    target_link_libraries(library_tests PRIVATE library_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(library_tests)
endif()
