cmake_minimum_required(VERSION 3.16)

project(Assignment2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(glm CONFIG REQUIRED)

add_executable(assignment2
    src/main.cpp
    src/Camera.cpp
    src/Scene.cpp
    src/Sphere.cpp
    src/Plane.cpp
    src/Light.cpp
    src/RayTracer.cpp
)

target_include_directories(assignment2 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/external"
)

target_link_libraries(assignment2 PRIVATE glm::glm)
