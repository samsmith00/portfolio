cmake_minimum_required(VERSION 3.15)
project(dsp-visuals LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(dsp-visuals main.cpp)
target_link_libraries(dsp-visuals PRIVATE raylib)

if(APPLE)
    target_link_libraries(dsp-visuals PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()