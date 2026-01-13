# CMake minimum version and project name
cmake_minimum_required(VERSION 3.10)
project(std_tuple_tutorial)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add all example sources
add_executable(homogeneous_vs_heterogeneous src/homogeneous_vs_heterogeneous.cpp)
add_executable(tuple_apply src/tuple_apply.cpp)
add_executable(tuple_dispatch src/tuple_dispatch.cpp)
add_executable(tuple_use_cases src/tuple_use_cases.cpp)
