cmake_minimum_required(VERSION 3.16)
project(KonturMotionCore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(kontur_core STATIC
    src/Sensor.cpp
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
