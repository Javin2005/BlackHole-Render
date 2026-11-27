cmake_minimum_required(VERSION 3.10)
project(BlackHoleRender CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to an optimized build when no build type is given
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Generate compile_commands.json (used for autocomplete in editors like VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Tell CMake where raylib may be installed on different systems
if(APPLE)
    # macOS (Homebrew)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")
else()
    # Linux (Linuxbrew or a system install)
    list(APPEND CMAKE_PREFIX_PATH "/home/linuxbrew/.linuxbrew")
endif()

find_package(raylib REQUIRED)

# Collect all source files of the 3D version
file(GLOB SOURCES "src/3d/*.cpp")

add_executable(blackhole3d ${SOURCES})

# Our own headers
target_include_directories(blackhole3d PRIVATE include/3d)

target_link_libraries(blackhole3d raylib)

# Optimization flags for Release, debug info otherwise
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(blackhole3d PRIVATE -O3)
else()
    target_compile_options(blackhole3d PRIVATE -g)
endif()
