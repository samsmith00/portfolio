cmake_minimum_required(VERSION 3.15)
project(comparison-visuals LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(EMSCRIPTEN)
    include(FetchContent)

    set(PLATFORM Web CACHE STRING "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
    )

    FetchContent_MakeAvailable(raylib)
else()
    find_package(raylib REQUIRED)
endif()

add_executable(comparison-visuals main.cpp nn_and_compare.cpp)

target_link_libraries(comparison-visuals PRIVATE raylib)

if(EMSCRIPTEN)
    set_target_properties(comparison-visuals PROPERTIES SUFFIX ".html")

    target_link_options(comparison-visuals PRIVATE
        "-sUSE_GLFW=3"
        "-sALLOW_MEMORY_GROWTH=1"
        "--shell-file"
        "${CMAKE_CURRENT_SOURCE_DIR}/../amp/shell.html"
    )

    set_property(TARGET comparison-visuals APPEND PROPERTY
        LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/../amp/shell.html"
    )

elseif(APPLE)
    target_link_libraries(comparison-visuals PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()