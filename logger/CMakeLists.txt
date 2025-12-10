add_library(logger
        Logger.cpp
        stringpool.cpp
)
target_include_directories(logger PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})