cmake_minimum_required(VERSION 3.16)

project(TwoBodyProblem)

set(CMAKE_CXX_STANDARD 17)

add_executable(TwoBodyProblem
    src/main.cpp
    src/glad.c
    src/init.cpp
    src/sphere.cpp
    src/trail.cpp
    src/general.cpp
    src/camera.cpp
    src/rendering.cpp
    src/simulator.cpp
    src/text_renderer.cpp
    src/orbit.cpp
)

target_include_directories(TwoBodyProblem PRIVATE
    include
)

find_package(glfw3 REQUIRED)
find_package(Freetype REQUIRED)

target_link_libraries(TwoBodyProblem PRIVATE
    glfw
    GL
    dl
    pthread
    Freetype::Freetype
)