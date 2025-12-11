cmake_minimum_required(VERSION 3.30)
project(NP_Logger)

set(CMAKE_CXX_STANDARD 26)

add_subdirectory(logger)
add_subdirectory(output)

add_executable(NP_Logger main.cpp)

target_link_libraries(NP_Logger PUBLIC logger output)