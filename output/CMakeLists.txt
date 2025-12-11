add_library(output logreader.cpp)

add_executable(logreader logreaderIndependent.cpp)

target_link_libraries(logreader PRIVATE output)

target_include_directories(output PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})