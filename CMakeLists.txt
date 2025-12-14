cmake_minimum_required(VERSION 3.30.5)
project(NP_Logger)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(logger)
if(NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")


add_executable(loggerTestProgramm testprogramm.cpp)

add_executable(logreader output/logreader.cpp)

add_executable(benchmark benchmark.cpp)

target_link_libraries(loggerTestProgramm PUBLIC logger)

target_link_libraries(benchmark PUBLIC logger)
