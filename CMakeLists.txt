
cmake_minimum_required(VERSION 3.20)

project(3DViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_executable(3DViewer main.cpp)

target_link_libraries(3DViewer PRIVATE
    glm::glm
    glfw
)
