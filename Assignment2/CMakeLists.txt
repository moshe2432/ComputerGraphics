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

# Keep the small foundation checks separate from the eventual renderer.
include(CTest)
if(BUILD_TESTING)
    add_executable(foundation_tests
        tests/FoundationTests.cpp
        src/Camera.cpp src/Scene.cpp src/Sphere.cpp src/Plane.cpp src/Light.cpp
    )
    target_include_directories(foundation_tests PRIVATE include)
    target_link_libraries(foundation_tests PRIVATE glm::glm)
    add_test(NAME foundation COMMAND foundation_tests
        "${CMAKE_CURRENT_SOURCE_DIR}/scenes" "${CMAKE_CURRENT_BINARY_DIR}")
endif()
