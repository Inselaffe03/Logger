cmake_minimum_required(VERSION 3.30)
project(NP_Logger)

set(CMAKE_CXX_STANDARD 26)

add_executable(NP_Logger
        main.cpp
        Logger.cpp
        Logger.h
        stringpool.cpp
        stringpool.h
)