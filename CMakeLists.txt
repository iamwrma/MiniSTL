# Minimum CMake version required
cmake_minimum_required(VERSION 3.10)

# Project name
project(MiniSTL VERSION 1.0 LANGUAGES CXX)

# Use modern C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include the header folder
include_directories(${CMAKE_SOURCE_DIR}/include)

# Add the executable (main.cpp is your test/demo)
add_executable(ministl
    tests/main.cpp
)
