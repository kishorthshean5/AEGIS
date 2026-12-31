# AEGIS - Autonomous Exploration, Guidance & Intelligent Simulation
# Top-level build file. The core library must build with nothing but a
# C++20 compiler, so it compiles the same on Windows (MSVC/MinGW) and Linux.
cmake_minimum_required(VERSION 3.20)

project(AEGIS
    VERSION 0.1.0
    DESCRIPTION "Autonomous robotics simulator"
    LANGUAGES CXX)

# Ask for C++20 and refuse to silently fall back to an older standard.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   # plain -std=c++20, not gnu++20

option(AEGIS_BUILD_TESTS "Build the AEGIS unit tests" ON)

# Hand the version numbers from project() to the code, so there is only
# one place to bump the version.
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aegis/version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/aegis/version.hpp)

# ---- Core library -------------------------------------------------------
add_library(aegis_core STATIC
    src/version.cpp
    src/math/vec2.cpp
    src/math/angle.cpp
    src/geometry/pose2d.cpp)

target_include_directories(aegis_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated)

# Warnings are free bug reports, so turn most of them on for every compiler.
if(MSVC)
    target_compile_options(aegis_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(aegis_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---- Tests --------------------------------------------------------------
if(AEGIS_BUILD_TESTS)
    enable_testing()            # makes CTest aware of this project
    add_subdirectory(tests)
endif()
