cmake_minimum_required(VERSION 3.20)
project(Kubik.LowLevel.Maths LANGUAGES CXX)

add_library(Kubik.LowLevel.Maths INTERFACE)

target_compile_features(Kubik.LowLevel.Maths INTERFACE
    cxx_std_20
)

target_compile_definitions(Kubik.LowLevel.Maths INTERFACE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_include_directories(Kubik.LowLevel.Maths INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_sources(Kubik.LowLevel.Maths INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/Vector2.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Vector3.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Matrix4.h
)