
cmake_minimum_required(VERSION 3.20)

project(3DViewer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Підключення GLM та GLFW
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Завантаження GLAD 2
include(FetchContent)

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad
    GIT_TAG v2.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glad)

add_subdirectory("${glad_SOURCE_DIR}/cmake" glad_cmake)

# Генерація завантажувача OpenGL 3.3 Core
glad_add_library(
    glad
    REPRODUCIBLE
    EXCLUDE_FROM_ALL
    LOADER
    API gl:core=3.3
)

# Створення програми
add_executable(3DViewer main.cpp)

# Підключення бібліотек
target_link_libraries(3DViewer PRIVATE
    glm::glm
    glfw
    glad
)
