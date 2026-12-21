cmake_minimum_required(VERSION 3.10.0)
project(Vladimirov_Lections_01_Homework VERSION 0.1.0 LANGUAGES C CXX)

add_executable(hw_exe homework.cpp)

include(CTest)
enable_testing()

set(CMAKE_CXX_COMPILER "/usr/bin/g++")