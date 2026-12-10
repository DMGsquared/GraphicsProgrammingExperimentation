cmake_minimum_required(VERSION 3.10)
project(opgltut LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

add_library(glad dependencies/glad/src/glad.c)
target_include_directories(glad PUBLIC dependencies/glad/include)

add_subdirectory(dependencies/glfw glfw_build)

add_executable(${PROJECT_NAME} src/main.cpp src/headers/shaders.h src/headers/stb_image.h src/stb_image.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE glad glfw)
