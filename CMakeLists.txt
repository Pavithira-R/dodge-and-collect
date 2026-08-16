cmake_minimum_required(VERSION 3.15)
project(DodgeAndCollect)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES "src/*.cpp")

add_executable(game ${SOURCES})

target_include_directories(game PRIVATE include)

target_link_libraries(game raylib opengl32 gdi32 winmm)