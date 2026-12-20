cmake_minimum_required(VERSION 3.15)
project(amp-visuals LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(amp-visuals main.cpp amp_visual.cpp)
target_link_libraries(amp-visuals PRIVATE raylib)

if(APPLE)
    target_link_libraries(amp-visuals PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()