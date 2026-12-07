cmake_minimum_required(VERSION 3.16)
project(KonturMotionCore VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(kontur_core STATIC
    src/Sensor.cpp
    src/SensorFactory.cpp
    src/MotionStrategy.cpp
    src/SensorFilterDecorator.cpp
    src/GaitClassifier.cpp
    src/SafetyMonitor.cpp
    src/ExoskeletonController.cpp
)
target_include_directories(kontur_core PUBLIC include)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kontur_core PRIVATE -Wall -Wextra)
endif()

add_executable(kontur_sim src/main.cpp)
target_link_libraries(kontur_sim PRIVATE kontur_core)

option(BUILD_TESTS "Build Google Test unit tests" ON)
if(BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../third_party/googletest/CMakeLists.txt")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../third_party/googletest" "${CMAKE_BINARY_DIR}/googletest")
    enable_testing()
    add_executable(kontur_tests tests/kontur_tests.cpp)
    target_link_libraries(kontur_tests PRIVATE kontur_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(kontur_tests)
endif()
