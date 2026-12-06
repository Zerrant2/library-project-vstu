cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(library_core STATIC
    src/Publication.cpp
    src/Book.cpp
    src/Magazine.cpp
    src/Reader.cpp
    src/Library.cpp
)
target_include_directories(library_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(library src/main.cpp)
target_link_libraries(library PRIVATE library_core)
