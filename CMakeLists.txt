cmake_minimum_required(VERSION 3.20)
project(KubSandbox CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BGFX_BUILD_TOOLS ON CACHE BOOL "" FORCE)
set(BGFX_BUILD_TOOLS_SHADER ON CACHE BOOL "" FORCE)

set(BGFX_BUILD_TOOLS_BIN2C OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_TOOLS_GEOMETRY OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_TOOLS_TEXTURE OFF CACHE BOOL "" FORCE)

set(BGFX_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(BGFX_INSTALL OFF CACHE BOOL "" FORCE)

# External dependencies
add_subdirectory(external/bgfx.cmake)

# LowLevel modules
add_subdirectory(src/lowlevel/maths)
add_subdirectory(src/lowlevel/platform)
add_subdirectory(src/lowlevel/graphics)

# Sandbox
add_executable(KubSandbox WIN32
    src/main.cpp
    src/Sandbox.h
    src/Sandbox.cpp
)

target_include_directories(KubSandbox PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lowlevel
)

target_link_libraries(KubSandbox PRIVATE
    Kubik.LowLevel.Maths
    Kubik.LowLevel.Platform
    Kubik.LowLevel.Graphics
)

# KUBIK binaries: build/<Configuration>
set_target_properties(
    Kubik.LowLevel.Platform
    Kubik.LowLevel.Graphics
    KubSandbox
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)