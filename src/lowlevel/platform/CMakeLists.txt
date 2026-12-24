cmake_minimum_required(VERSION 3.20)

project(Kubik.LowLevel.Platform LANGUAGES CXX)

add_library(Kubik.LowLevel.Platform SHARED
    Window.h
    export.h
    Win32/Win32Window.h
    Win32/Win32Window.cpp
)

target_compile_features(Kubik.LowLevel.Platform PUBLIC cxx_std_20)

target_compile_definitions(Kubik.LowLevel.Platform
    PRIVATE KUBIK_PLATFORM_LL_EXPORTS
)

target_include_directories(Kubik.LowLevel.Platform
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(Kubik.LowLevel.Platform
    PRIVATE user32
)