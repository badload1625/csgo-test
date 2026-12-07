cmake_minimum_required(VERSION 3.20)
project(cheat)
set(CMAKE_CXX_STANDARD 20)
add_library(cheat SHARED
    dllmain.cpp
    core/cheat.cpp
)
target_include_directories(cheat PRIVATE .)
target_compile_options(cheat PRIVATE /W3)
