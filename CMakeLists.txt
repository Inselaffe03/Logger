cmake_minimum_required(VERSION 4.2.0)
project(NP_Logger)

set(CMAKE_CXX_STANDARD 20)

add_executable(NP_Logger
        main.cpp
        Logger.cpp
        Logger.h
        stringpool.cpp
        stringpool.h
        logreader.cpp
)