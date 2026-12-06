cmake_minimum_required(VERSION 3.16)
set (CMAKE_CXX_STANDARD 23)

project(aoc26)

set (CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/")

include_directories(include)
include_directories(Day01)
include_directories(Day02)
include_directories(Day03)
include_directories(Day04)
include_directories(Day05)
include_directories(Day06)

add_executable(aoc26 src/main.cpp)
