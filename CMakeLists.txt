cmake_minimum_required(VERSION 3.20)
project(falling_sand LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(falling_sand
    src/main.cpp
    src/World.cpp
    src/Engine.cpp
    src/Cell.hpp
    src/Matter.hpp
    src/Painter.hpp
    src/ui/Toolbar.cpp
    src/ui/Toolbar.hpp
    src/ui/SelectionPanel.hpp
    src/ui/Button.hpp
    src/ui/Icons.hpp
    src/ui/Slider.hpp
)

target_link_libraries(falling_sand PRIVATE raylib)

if(MSVC)
    target_compile_options(falling_sand PRIVATE /W4 /utf-8)
else()
    target_compile_options(falling_sand PRIVATE -Wall -Wextra)
endif()